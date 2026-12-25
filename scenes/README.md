# Scene formats

The format is chosen by the extension: `.rt` (see the main README) or `.json`.

```json
{
  "libraries": ["materials.json"],
  "ambient": { "ratio": 0.2, "color": "white" },
  "cameras": [ { "name": "front", "position": [0, 0, -20], "direction": [0, 0, 1], "fov": 70 } ],
  "lights": [ { "position": [-12, 7, -10], "intensity": 0.5, "color": "#ffffff" } ],
  "materials": { "chrome": { "color": [140, 140, 140], "specular": 0.9, "mirror": 0.5 } },
  "objects": [ { "type": "sphere", "center": [0, 1, -1], "radius": 0.6, "material": "chrome" } ]
}
```

Every section is optional. Unknown keys and invalid values are errors, reported
with their place, such as `objects[3].radius`. If a key is repeated in an object,
the last one is used. Only the first camera is rendered for now.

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

`color` is required. `ambient` and `diffusion` default to 1; `specular`,
`shininess`, `mirror` and `wrinkle` to 0.

`libraries` lists files that hold only materials, by name, such as
`materials.json`. Paths are relative to the scene. Later definitions replace
earlier ones, and those of the scene replace those of the libraries.

## Colours

`"#rrggbb"`, `[r, g, b]` from 0 to 255, or one of: black, white, gray, grey,
silver, red, maroon, orange, yellow, olive, lime, green, cyan, teal, blue, navy,
magenta, purple, pink, brown, gold (CSS values: `green` is `#008000`).

## Converting

```sh
python3 tools/rt2json.py scenes/cube.rt   # writes scenes/cube.json
```
