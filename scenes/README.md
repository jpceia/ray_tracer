# Scene formats

Scenes are `.json` files.

```json
{
  "libraries": ["libraries/materials.json"],
  "ambient": { "ratio": 0.2, "color": "white" },
  "cameras": [ { "name": "front", "position": [0, 0, -20], "direction": [0, 0, 1], "fov": 70 } ],
  "lights": [ { "position": [-12, 7, -10], "intensity": 0.5, "color": "#ffffff" } ],
  "materials": { "chrome": { "color": [140, 140, 140], "specular": 0.9, "mirror": 0.5 } },
  "objects": [ { "type": "sphere", "center": [0, 1, -1], "radius": 0.6, "material": "chrome" } ]
}
```

Every section is optional. Unknown keys and invalid values are errors, reported
with their place, such as `objects[3].radius`. If a key is repeated in an object,
the last one is used.

## Cameras

Each camera produces an image. With several of them, `image.bmp` becomes
`image_<name>.bmp`, such as `image_front.bmp`. A camera without a name is called
`camera1`, `camera2` and so on. Names are limited to letters, digits, `-` and
`_`, and cannot be repeated.

## Objects

| type | keys |
|---|---|
| `sphere` | `center`, `radius` |
| `plane` | `point`, `normal` |
| `cylinder`, `cone` (open) | `base`, `axis`, `radius`, `height` |
| `disk` | `center`, `normal`, `radius` |
| `triangle` | `vertices`: three points |
| `parallelogram` | `vertices`: a corner and its two adjacent points |

`material` is the name of a material or a material itself.

## Materials

`color` is required unless there is a `texture`. `ambient` and `diffusion` default to 1; `specular`,
`shininess`, `mirror` and `wrinkle` to 0.

`libraries` lists files that hold only materials, by name, such as
`libraries/materials.json`. Paths are relative to the scene. Later definitions replace
earlier ones, and those of the scene replace those of the libraries.

## Textures

A material can have an image instead of, or tinted by, its `color`:

```json
"brick": { "texture": { "file": "textures/brick.jpg", "scale": 4 } }
```

PNG, JPEG and BMP files are accepted; the path is relative to the file that
defines the material. `scale` (default 1) is the size of one image:

| shape | how the image lies on it | `scale` |
|---|---|---|
| plane, disk | tiled, one tile centered on the point or center | world units |
| sphere | longitude and latitude, the middle facing -z | fraction of the sphere |
| cylinder, cone | around the axis, the middle facing -z | fraction of the surface |
| triangle, parallelogram | first vertex at the bottom left, the others give the two sides | fraction of the sides |

An image reads correctly from the side the normal points to.

## Relief

A grey height map gives a material relief: white is the surface and black lies
`depth` (world units, default 0.05) below it.

```json
"brick": {
  "texture": { "file": "textures/brick.jpg", "scale": 3 },
  "relief": { "technique": "parallax", "file": "textures/brick_height.jpg", "depth": 0.12 }
}
```

| `technique` | what it does |
|---|---|
| `bump` (default) | tilts the normal, so that the light shows the relief |
| `parallax` | also moves the image with the view angle, raised parts covering hollow ones |

`scale` places the height map as in textures, and defaults to the scale of the
texture. The outline of the shape and its shadows stay smooth. `--relief=bump`,
`--relief=parallax` or `--relief=off` on the command line replaces the technique
of every material.

## Black holes

```json
"black_holes": [ { "center": [0, 1.2, 0], "radius": 0.25 } ]
```

Light bends around them, as around black holes that do not rotate
(Schwarzschild); `radius` is the one of the event horizon. The black disk seen
is about 2.6 times larger. With several holes their effects are added, which is
only an approximation of general relativity. Shadows are still cast along
straight lines, only the horizons blocking them, and every pixel is traced, so
rendering is much slower.

Tiny holes, as in `microholes.json`, hardly show any black but still bend the
light around them: the ring they form shrinks with the square root of the
radius, the black disk with the radius itself.

A ball around a hole (`heavyballs.json`) looks like a very dense object: outside
it, gravity is the same as that of the hole alone. The ball must be larger than
the black disk, 2.6 times the horizon radius, to hide it.

## Wormhole

```json
"wormhole": { "mouths": [ { "center": [-2.8, 0.7, 0] }, { "center": [2.8, 0.7, 0] } ], "radius": 1.3 }
```

An Ellis wormhole of throat `radius`: each mouth shows, like a window, what is
behind the other one, and light passing outside is bent a little. Both mouths
being in the same room is an approximation. It cannot be combined with black
holes; shadows are straight and every pixel is traced, as with them.

## Colours

`"#rrggbb"`, `[r, g, b]` from 0 to 255, or one of: black, white, gray, grey,
silver, red, maroon, orange, yellow, olive, lime, green, cyan, teal, blue, navy,
magenta, purple, pink, brown, gold (CSS values: `green` is `#008000`).

## Legacy `.rt` scenes

The ray tracer no longer reads them. `tools/rt2json.py` converts them:

```sh
python3 tools/rt2json.py scenes/legacy/cube.rt   # writes scenes/legacy/cube.json
```

One item per line, values separated by blanks, vectors and colours as `x,y,z`.
Lines starting with `#` are comments.

| item | line |
|---|---|
| ambient light | `A ratio color` |
| camera | `C position direction fov` |
| light | `l position intensity [color]` |
| sphere, plane | `sp center radius material`, `pl point normal material` |
| cylinder, cone | `cy base axis radius height material`, `co ...` |
| disk | `di center normal radius material` |
| triangle, parallelogram | `tr v1 v2 v3 material`, `pa corner adjacent1 adjacent2 material` |

A `material` is `color [ambient diffusion specular shininess mirror wrinkle]`.
