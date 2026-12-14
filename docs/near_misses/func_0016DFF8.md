# func_0016DFF8 (0x16DFF8)

State: exact; waits on func_001694A0 (see [../NEAR_MISSES.md](../NEAR_MISSES.md)).

Draws the seven element badges with their values in one row.

Shared data: it copies the 0x80-byte element-name local initialiser that func_001694A0 owns
(and never reads the copy).

What made it exact: `x = pos_x + i * 56 + 48;` computed in the loop body and the badge and the
value text placed from it (`x - 28` for the text), and the colour read into a local before the
text call.
