# func_0016CAC0 (0x16CAC0)

State: near 771 of 827; blocked by func_0016B6F0 (see [../NEAR_MISSES.md](../NEAR_MISSES.md)).

Shared data: it prints through the plain string format, owned by func_0016B6F0.

The draft needs `extern char D_00342E38[][8];` (header diff) and is 2 instructions longer than
retail; opcode-aligned, 168 of 827 differ (the stored draft before this pass: 208).

Retail keeps `top`, a giv and the giv `row * 14 + 2` in stack slots (0x74, 0x78, 0x7C). Writing
the row coordinates as `list->pos_y + top + (row * 14 + 2)` and `list->pos_y + 2 + (top + row *
14)` gives the first two spills at retail's slots; the third is still a register. Tried without
change: declaration order; a `row_y` local (758 of 809).
