# func_001C2FC8 (0x1C2FC8)

State: exact, blocked by rule; waits on func_001C2448 (see [../NEAR_MISSES.md](../NEAR_MISSES.md)).

Makes the save directory of the active slot when the slot has none yet.

Shared data: the save directory path prefix string is owned by func_001C2448 (still asm, its first
user in the file). The function's own short name format is in `.sdata` and not shared.

The draft is byte-identical as `s32` with the `sceMcMkdir` result returned on the taken path and no
`return` on the other one. func_001C3118 tests that value (`== 0`) after each call, so the function
returns a value in the source. A `void` version is also byte-identical, but then func_001C3118 cannot
use the value; an `s32 result` local left uninitialised on the other path is 7 instructions off.
So it is blocked by the rule on value-returning functions without a `return` on every path, as well
as by func_001C2448.
