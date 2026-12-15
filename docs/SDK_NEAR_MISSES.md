# Unmatched SDK functions

This list covers the SDK and library entries in the function report. The
[game list](NEAR_MISSES.md) covers the rest. Each linked draft is a local
compiler comparison. The numbers count differing instruction positions
after masking relocations, including missing or extra words. Only a full
build and a matching function report can move an entry off this list.

The 3 C drafts were recompiled on 2026-12-14. Two omit hardware operations
and the third reads arguments its callers omit and can return an
uninitialised value. The cache write-back routine has
a separate assembly analysis.

The trials use the SDK compiler selected by `tools/compile_c.sh`. When
trying a draft, compile it in its SDK directory. The game compiler uses
different optimisation and small-data settings.

## Current work

| Address | Function | Bytes | Result | Details |
| --- | --- | ---: | --- | --- |
| 0x1E28D0 | `sceSdRemote` | 528 | 0 of 132 positions (blocked by rule) | [Draft](near_misses/sceSdRemote.c) and [notes](near_misses/sceSdRemote.md) |

## Deferred for a hardware-specific PR

These three functions remain in the full report. Together they account
for 1,616 bytes. The current pass keeps the original assembly and leaves
[rule 23](../AGENTS.md) unchanged.

| Address | Function | Bytes | Result | Details |
| --- | --- | ---: | --- | --- |
| 0x1D4028 | `sceSifInitCmd` | 632 | 155 of 158 positions (blocked) | [Partial draft](near_misses/sceSifInitCmd.c) and [interrupt-control gaps](near_misses/sceSifInitCmd.md) |
| 0x1D4630 | `sceSifWriteBackDCache` | 172 | Hardware instructions | [Range calculation, loop structure and required cache operations](near_misses/sceSifWriteBackDCache.md) |
| 0x1DCF60 | `_motionComp0` | 812 | 94 of 203 positions (blocked) | [Draft](near_misses/_motionComp0.c) and [notes](near_misses/_motionComp0.md) |

The follow-up should explain which operations need a target-specific
implementation and which parts can stay in C. The current evidence is
from the US disassembly and the period compiler checks in the linked notes.

- `sceSifInitCmd` uses `di`, `sync.p` and a COP0 status read before
  changing the command handlers. It restores interrupts with `ei`.
  Ordinary C assignments cannot change those processor controls.
- `sceSifWriteBackDCache` operates on 64-byte lines with nine cache
  instruction sites and eleven ordering barriers. A prefetch hint cannot
  perform the required write-back.
- `_motionComp0` executes `sync` at 0x1DD118 after writing tags and
  before programming DMA. Volatile accesses alone do not issue this
  processor barrier.

A replacement would need an explicit decision on permitted instructions
and matching lint coverage. The portable portion should keep the handler
setup, cache range arithmetic and packet construction readable and leave
those hardware operations at the boundary.
