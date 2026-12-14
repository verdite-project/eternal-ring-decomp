# func_0017ADC0 (0x17ADC0)

State: near 68 of 143, first pass (see [../NEAR_MISSES.md](../NEAR_MISSES.md)).

Message window fill: draws one flat-coloured rectangle at (x, y, width, height) with the colour split into its RGB bytes and the given alpha, then waits for the GIF transfer to finish.

The packet part is the body of `func_00108A18` inlined (its near-miss draft, written as a `static inline` taking the colour array, the two vertices and the prim word). The send call has to go through `CALL_UNPROTOTYPED`, which fixes the `gif_packet_index == 0` flip. The caller adds the screen origin to width and height first, computes the second vertex before the first, then sets the alpha state (`GsState_SetAlpha(0, 1, 0, 1, 0, 0)`) and spins on the DMA channel and GIF status.

What is left: retail stores the whole tag through one scratchpad base register and reloads the cursor after the tag stores, addresses the colour array straight off the stack pointer, and schedules the vertex loop differently.

Tried: the area pointer as a local (no change), storing through `cursor->qw` (no change).
