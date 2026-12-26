#!/usr/bin/env python3
"""Build the working tree, render every scene, time it and compare with the previous step.

Usage: python3 tools/snapshot.py <step-name> [--runs N] [--check]

Images go to snapshots/<step-name>/ as PNG, together with a diff image for every
scene that changed. A summary line per step is appended to snapshots/log.md.
With --check the exit code is 1 if a scene fails or any pixel changed.
"""
import argparse
import glob
import json
import os
import shutil
import statistics
import struct
import subprocess
import tempfile
import time
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "snapshots")
BENCH_SIZE = ["4320", "2880"]


def copy_sources(dst):
    """Copy the sources to a native directory, normalising line endings."""
    for name in ("src", "headers", "scenes"):
        for folder, _, files in os.walk(os.path.join(ROOT, name)):
            target = os.path.join(dst, os.path.relpath(folder, ROOT))
            os.makedirs(target, exist_ok=True)
            for f in files:
                copy_text(os.path.join(folder, f), os.path.join(target, f))
    copy_text(os.path.join(ROOT, "Makefile"), os.path.join(dst, "Makefile"))


def copy_text(src, dst):
    with open(src, "rb") as f:
        data = f.read()
    if not src.lower().endswith((".png", ".jpg", ".jpeg", ".bmp")):
        data = data.replace(b"\r\n", b"\n")
    with open(dst, "wb") as f:
        f.write(data)


def read_bmp(path):
    """Return (width, height, rows) with RGB rows ordered top to bottom."""
    with open(path, "rb") as f:
        data = f.read()
    width, height = struct.unpack_from("<ii", data, 18)
    stride = (width * 3 + 3) // 4 * 4
    if len(data) < 54 + stride * height:
        stride = width * 3
    rows = []
    for y in reversed(range(height)):
        row = bytearray(data[54 + y * stride:54 + y * stride + width * 3])
        row[0::3], row[2::3] = row[2::3], row[0::3]
        rows.append(bytes(row))
    return width, height, rows


def write_png(path, width, height, rows):
    def chunk(tag, body):
        return (struct.pack(">I", len(body)) + tag + body
                + struct.pack(">I", zlib.crc32(tag + body) & 0xffffffff))

    raw = b"".join(b"\x00" + r for r in rows)
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n"
                + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(raw, 9))
                + chunk(b"IEND", b""))


def read_png(path):
    """Read back a PNG written by write_png."""
    with open(path, "rb") as f:
        data = f.read()
    pos, idat, width, height = 8, b"", 0, 0
    while pos < len(data):
        size = struct.unpack_from(">I", data, pos)[0]
        tag = data[pos + 4:pos + 8]
        body = data[pos + 8:pos + 8 + size]
        if tag == b"IHDR":
            width, height = struct.unpack_from(">II", body)
        elif tag == b"IDAT":
            idat += body
        pos += 12 + size
    raw = zlib.decompress(idat)
    stride = width * 3 + 1
    return width, height, [raw[y * stride + 1:(y + 1) * stride] for y in range(height)]


def diff_images(old, new):
    """Return the number of changed pixels and a diff image (changes in magenta)."""
    changed, rows = 0, []
    for a, b in zip(old[2], new[2]):
        row = bytearray(c // 4 for c in b)
        if a != b:
            for x in range(0, len(a), 3):
                if a[x:x + 3] != b[x:x + 3]:
                    row[x:x + 3] = b"\xff\x00\xff"
                    changed += 1
        rows.append(bytes(row))
    return changed, rows


def previous_step(step):
    path = os.path.join(OUT, "steps.json")
    if not os.path.exists(path):
        return [], None
    with open(path) as f:
        steps = json.load(f)
    before = steps[:steps.index(step)] if step in steps else steps
    return steps, before[-1] if before else None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("step")
    parser.add_argument("--runs", type=int, default=5)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()

    steps, previous = previous_step(args.step)
    out = os.path.join(OUT, args.step)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)

    results = {}
    with tempfile.TemporaryDirectory() as build:
        copy_sources(build)
        subprocess.run(["make", "-s", "-j8", "ray_tracer"], cwd=build, check=True)
        scenes = sorted(f[:-5] for f in os.listdir(os.path.join(build, "scenes"))
                        if f.endswith(".json"))
        edge_dir = os.path.join(build, "scenes", "edge")
        if os.path.isdir(edge_dir):
            scenes += sorted("edge/" + f[:-5] for f in os.listdir(edge_dir)
                             if f.endswith(".json"))

        for scene in scenes:
            name = scene.replace("/", "_")
            bmp = os.path.join(build, name + ".bmp")
            walls, cpus, code = [], [], 0
            for _ in range(1 if scene.startswith("edge/") else args.runs):
                before = os.times()
                start = time.perf_counter()
                code = subprocess.run(["./ray_tracer", "scenes/%s.json" % scene, bmp],
                                      cwd=build, stdout=subprocess.DEVNULL,
                                      stderr=subprocess.DEVNULL).returncode
                walls.append(time.perf_counter() - start)
                after = os.times()
                cpus.append(after.children_user - before.children_user
                            + after.children_system - before.children_system)
                if code != 0:
                    break
            result = {"exit": code, "wall": statistics.median(walls),
                      "cpu": statistics.median(cpus), "changed": None}
            if code == 0:
                # a scene with several cameras writes one file per camera
                stem = bmp[:-len(".bmp")]
                for path in [bmp] if os.path.exists(bmp) else sorted(glob.glob(stem + "_*.bmp")):
                    picture = os.path.basename(path)[:-len(".bmp")]
                    image = read_bmp(path)
                    write_png(os.path.join(out, picture + ".png"), *image)
                    old = previous and os.path.join(OUT, previous, picture + ".png")
                    if old and os.path.exists(old):
                        changed, rows = diff_images(read_png(old), image)
                        result["changed"] = (result["changed"] or 0) + changed
                        if changed:
                            write_png(os.path.join(out, picture + ".diff.png"),
                                      image[0], image[1], rows)
            if code == 0 and not scene.startswith("edge/"):
                walls = []
                for _ in range(args.runs):
                    start = time.perf_counter()
                    subprocess.run(["./ray_tracer", "scenes/%s.json" % scene, bmp] + BENCH_SIZE,
                                   cwd=build, check=True)
                    walls.append(time.perf_counter() - start)
                result["bench"] = statistics.median(walls)
            results[scene] = result

    with open(os.path.join(out, "results.json"), "w") as f:
        json.dump(results, f, indent=2)
    if args.step not in steps:
        steps.append(args.step)
    with open(os.path.join(OUT, "steps.json"), "w") as f:
        json.dump(steps, f, indent=2)

    lines = ["## %s (vs %s)" % (args.step, previous or "-"), "",
             "| scene | exit | wall s | cpu s | 4320x2880 s | changed pixels |",
             "|---|---|---|---|---|---|"]
    for scene, r in results.items():
        lines.append("| %s | %d | %.3f | %.3f | %s | %s |" % (
            scene, r["exit"], r["wall"], r["cpu"],
            "%.3f" % r["bench"] if "bench" in r else "-",
            "-" if r["changed"] is None else r["changed"]))
    text = "\n".join(lines) + "\n\n"
    with open(os.path.join(OUT, "log.md"), "a") as f:
        f.write(text)
    print(text)
    if args.check and any(r["exit"] or r["changed"] for r in results.values()):
        raise SystemExit("check failed: a scene failed or changed")


if __name__ == "__main__":
    main()
