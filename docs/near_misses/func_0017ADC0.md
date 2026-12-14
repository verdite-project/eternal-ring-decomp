# func_0017ADC0 (0x17ADC0)

State: near 30 of 143, second pass (see [../NEAR_MISSES.md](../NEAR_MISSES.md)). Permuter candidate.

Message window fill: draws one flat-coloured rectangle at (x, y, width, height) with the colour split into its RGB bytes and the given alpha, then waits for the GIF transfer to finish.

Second pass: the packet code is written in the function, not as a `static inline` copy of `func_00108A18`. An inline function's pointer parameter becomes a pseudo of its own (the colour array address landed in a register, `daddu ..., $29, $0`), while retail reads the colour words straight off the stack pointer. With the body in the function:

- an `area = SPR_GIF_AREA` local for the tag stores and for the cursor read and store in the vertex loop gives retail's base register for the tag (cursor first, then the four words) and the in-loop `lui` load and `lui $1` store of the cursor (through `SPR_GIF_AREA->` in the loop, loop.c hoists both addresses; `*&` on the store alone still hoists the load);
- `vert = verts;` before the loop gives the single vertex pointer retail steps (indexing `verts[i]` makes four);
- the colour words first, then the first vertex, then the second (retail's stack store order) and `(color & 0xFF0000) >> 16` for retail's `srl`.

Every register is retail's. Left (30 instructions): the schedule only. Retail loads `gif_packet_index` first, interleaves the tag constants one slot later with the stack stores, and starts the loop with the cursor load (the same tie the `func_00108A18` row describes). Moving the `area` statements to the top or splitting them made it 61.

Earlier first pass: 68 with the inline form; storing through `cursor->qw` or an area pointer parameter did not help.
