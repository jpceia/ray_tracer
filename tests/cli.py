#!/usr/bin/env python3
"""Command line tests: python3 tests/cli.py <ray_tracer binary>."""
import os
import struct
import subprocess
import sys
import tempfile

BINARY = os.path.abspath(sys.argv[1])
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CUBE = os.path.join(ROOT, "scenes", "cube.rt")
TESTS = []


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
