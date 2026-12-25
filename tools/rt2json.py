#!/usr/bin/env python3
"""Convert .rt scenes to the JSON format.

Usage: rt2json.py scene.rt [...]    writes scene.json next to each file

The values are checked by the ray tracer when the scene is read, not here.
"""
import json
import sys

MATERIAL = ("ambient", "diffusion", "specular", "shininess", "mirror", "wrinkle")
SHAPES = {
    "sp": ("sphere", ("center", "radius")),
    "pl": ("plane", ("point", "normal")),
    "cy": ("cylinder", ("base", "axis", "radius", "height")),
    "co": ("cone", ("base", "axis", "radius", "height")),
    "di": ("disk", ("center", "normal", "radius")),
    "tr": ("triangle", ("v", "v", "v")),
    "pa": ("parallelogram", ("v", "v", "v")),
}


def number(text):
    try:
        return int(text)
    except ValueError:
        return float(text)


def vector(text):
    return [number(part) for part in text.split(",")]


def colour(text):
    rgb = vector(text)
    if all(isinstance(c, int) and 0 <= c <= 255 for c in rgb):
        return "#%02x%02x%02x" % tuple(rgb)
    return rgb


def convert(lines):
    scene = {}
    materials = {}  # JSON text of the material -> name
    lights, objects = [], []
    for line in lines:
        words = line.split()
        if not words or words[0].startswith("#"):
            continue
        kind, values = words[0], words[1:]
        if kind == "A":
            scene["ambient"] = {"ratio": number(values[0]), "color": colour(values[1])}
        elif kind == "C":  # the last camera of an .rt file is the one used
            scene["cameras"] = [{"position": vector(values[0]), "direction": vector(values[1]),
                                 "fov": number(values[2])}]
        elif kind == "l":
            light = {"position": vector(values[0]), "intensity": number(values[1])}
            if len(values) > 2:
                light["color"] = colour(values[2])
            lights.append(light)
        elif kind in SHAPES:
            name, fields = SHAPES[kind]
            item = {"type": name}
            for field, text in zip(fields, values):
                if field == "v":
                    item.setdefault("vertices", []).append(vector(text))
                else:
                    item[field] = vector(text) if "," in text else number(text)
            rest = values[len(fields):]
            material = {"color": colour(rest[0])}
            material.update(zip(MATERIAL, map(number, rest[1:])))
            key = json.dumps(material)
            item["material"] = materials.setdefault(key, "m%d" % (len(materials) + 1))
            objects.append(item)
        else:
            raise ValueError("unknown item: " + kind)
    if lights:
        scene["lights"] = lights
    if materials:
        scene["materials"] = {name: json.loads(key) for key, name in materials.items()}
    scene["objects"] = objects
    return scene


def dump(scene):
    """One light, material or object per line."""
    parts = []
    for key, value in scene.items():
        if key in ("lights", "objects", "cameras"):
            body = ",\n".join("    " + json.dumps(v) for v in value)
            text = "[\n%s\n  ]" % body if value else "[]"
        elif key == "materials":
            body = ",\n".join("    %s: %s" % (json.dumps(k), json.dumps(v)) for k, v in value.items())
            text = "{\n%s\n  }" % body
        else:
            text = json.dumps(value)
        parts.append('  "%s": %s' % (key, text))
    return "{\n%s\n}\n" % ",\n".join(parts)


def main(paths):
    if not paths:
        sys.exit(__doc__)
    for path in paths:
        with open(path) as f:
            scene = convert(f.read().splitlines())
        target = (path[:-3] if path.endswith(".rt") else path) + ".json"
        with open(target, "w", newline="\n") as f:
            f.write(dump(scene))
        print(target)


if __name__ == "__main__":
    main(sys.argv[1:])
