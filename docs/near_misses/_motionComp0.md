# _motionComp0

The [draft](_motionComp0.c) emits 202 instructions against 203. The first
three differences are branches that cross the missing barrier. The packet
loop first differed much earlier when it used a local pointer to the current
record. Direct reads of the two source arrays through `_mbcont.rec[_mbcont.cur]`
recover the register choices in that loop.

The instruction at 0x1DD118 is `sync`. It orders the tag writes before the DMA
register writes. The draft marks the omission. Do not use it for a working
decoder without the barrier. A separate memory barrier macro is outside
AGENTS.md rule 23. The compiler also needs to keep the diagnostic string
with its original spelling and the reference tag buffer at 0x3514F4.
