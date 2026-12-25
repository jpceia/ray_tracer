# accel: finding what a ray hits

The renderer asks two questions of each ray: what is the closest hit, and is
anything in the way of a light. This module answers them. The rest of the program
only sees the `Accelerator` interface.

```
Accelerator              interface and the rules for choosing a hit
|-- LinearAccelerator    tests every shape (reference for the tests)
`-- BVHAccelerator       tree of bounding boxes (abstract: no way to split)
    |-- MedianAccelerator  halves at the median (default)
    `-- SAHAccelerator     surface area heuristic

BoundingBox              box and ray test, also used by BoundedHittable
```

The shapes are a separate hierarchy, in `hittable/`:

```
AHittable                hit() and bounds()
|-- Plane                infinite: bounds() is NULL
`-- BoundedHittable      tests its box before the shape
    |-- Sphere, Disk, Cylinder, Cone
    `-- APlaneSurface -- Triangle, Parallelogram
```

## Adding a shape

Derive from `BoundedHittable`, give the constructor the box of the shape and
implement `_hit_shape`. Nothing in this module changes. An infinite shape derives
from `AHittable` instead.

## Adding an accelerator

Derive from `Accelerator`, implement `build`, `closest` and `occluded`, and use
`test_closest` and `test_occluder` so that ties are solved the same way. Install
its name to `create_accelerator` (used by `--accel=`) and compare it with
`LinearAccelerator` in
`tests/unit/test_accel.cpp`.
