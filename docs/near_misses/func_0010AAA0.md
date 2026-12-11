# func_0010AAA0 (0x10AAA0)

State: near 30 of 442 (see [../NEAR_MISSES.md](../NEAR_MISSES.md)).

Sky model draw: unlit, fog-by-distance strips sent as GIF packets (called with D_002059F0). Would be `gfx/sky_draw.c` (0x10AAA0-0x10B188).

One instruction short: retail keeps a strip-count copy and `&icol` in saved registers; the rest is register choice in the strip loop.

Steps that helped: the 3-point clip flag as a ternary (the remainder loop keeps the `if`); `pair[1]` (TEX0) written before `pair[0]`; `strip = ref` before the sync call; tag stores in the order vert.w2, tex.w0-3, vert.w3, fog; a fresh strip-count variable with `next = left - 1 ... left = next`.

Before it can land: header views for the strip TEX0/TEX1 words (the draft casts), a VU0 copy macro, and 32 spare stack bytes after `icol`.
