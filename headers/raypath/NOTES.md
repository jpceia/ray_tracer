# Curved light: notes and open work

## Shadows are not implemented for curved light

Primary and reflected rays follow the curved path. Shadow rays do not: they go
straight to the light, and only the horizon or throat itself blocks them
(`RayPath::hides`). So shadows, highlights and the side of a surface that a light
reaches are all computed as if light from the lamps did not bend.

Doing it properly means finding the curved paths that join a point to a light:

- it is a boundary value problem: the direction to leave the point in is unknown
  and has to be searched for (for example by shooting rays and correcting);
- there can be several paths to the same light, or none;
- the bending also focuses or spreads the light, which changes its intensity.

An alternative is to trace from the lights instead (photon mapping).

## To do

- [ ] Curved shadow rays, as above.
- [ ] Interpolate where the bending hardly varies, instead of tracing every
  pixel whenever `bends()` is true. Estimate of the error inside a block, from
  the distance `b` at which the pixel ray passes a hole: `rs D^2 L / (2 b^3)`,
  with `D` the width of the block at the hole and `L` the distance from the hole
  to the background. Corners must hit the same object, and textured surfaces
  also need the arrival direction interpolated. Not implemented or measured.
- [ ] Rotating black holes (Kerr). Paths no longer stay in a plane, the horizon
  and the dark region are not round, and light is dragged by the rotation, so
  the equations of motion are a different and larger system.
- [ ] Accretion disk.
- [ ] A sky image, to see the bending where no object is behind.

## Approximations

- Several black holes add their accelerations; general relativity has no such
  exact solution.
- The camera is placed and aimed as in flat space, which is only accurate far
  from a hole.

## Wormhole

- Both mouths are in the same room, while the Ellis solution joins two separate
  spaces. Every ray is turned by both mouths.
- Light from a lamp does not go through the wormhole.
- It cannot be combined with black holes.
- [ ] A second scene on the other side.
