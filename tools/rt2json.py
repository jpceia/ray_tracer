#!/usr/bin/env python3
"""Convert .rt scenes to the JSON format.

Usage: rt2json.py scene.rt [...]    writes scene.json next to each file

The .rt format is no longer read by the ray tracer: this is its legacy support.
The layout of every line is checked here; whether the values make sense (such as
a positive radius) is checked by the ray tracer when it reads the result.
"""
import json
import re
import sys

NUMBER = re.compile(r"[+-]?(\d+(\.\d*)?|\.\d+)([eE][+-]?\d+)?$")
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
    if not NUMBER.match(text):
        raise ValueError("invalid number: " + text)
    return float(text) if re.search("[.eE]", text) else int(text)


def vector(text):
    parts = text.split(",")
    if len(parts) != 3:
        raise ValueError("three comma separated numbers expected: " + text)
    return [number(part) for part in parts]


def expect(values, least, most):
    if not least <= len(values) <= most:
        raise ValueError("missing values" if len(values) < least else "unexpected extra values")


def colour(text):
    rgb = vector(text)
    if all(isinstance(c, int) and 0 <= c <= 255 for c in rgb):
        return "#%02x%02x%02x" % tuple(rgb)
    return rgb


def read_item(kind, values, scene, lights, objects, materials):
    if kind == "A":
        expect(values, 2, 2)
        scene["ambient"] = {"ratio": number(values[0]), "color": colour(values[1])}
    elif kind == "C":  # the last camera of an .rt file is the one used
        expect(values, 3, 3)
        scene["cameras"] = [{"position": vector(values[0]), "direction": vector(values[1]),
                             "fov": number(values[2])}]
    elif kind == "l":
        expect(values, 2, 3)
        light = {"position": vector(values[0]), "intensity": number(values[1])}
        if len(values) > 2:
            light["color"] = colour(values[2])
        lights.append(light)
    elif kind in SHAPES:
        name, fields = SHAPES[kind]
        expect(values, len(fields) + 1, len(fields) + 1 + len(MATERIAL))
        item = {"type": name}
        for field, text in zip(fields, values):
            if field == "v":
                item.setdefault("vertices", []).append(vector(text))
            elif field in ("radius", "height"):
                item[field] = number(text)
            else:
                item[field] = vector(text)
        rest = values[len(fields):]
        material = {"color": colour(rest[0])}
        material.update(zip(MATERIAL, map(number, rest[1:])))
        key = json.dumps(material)
        item["material"] = materials.setdefault(key, "m%d" % (len(materials) + 1))
        objects.append(item)
    else:
        raise ValueError("unknown item: " + kind)


def convert(lines):
    scene = {}
    materials = {}  # JSON text of the material -> name
    lights, objects = [], []
    for index, line in enumerate(lines, 1):
        words = re.sub(r"\s*,\s*", ",", line).split()
        if not words or words[0].startswith("#"):
            continue
        try:
            read_item(words[0], words[1:], scene, lights, objects, materials)
        except ValueError as error:
            raise ValueError("line %d: %s" % (index, error))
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
        try:
            with open(path) as f:
                scene = convert(f.read().splitlines())
        except (OSError, ValueError) as error:
            sys.exit("%s: %s" % (path, error))
        target = (path[:-3] if path.endswith(".rt") else path) + ".json"
        with open(target, "w", newline="\n") as f:
            f.write(dump(scene))
        print(target)


if __name__ == "__main__":
    main(sys.argv[1:])
