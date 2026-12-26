# ray_tracer

Simple C++ ray tracer, built from scratch using only the C++98 standard library and pthreads.

It reads a scene file (JSON) and writes a BMP image.

![Hall of mirrors](examples/mirrors.png)

## Build and run

On Linux (or WSL), with `clang++` and `make`:

```sh
make
./ray_tracer scenes/cube.json cube.bmp              # 1080x720
./ray_tracer scenes/cube.json cube.bmp 4320 2880    # custom size
./ray_tracer scenes/cube.json cube.bmp 1080 720 1   # one worker thread (default: one per processor)
./ray_tracer scenes/cube.json cube.bmp --accel=sah    # median (default), sah or linear
```

## Examples

| [Cube](scenes/cube.json) | [Columns](scenes/columns.json) |
|---|---|
| ![Cube](examples/cube.png) | ![Columns](examples/columns.png) |
| **[Cone garden](scenes/cones.json)** | **[Hall of mirrors](scenes/mirrors.json)** |
| ![Cone garden](examples/cones.png) | ![Hall of mirrors](examples/mirrors.png) |
| **[Orrery](scenes/orrery.json)** | **[Gallery](scenes/gallery.json)** |
| ![Orrery](examples/orrery.png) | ![Gallery](examples/gallery.png) |

## Scene format

Scenes are JSON files with named materials, described in
[scenes/README.md](scenes/README.md). Invalid or meaningless values are
rejected, with their place in the file.

Scenes in the old `.rt` format are converted first:

```sh
python3 tools/rt2json.py scenes/legacy/cube.rt    # writes scenes/legacy/cube.json
```

## Development

`make test` runs the tests (see [AGENTS.md](AGENTS.md) for the sanitizer builds).
`python3 tools/snapshot.py <name>` renders every scene, times it and counts the
pixels that changed since the previous run. See [AGENTS.md](AGENTS.md).
