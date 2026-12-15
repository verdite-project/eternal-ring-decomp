# Unmatched game functions

Each remaining game function now has a source unit and an `INCLUDE_ASM`
line. The list comes from the build's
objdiff report (`build/report.json` after `make progress`) at the date in
[PLAN.md](PLAN.md); everything else in a row comes from the attempts made on it so far. Rows
are grouped by address range, with one line on what that stretch of code is
([PLAN.md](PLAN.md) has the full map).

The [drafts directory](near_misses/) contains the remaining C attempts, notes
and proposed header changes. The normal build and lint exclude these files.
Rule 22 of [AGENTS.md](../AGENTS.md) keeps unfinished code in this directory.

## Reading the table

All 14 game drafts were compiled again with the current shared headers on
2026-12-14. The separate [SDK report](SDK_NEAR_MISSES.md) accounts for
the remaining 4 library functions. No previous match was lost in the
clean build.

- **Address, name and size** identify the retail function. Size is in bytes.
- **Unit** gives the path relative to `src/game/`.
- **Near N of M** counts instruction positions that differ after masking
  relocations. M is the longer of the draft and the retail routine, so a missing
  or extra word counts as a difference. A short or long draft is identified
  in the state column. Where shown, **aligned** compares runs of opcodes first.
  A single insertion can change many positions while leaving a low aligned count.
- **Exact, blocked by rule** means that all compared instructions agree but
  a return value or local read can be undefined. These functions still use assembly.
- **Blocked by another function** identifies shared strings or initialisers
  emitted with the first user in the unit.
- **Attempt** links the C, notes and any header edits needed for isolated
  comparison. Some pairs share notes or proposed headers. Historical results
  in those notes use the layouts and compiler comparisons available at the time.

The initial pass started with 158 unmatched game functions and matched nine.
The subsequent pass started at 2,681 game functions and 762 SDK functions in
C. It added 135 game functions and 13 SDK functions. The table below
reflects the combined result.

## Trying a draft

[BUILD.md](BUILD.md) explains the build and the unit tools; [MATCHING.md](MATCHING.md) lists
the code-generation facts found so far, each with an example (read it before starting: many
rows below were closed or moved by one of those facts). In short:

1. Open the unit named in the row. To check neighbouring function and
   literal ranges, run `tools/unit.py funcs <start> <end>`.
2. Replace the `INCLUDE_ASM(<name>);` line with the draft's function, apply the header diff if
   there is one, and fix what the tree has renamed since.
3. `make` (or `./build.sh`), then `tools/match.py diff <unit>` for a side-by-side of the
   function against retail.
