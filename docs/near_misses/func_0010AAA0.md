# func_0010AAA0 (0x10AAA0)

State: near 17 of 442 (see [../NEAR_MISSES.md](../NEAR_MISSES.md)).

Sky model draw: unlit, fog-by-distance strips sent as GIF packets (called with D_002059F0). Would be `gfx/sky_draw.c` (0x10AAA0-0x10B188).

Same length as retail. A separate counter for the strip's vertex count (the draft had reused the projection counter, which crosses calls and took a saved register) gives 17. What is left is register choice: `&icol` and the next strip count swap two saved registers, and `adc` and the strip-vertex pointer swap two temporaries. Moving `adc = 0` before the pointer, other declaration orders and computing the next count later change nothing. Permuter candidate.

Steps that helped: the 3-point clip flag as a ternary (the remainder loop keeps the `if`); `pair[1]` (TEX0) written before `pair[0]`; `strip = ref` before the sync call; tag stores in the order vert.w2, tex.w0-3, vert.w3, fog; a fresh strip-count variable with `next = left - 1 ... left = next`.

Before it can land: header views for the strip TEX0/TEX1 words (the draft casts), a VU0 copy macro, and 32 spare stack bytes after `icol`.
