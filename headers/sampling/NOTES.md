# Adaptive sampling: work paused

State of the `adaptive-sampling` branch and what was learned. The design is
described in [README.md](README.md). The default is still the old method
(`block`); the new one is opt-in with `--sampling=adaptive`.

## Result

Better quality on most example scenes, **no speed gain**.

Seconds / wrong pixels at 4320x2880, against tracing every pixel (16 threads):

| scene | full | block | adaptive |
|---|---|---|---|
| columns | 1.53 | 0.70 / 0.000% | 0.66 / 0.000% |
| cones | 0.88 | 0.54 / 0.000% | 0.53 / 0.005% |
| cube | 0.78 | 0.60 / 0.012% | 0.62 / 0.000% |
| gallery | 0.92 | 0.64 / 0.001% | 0.63 / 0.002% |
| mirrors | 5.05 | 4.73 / 0.052% | 4.85 / 0.009% |
| orrery | 0.90 | 0.58 / 0.001% | 0.60 / 0.001% |

At 1080x720 it is clearly better on `columns`, `mirrors` and `cube`, and worse
on `cones` and `gallery`, in isolated pixels on shiny surfaces.

## Where the time goes

Phases at 4320x2880 with `block`, in seconds. Sampling only changes the first
pass, which is why it cannot make the render much faster.

| scene | load | first pass | gradient | anti-aliasing | write | pixels anti-aliased |
|---|---|---|---|---|---|---|
| columns | 0.05 | 0.28 | 0.15 | 0.11 | 0.03 | 2.8% |
| cones | 0.05 | 0.19 | 0.16 | 0.07 | 0.03 | 2.2% |
| gallery | 0.05 | 0.21 | 0.16 | 0.15 | 0.04 | 5.3% |
| mirrors | 0.05 | 1.15 | 0.20 | 3.25 | 0.04 | 47% |
| orrery | 0.05 | 0.20 | 0.18 | 0.11 | 0.04 | 3.7% |

## Things tried

- Starting step 8 or 16 instead of 4: loses the shadows of tiny objects
  (`orrery`), and was not faster.
- Keeping the whole path of the ray in each sample: about 70 bytes per pixel,
  slower than tracing everything. It is now a hash.
- Comparing the path without always tracing rough surfaces: the noise of the
  wrinkle is not visible in the path, and the error stays high (`mirrors`).

## Ideas for later

1. **Gradient pass** (independent of the sampler): it runs in one thread and
   allocates three temporary images. It is 25 to 30% of the time on the simple
   scenes, and could be made parallel without changing the image.
2. **Anti-aliasing on `mirrors`**: 70% of the time. To check whether the noise of
   the rough floor is being taken for edges. Subdividing a pixel only while the
   paths differ is one option.
3. Add the specular highlight to the path: probably the cause of the errors on
   `cones` and `gallery`, not confirmed.
4. Render with a time budget: coarse image first, then refine while time lasts.

## Known limits

- Shadows and reflections smaller than the step can fall between samples.
- A thin shape lying diagonally has a wide box on the screen, so it is not
  recognised as small.
