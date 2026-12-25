# ray_tracer

Simple C++ ray tracer, built from scratch using only the C++98 standard library and pthreads.

It reads a scene file (`.rt`) and writes a BMP image.

![Hall of mirrors](examples/mirrors.png)

## Build and run

On Linux (or WSL), with `clang++` and `make`:

```sh
make
./ray_tracer scenes/cube.rt cube.bmp              # 1080x720
./ray_tracer scenes/cube.rt cube.bmp 4320 2880    # custom size
./ray_tracer scenes/cube.rt cube.bmp 1080 720 1   # one worker thread (default: one per processor)
./ray_tracer scenes/cube.rt cube.bmp --accel=sah    # median (default), sah or linear
```

## Examples

| [Cube](scenes/cube.rt) | [Columns](scenes/columns.rt) |
|---|---|
| ![Cube](examples/cube.png) | ![Columns](examples/columns.png) |
| **[Cone garden](scenes/cones.rt)** | **[Hall of mirrors](scenes/mirrors.rt)** |
| ![Cone garden](examples/cones.png) | ![Hall of mirrors](examples/mirrors.png) |
| **[Orrery](scenes/orrery.rt)** | **[Gallery](scenes/gallery.rt)** |
| ![Orrery](examples/orrery.png) | ![Gallery](examples/gallery.png) |

## Scene format

One item per line. Blank lines and lines starting with `#` are ignored.
Vectors and colours are comma separated, without spaces; colours go from 0 to 255.

| Item | Syntax |
|---|---|
| Ambient light (also the background colour) | `A ratio color` |
| Camera | `C position forward fov` |
| Point light (white by default) | `l position intensity [color]` |
| Sphere | `sp center radius material` |
| Plane | `pl point normal material` |
| Cylinder (open) | `cy base axis radius height material` |
| Cone (open) | `co base axis radius height material` |
| Disk | `di center normal radius material` |
| Triangle | `tr vertex1 vertex2 vertex3 material` |
| Parallelogram | `pa corner adjacent1 adjacent2 material` |

A `material` is `color [ambient diffusion specular shininess mirror wrinkle]`.
The optional values default to `1 1 0 0 0 0` and can be omitted from the end.

Invalid or meaningless values are rejected, with the number of the line.

Scenes can also be written in JSON, with named materials: see
[scenes/README.md](scenes/README.md).

## Development

`make test` runs the tests (see [AGENTS.md](AGENTS.md) for the sanitizer builds).
`python3 tools/snapshot.py <name>` renders every scene, times it and counts the
pixels that changed since the previous run. See [AGENTS.md](AGENTS.md).
