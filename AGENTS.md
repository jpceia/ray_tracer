# Agent notes

C++98 ray tracer: reads a JSON scene file and writes a BMP image.

## Layout

- `src/`, `headers/` - sources (`hittable/` geometry, `scene/` scene reading, `task/` thread pool)
- `headers/antialias/`, `src/antialias/` - which pixels get more samples
- `headers/profile/`, `src/profile/` - timers and counters of profile and debug builds
- `headers/accel/`, `src/accel/` - how rays find the shapes they hit (see `headers/accel/README.md`)
- `headers/scene/`, `src/scene/` - the scene formats (see `scenes/README.md`); `headers/texture/`, `src/texture/` - image textures; `headers/relief/`, `src/relief/` - bump and parallax mapping; `headers/third_party/` - picojson, stb_image
- `scenes/` - example scenes shown in the README; `scenes/edge/` - missing sections; `scenes/libraries/` - shared materials; `scenes/legacy/` - an old `.rt` scene
- `examples/` - committed renders used by the README
- `tools/snapshot.py` - build, render, time and compare every scene

## Build and run

Linux (on Windows use WSL) with `clang++` and `make`:

```sh
make
./ray_tracer scenes/cube.json cube.bmp
```

## Checking a change

```sh
make test                              # unit and command line tests
make SANITIZE=address,undefined test   # memory errors and undefined behaviour
make SANITIZE=thread test              # data races
make PROFILE=1                         # obj/profile/ray_tracer prints where the time goes
```

Unit tests live in `tests/unit/` (harness in `tests/test.hpp`), command line
tests in `tests/cli.py`. A bug fix comes with a test that fails without it.

```sh
python3 tools/snapshot.py <step-name> [--runs N]
```

Builds a temporary copy of the working tree, renders every scene into
`snapshots/<step-name>/` (ignored by git), and reports timings and the number of
pixels that differ from the previous step.

## Rules

- Code must compile with `-std=c++98 -Wall -Wextra -Werror -pedantic-errors`.
- Code, comments and commit messages in English.
- One commit per logical change.
- Renders must be deterministic: no shared random state between threads.
