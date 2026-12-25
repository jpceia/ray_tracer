# sampling: which pixels are traced

`Scenario::draw` asks a `Sampler` for the image at one sample per pixel, then
anti-aliases the edges.

```
Sampler              interface, and running tasks in threads
|-- BlockSampler     4x4 blocks judged by the colour of their corners (default)
|-- AdaptiveSampler  recursive refinement following the path of the rays
`-- FullSampler      every pixel (reference)
```

## AdaptiveSampler

```
trace a grid with step 4
for h = 4, 2:
    center of each square: compare its 4 corners
    middle of each side:   compare its 2 ends
    if they agree interpolate, else trace
```

Points agree if their rays met the same shapes, with the same lights blocked, in
the direct hit and in every reflection (kept as a hash, `PathSignature`), and
have similar colours. Rough surfaces are always traced. Shapes that look small on the screen,
found by projecting their bounding boxes, are always traced where they appear.

A step of 8 traces fewer pixels but loses the shadows of tiny objects, and was
not faster on the example scenes.

Known limits: a tiny detail seen only in a mirror or as a shadow can still fall
between points, and so can a thin shape lying diagonally across the screen.