4. Only the build's SHA-1 check decides: `build/er.rom: OK (matches retail)`. `tools/match.py
   diff` masks `$gp` offsets and prints OK for functions that are still `INCLUDE_ASM`.
5. A match lands under the rules in [AGENTS.md](../AGENTS.md) (names, one declaration each, no
   casts, zero lint findings in a new file); then delete the draft and its row here.

Numbers per state are in [PLAN.md](PLAN.md), "What is left".

## 0x1000C0-0x1045E8: Boot, main loop, title sequence, memory arenas, model file loaders

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x101F20 | `func_00101F20` | 4,668 | `core/title_sequence.c` | near 4 of 1,167 | Four positions differ at the fade exit. The untextured triangles still consume unwritten arguments. | [func_00101F20.c](near_misses/func_00101F20.c) [notes](near_misses/func_00101F20.md) |

## 0x1045E8-0x109FD8: Graphics: VU0 model draws that build GIF packets, VIF1 model packet senders, immediate-mode GIF primitives, per-bone textured strip draws

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x104D48 | `func_00104D48` | 5,348 | `gfx/model_gif_draw.c` | near 8 of 1,337 (9 aligned) | The cursor increment now follows the clip test. The ST and clip registers and the order of the clip load still differ. | [func_00104D48.c](near_misses/func_00104D48.c) [notes](near_misses/func_00104D48.md) [headers](near_misses/func_00109FD8.headers.diff) |
| 0x106230 | `func_00106230` | 2,052 | `gfx/model_gif_draw.c` | near 3 of 513 (2 aligned) | Only the screen clip load and the two instructions updating the clip history are out of order. | [func_00106230.c](near_misses/func_00106230.c) [notes](near_misses/func_00106230.md) [headers](near_misses/func_00109FD8.headers.diff) |
| 0x106A38 | `func_00106A38` | 4,136 | `gfx/model_gif_draw.c` | near 198 of 1,034 (2 short, 34 aligned) | The part and link table loads agree. Retail forms an unused environment address in the first pass and computes its base again in the second. | [func_00106A38.c](near_misses/func_00106A38.c) [notes](near_misses/func_00106A38.md) [headers](near_misses/func_00109FD8.headers.diff) |

## 0x109FD8-0x110CB0: Graphics: fogged strip and sky draws, screen overlays, particle draw, VU0 projection, GS state setters

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x109FD8 | `func_00109FD8` | 1,368 | `gfx/model_strip_draw.c` | near 3 of 342 (2 aligned) | The cursor now advances at the end of the loop. The clip load follows the history shift and mask. | [func_00109FD8.c](near_misses/func_00109FD8.c) [notes](near_misses/func_00109FD8.md) [headers](near_misses/func_00109FD8.headers.diff) |
| 0x10A530 | `func_0010A530` | 1,392 | `gfx/model_strip_draw.c` | near 3 of 348 (2 aligned) | The clip load follows the history shift and mask, as in the other fog draw. | [func_0010A530.c](near_misses/func_0010A530.c) [notes](near_misses/func_00109FD8.md) [headers](near_misses/func_00109FD8.headers.diff) |

## 0x119FE0-0x11E488: The player's first-person controller (per-frame update, turning, weapon model, death camera) and the two per-stage player collision movers

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x11CF80 | `func_0011CF80` | 2,652 | `collision/movement.c` | near 7 of 663 | The health update now agrees. Register choices still differ in the floor-kind tests. An actor-only landing can leave the floor model unset. | [func_0011CF80.c](near_misses/func_0011CF80.c) [notes](near_misses/func_0011CF80.md) |
| 0x11D9E0 | `func_0011D9E0` | 2,728 | `collision/movement.c` | near 7 of 682 | The health update now agrees. Register choices still differ in the floor-kind tests. An actor-only landing can leave the floor model unset. | [func_0011D9E0.c](near_misses/func_0011D9E0.c) [notes](near_misses/func_0011D9E0.md) |

## 0x11E488-0x122FD8: Actor collision movers, actor and player hit tests, floor queries over the stage hit meshes

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x11E488 | `func_0011E488` | 5,008 | `collision/movement.c` | exact, blocked by rule | All 1,252 words agree. The combined prop test sets the landing byte without writing the floor kind. The switch can read it after a prop-only landing. Reachability remains unresolved. | [func_0011E488.c](near_misses/func_0011E488.c) [notes](near_misses/func_0011E488.md) |

## 0x13A490-0x142A68: Flying enemies and bosses

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x13D088 | `func_0013D088` | 752 | `enemy/patrol_boss.c` | near 151 of 188 (1 short, 3 aligned) | The only direct caller ignores the result. With the void signature the compiler loads four in the zero-band branch delay slot and loses one instruction. | [func_0013D088.c](near_misses/func_0013D088.c) [notes](near_misses/func_0013D088.md) |

## 0x168CD8-0x175D38: Menu screens: ui/status_panel.c (one retail file, 0x168CD8-0x1748E0) and ui/load_save_shop.c

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x171D38 | `func_00171D38` | 1,624 | `ui/status_panel.c` | exact, blocked by rule | The selection test now reproduces every instruction. Two equip paths can read an uninitialised list index and access storage outside equipped_rings. | [func_00171D38.c](near_misses/func_00171D38.c) [notes](near_misses/func_00171D38.md) |

## 0x181EF8-0x1B9C28: Spell kinds 0xA and up (0x1A8F58-0x1B9C28 is one retail file)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x19B6D0 | `func_0019B6D0` | 308 | `ring/aura_spell.c` | near 14 of 77 | The two saved registers for the player work address and its high half are exchanged. The six glow calls and the final timer check use the typed player record. | [func_0019B6D0.c](near_misses/func_0019B6D0.c) [notes](near_misses/func_0019B6D0.md) |
| 0x19DD48 | `func_0019DD48` | 752 | `ring/spell_bank.c` | near 5 of 188 | Ordering the top byte read and particle lifetime leaves five positions different. | [func_0019DD48.c](near_misses/func_0019DD48.c) [notes](near_misses/func_0019DD48.md) |

## 0x1B9C28-0x1BCD68: Player and actor state, stats, damage, ring forging

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1BA038 | `func_001BA038` | 2,060 | `player/player_frame.c` | near 2 of 515 | The rumble timer store and cap load are exchanged. The second drop can read an unset height even for actor slot zero. | [func_001BA038.c](near_misses/func_001BA038.c) [notes](near_misses/func_001BA038.md) |
