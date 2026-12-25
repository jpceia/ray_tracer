#!/usr/bin/env python3
"""Command line tests: python3 tests/cli.py <ray_tracer binary>."""
import os
import resource
import shutil
import struct
import subprocess
import sys
import tempfile
import time

BINARY = os.path.abspath(sys.argv[1])
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CUBE = os.path.join(ROOT, "scenes", "cube.rt")
TESTS = []
# sanitizers reserve huge amounts of memory and slow everything down
SANITIZED = bool(os.environ.get("SANITIZE"))


def not_sanitized(function):
    if not SANITIZED:
        TESTS.append(function)
    return function


def test(function):
    TESTS.append(function)
    return function


def run(*args, **kwargs):
    return subprocess.run([BINARY] + list(args), stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE, timeout=120, **kwargs)


@test
def odd_width_gives_a_padded_bmp(tmp):
    out = os.path.join(tmp, "o.bmp")
    assert run(CUBE, out, "643", "481").returncode == 0
    with open(out, "rb") as f:
        data = f.read()
    assert len(data) == 54 + 1932 * 481, len(data)
    assert struct.unpack_from("<I", data, 2)[0] == len(data)


@test
def invalid_sizes_are_rejected(tmp):
    out = os.path.join(tmp, "o.bmp")
    for size in (("65536", "65536"), ("1080abc", "720"), ("-5", "720"), ("7", "7")):
        result = run(CUBE, out, *size)
        assert result.returncode == 1, (size, result.returncode)
        assert b"between" in result.stderr, (size, result.stderr)



@test
def full_disk_is_reported(tmp):
    result = run(CUBE, "/dev/full", "64", "48")
    assert result.returncode == 1, result.returncode



@not_sanitized
def bad_output_path_fails_before_rendering(tmp):
    start = time.time()
    result = run(CUBE, os.path.join(tmp, "no_such_dir", "o.bmp"), "8000", "8000")
    assert result.returncode == 1, result.returncode
    assert time.time() - start < 2, "rendered before opening the output"



@not_sanitized
def fails_when_threads_cannot_be_created(tmp):
    def limit():
        # each thread asks for a 1 GB stack but only 600 MB may be mapped
        resource.setrlimit(resource.RLIMIT_STACK, (1 << 30, 1 << 30))
        resource.setrlimit(resource.RLIMIT_AS, (600 << 20, 600 << 20))

    out = os.path.join(tmp, "o.bmp")
    result = run(CUBE, out, "64", "48", preexec_fn=limit)
    assert result.returncode == 1, (result.returncode, result.stderr)
    assert b"worker thread" in result.stderr, result.stderr



@test
def thread_count_does_not_change_the_image(tmp):
    images = []
    for threads in ("1", "8"):
        out = os.path.join(tmp, threads + ".bmp")
        assert run(CUBE, out, "160", "120", threads).returncode == 0
        with open(out, "rb") as f:
            images.append(f.read())
    assert images[0] == images[1]


@test
def invalid_thread_counts_are_rejected(tmp):
    out = os.path.join(tmp, "o.bmp")
    for threads in ("0", "-1", "257", "4x"):
        result = run(CUBE, out, "64", "48", threads)
        assert result.returncode == 1, (threads, result.returncode)


@test
def every_accelerator_gives_the_same_image(tmp):
    images = []
    for name in ("median", "sah", "linear"):
        out = os.path.join(tmp, name + ".bmp")
        result = run(CUBE, out, "160", "120", "--accel=" + name)
        assert result.returncode == 0, (name, result.stderr)
        with open(out, "rb") as f:
            images.append(f.read())
    assert images[0] == images[1] == images[2]


@test
def unknown_accelerators_are_rejected(tmp):
    out = os.path.join(tmp, "o.bmp")
    result = run(CUBE, out, "--accel=octree")
    assert result.returncode == 1, result.returncode
    assert b"median|sah|linear" in result.stderr, result.stderr


@test
def the_converter_reproduces_the_committed_scenes(tmp):
    scenes = os.path.dirname(CUBE)
    converter = os.path.join(os.path.dirname(scenes), "tools", "rt2json.py")
    for name in ("columns", "cones", "cube", "gallery", "mirrors", "orrery", "test"):
        copy = os.path.join(tmp, name + ".rt")
        shutil.copy(os.path.join(scenes, name + ".rt"), copy)
        subprocess.check_call([sys.executable, converter, copy], stdout=subprocess.DEVNULL)
        with open(os.path.join(tmp, name + ".json")) as made, \
                open(os.path.join(scenes, name + ".json")) as committed:
            assert made.read().split() == committed.read().split(), name


def main():
    failed = 0
    for function in TESTS:
        with tempfile.TemporaryDirectory() as tmp:
            try:
                function(tmp)
            except Exception as e:  # report every failure and go on
                failed += 1
                print("FAIL %s: %r" % (function.__name__, e))
    print("%d/%d command line tests passed" % (len(TESTS) - failed, len(TESTS)))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
