#!/usr/bin/env python3
"""Command line tests: python3 tests/cli.py <ray_tracer binary>."""
import os
import resource
import struct
import subprocess
import sys
import tempfile
import time

BINARY = os.path.abspath(sys.argv[1])
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CUBE = os.path.join(ROOT, "scenes", "cube.json")
CONVERTER = os.path.join(ROOT, "tools", "rt2json.py")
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


def convert(tmp, content):
    path = os.path.join(tmp, "scene.rt")
    with open(path, "w") as f:
        f.write(content)
    return subprocess.run([sys.executable, CONVERTER, path], stdout=subprocess.PIPE,
                          stderr=subprocess.PIPE)


@test
def the_converter_reproduces_the_cube_scene(tmp):
    with open(os.path.join(ROOT, "scenes", "legacy", "cube.rt")) as f:
        result = convert(tmp, f.read())
    assert result.returncode == 0, result.stderr
    with open(os.path.join(tmp, "scene.json")) as made, open(CUBE) as committed:
        assert made.read().split() == committed.read().split()


@test
def the_converter_accepts_comments_and_spaces_after_commas(tmp):
    result = convert(tmp, "\n#no space\n   \r\nsp 0, 0, 0 1 255,0,0 1 1 0 0 0 0.1\r\nl 0,5,0 .5\n")
    assert result.returncode == 0, result.stderr


@test
def the_converter_rejects_malformed_lines(tmp):
    for line in ("l 0,5,0", "l 0,5,0 abc", "l 0,5,0 nan", "l 0,5,0 0.5 255,255,255 extra",
                 "sp 0,0,0", "sp 0,0,0 1", "sp 0 0 0 1 255,0,0", "sp 0,0 1 255,0,0",
                 "sp 0,0,0 1 255,0,0 1 1 0 0 0 abc", "sp 0,0,0 1 255,0,0 1 1 0 0 0 0,12",
                 "sp 0,0,0 1 255,0,0 1 1 0 0 0 0 7", "A 0.5", "xx 1,2,3"):
        result = convert(tmp, "# first line\n" + line + "\n")
        assert result.returncode == 1, (line, result.returncode)
        assert b"line 2" in result.stderr, (line, result.stderr)


@test
def every_camera_produces_its_own_image(tmp):
    cameras = ['{"name": "front", "position": [0,0,-10], "direction": [0,0,1], "fov": 60}',
               '{"position": [10,0,0], "direction": [-1,0,0], "fov": 60}']
    objects = ('"lights": [{"position": [5,5,-5], "intensity": 1}], "objects": [{"type": "sphere",'
               ' "center": [1,0,0], "radius": 2, "material": {"color": "red"}}]')

    def render(name, chosen):
        path = os.path.join(tmp, name + ".json")
        with open(path, "w") as f:
            f.write('{"cameras": [%s], %s}' % (", ".join(chosen), objects))
        result = run(path, os.path.join(tmp, name + ".bmp"), "64", "48")
        assert result.returncode == 0, result.stderr
        return result

    def image(name):
        with open(os.path.join(tmp, name + ".bmp"), "rb") as f:
            return f.read()

    result = render("both", cameras)
    render("first", cameras[:1])
    render("second", cameras[1:])
    assert image("both_front") == image("first")
    assert image("both_camera2") == image("second")
    assert image("first") != image("second")
    assert not os.path.exists(os.path.join(tmp, "both.bmp"))
    assert result.stdout.decode().split() == [os.path.join(tmp, "both_front.bmp"),
                                              os.path.join(tmp, "both_camera2.bmp")]


@test
def unknown_relief_technique_is_refused(tmp):
    result = run(CUBE, os.path.join(tmp, "o.bmp"), "--relief=other")
    assert result.returncode != 0
    assert b"bump|parallax|off" in result.stderr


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
