# Unmatched game functions

One row for every game function that is not matched yet: each one is still an `INCLUDE_ASM`
line in the tree (or part of a stretch that no unit covers). The list comes from the build's
objdiff report (`build/report.json` after `make progress`) at the date in
[PLAN.md](PLAN.md); everything else in a row comes from the attempts made on it so far. Rows
are grouped by address range, with one line on what that stretch of code is
([PLAN.md](PLAN.md) has the full map).

Where a function has an attempt, its best C is kept in [`near_misses/`](near_misses/):
`<name>.c`, sometimes with `<name>.md` (what was tried, what was ruled out, the leading
hypothesis) and `<name>.headers.diff` (header changes the draft needs that are not in the
tree). These files are not built, formatted or linted. Non-matching C never goes under `src/`
(AGENTS.md, rule 22); this directory is the one place for it.

## Reading the table

- **address**, **size** (bytes) and **name** as in `config/symbol_addrs.txt`. A draft may still
  use an older name of the same function; the address is what counts.
- **unit**: the `src/game/` file that holds the function's `INCLUDE_ASM` line, or "not in a
  unit yet" when the function lies in a stretch that no C file covers (the splitter makes it
  a gap unit, `text_<address>`).
- **state**:
  - `near N` or `near N of M`: N instructions differ from retail, out of M when known
    (measured by `tools/match.py diff` or an opcode-aligned comparison when the attempt was
    made). Small N is not always close: one register swap early on can shift everything
    after it, and a large N can be one structural difference (the text says which).
  - `exact, blocked by rule`: a draft builds byte-identical, but it is not committed because
    it breaks a rule in [AGENTS.md](../AGENTS.md) (the text names it). These wait for a
    decision ([PLAN.md](PLAN.md), open decisions).
  - `blocked by <function>`: the function cannot become C until the named function, still
    asm, is matched: the named one owns a string, literal or local initialiser that both use,
    and ee-gcc emits such data once per file with its first user. C for the later function
    would emit a second copy.
  - `needs records`: the attempt stopped because shared records (structs, a global's type, a
    prototype) must be fixed in `include/` first; the text says which.
  - `analysed`: the function was read and described; no serious attempt yet.
  - `not attempted`: nothing has been tried; the text gives what is known.
- **what differs / what blocks it**: the difference to retail as it stood, the leading
  hypothesis and what was ruled out, when the notes give them.
- **attempt**: links to the draft, the notes and the header diff.

The instruction counts were measured when each attempt was made. The headers have moved since
(records were unified, prototypes added, functions renamed), so a draft may need small
updates to compile: a renamed callee, a member that now has a name, a declaration the draft
kept locally that is now in a header.

## Trying a draft

[BUILD.md](BUILD.md) explains the build and the unit tools; [MATCHING.md](MATCHING.md) lists
the code-generation facts found so far, each with an example (read it before starting: many
rows below were closed or moved by one of those facts). In short:

1. Find the function's unit (the table, or `tools/unit.py funcs <start> <end>`). If it is not
   in a unit yet, make one over the gap with `tools/unit.py new` (see the warning in
   [PLAN.md](PLAN.md), "Picking something up").
2. Replace the `INCLUDE_ASM(<name>);` line with the draft's function, apply the header diff if
   there is one, and fix what the tree has renamed since.
3. `make` (or `./build.sh`), then `tools/match.py diff <unit>` for a side-by-side of the
   function against retail.
4. Only the build's SHA-1 check decides: `build/er.rom: OK (matches retail)`. `tools/match.py
   diff` masks `$gp` offsets and prints OK for functions that are still `INCLUDE_ASM`.
5. A match lands under the rules in [AGENTS.md](../AGENTS.md) (names, one declaration each, no
   casts, zero lint findings in a new file); then delete the draft and its row here.

Numbers per state are in [PLAN.md](PLAN.md), "What is left".

## 0x1000C0-0x104D48: Boot, main loop, title sequence, memory arenas, model file loaders

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1000C0 | `main` | 2,928 | not in a unit yet | not attempted | 2.9 KB. Owns its own copies of the memory card strings, so it is a retail file of its own (not shared with the title sequence). | - |
| 0x100F70 | `func_00100F70` | 492 | not in a unit yet | analysed | Display init. Needs names for the data it touches (D_001FF100/140/180/1C0, D_0035B898); a new file may not add `D_` references beyond the floor and `tools/rename.py` cannot rename data yet. | - |
| 0x101270 | `Memory_ResetArenas` | 88 | `core/memory.c` | near 5 | Store order of the 4/C arena stores. A diagnostic store through `u32` gives retail's order: `MemoryArena.primary_base` may be `u32` in retail (func_00125A38 matches either way). | [Memory_ResetArenas.c](near_misses/Memory_ResetArenas.c) |
| 0x1012C8 | `Memory_ConfigureArenas` | 168 | `core/memory.c` | needs records | Exact in the draft, with the last `Memory_ZeroWords` call through `CALL_UNPROTOTYPED`; what it waits for is a unit split and three data names, not a rule decision. It ends in `jal` + epilogue where `Memory_InitArenas` (same file today) ends in `j`, so it saw `Memory_ZeroWords` unprototyped and is likely a separate retail file (rule 9: needs its own unit), and it needs three data names (`d_refs`). | [Memory_ConfigureArenas.c](near_misses/Memory_ConfigureArenas.c) |
| 0x101F20 | `func_00101F20` | 4,668 | `core/title_sequence.c` | not attempted | Title sequence, 4.7 KB. Separate retail file from `main` (own copies of the memory card strings). | - |
| 0x103160 | `func_00103160` | 376 | `core/title_sequence.c` | near 2 | CD read wait loop: retail passes `GsState_SetFogColor(0, 0, 0)` as `$4 = 0; daddu $5, $4` (copies of the first zero). | [func_00103160.c](near_misses/func_00103160.c) |
| 0x103598 | `func_00103598` | 312 | not in a unit yet | not attempted | Model file reader (OMD/OP2 family); only machine-decompiled so far. | - |
| 0x1036D0 | `func_001036D0` | 296 | not in a unit yet | not attempted | Model file reader; only machine-decompiled so far. | - |
| 0x1038F8 | `func_001038F8` | 300 | not in a unit yet | near 68 of 70 | OMD parser. Retail keeps data, cursor and header as three copies (`$20`, `$17`, `$21`); the draft merges them. Part of the model loader file (0x103518 to past 0x103EC8). | [func_001038F8.c](near_misses/func_001038F8.c) [headers](near_misses/func_001038F8.headers.diff) |
| 0x103A28 | `func_00103A28` | 292 | not in a unit yet | not attempted | Model loader; only machine-decompiled so far. | - |
| 0x103CD8 | `func_00103CD8` | 220 | not in a unit yet | near 48 of 49 | OP2 parser: retail reads `part_defs[i]` twice (two `mult`s) and `data + 8` as a pointer. | [func_00103CD8.c](near_misses/func_00103CD8.c) [headers](near_misses/func_00103CD8.headers.diff) |
| 0x103EC8 | `func_00103EC8` | 160 | not in a unit yet | near 32 of 35 | HMD relocation: retail keeps three pointers (end, group, entry walker) and an aligned outer loop head; the draft merges group and walker and rotates the outer loop. | [func_00103EC8.c](near_misses/func_00103EC8.c) [notes](near_misses/func_00103EC8.md) [headers](near_misses/func_00103EC8.headers.diff) |
| 0x103F68 | `func_00103F68` | 348 | not in a unit yet | near 56 | Model TEX0 bank shift. Retail stores to 0x700000D4 with an unhoisted `lui` inside the outer loop; every register is one higher in retail (one extra early pseudo); part index copied before the shared `mult`; 0x20 frame with no saved registers. | [func_00103F68.c](near_misses/func_00103F68.c) [notes](near_misses/func_00103F68.md) [headers](near_misses/func_00103F68.headers.diff) |
| 0x1040C8 | `func_001040C8` | 568 | not in a unit yet | analysed | Debug texture-base tool: a 0x10110 frame (a 64 KB unused stack buffer); owns its format string. | - |
| 0x1045E8 | `func_001045E8` | 1,884 | not in a unit yet | not attempted | 1.9 KB. | - |

## 0x104D48-0x109FD8: Graphics: VU0 model draws that build GIF packets, VIF1 model packet senders, immediate-mode GIF primitives, per-bone textured strip draws

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x104D48 | `func_00104D48` | 5,348 | `gfx/model_gif_draw.c` | analysed | VU0 model draw that builds GIF packets (two lit passes, fog, projection, eight `pref`), 5.2 KB. Shares the two read-only colour templates (128.0 floats, 0x80 ints) of its local initialisers with func_00106230 and func_00106A38, and is their first user, so it must become C first (see [notes](near_misses/func_00106230.md)). Not drafted. | - |
| 0x106230 | `func_00106230` | 2,052 | `gfx/model_gif_draw.c` | near 45 of 513 (aligned) | Fogged unlit model draw (projection unrolled by three with `EE_PREFETCH`, OP2 linked blocks, strips packed while they fit in 0xFB0 bytes). Instruction count and frame right; left: registers and store order in the strip header (TEX pair constants, the two tag copies) and one track-lookup register. Can only land after func_00104D48 (shared rodata templates). Needs the headers diff. | [func_00106230.c](near_misses/func_00106230.c) [notes](near_misses/func_00106230.md) [headers](near_misses/func_00106230.headers.diff) |
| 0x106A38 | `func_00106A38` | 4,136 | `gfx/model_gif_draw.c` | analysed | VU0 model draw that builds GIF packets (lights through `LightMatrix_Build`/`Vu0_LightColor`, fog, five `pref`), 4 KB. Same strip packet code as func_00106230; shares its colour templates, so it lands after func_00104D48. Not drafted. | - |
| 0x108518 | `func_00108518` | 640 | `gfx/gif_prim.c` | near 45 of 160 | Immediate-mode GIF primitive through the scratchpad draw area (`SprGifArea`) into the GIF packet double buffer. The scratchpad base and the `gif_packet_bufs` address swap `$3`/`$9`: global allocation rates the base higher (18 refs over 126 insns against 3 over 12); one more use of the buffer address would flip it (inferred). The pair store order and a 4-instruction swap in the loop follow. Tried: the cursor initialisation at each of the ten positions in the first block (all 45), a cursor variable for the buffer store (150), the buffer pointer local first and the buffer store first (45). Hypothesis: one fix here closes func_00108798, func_00109398, func_00108B40 and func_00108E00 too. | [func_00108518.c](near_misses/func_00108518.c) [notes](near_misses/func_00108518.md) |
| 0x108798 | `func_00108798` | 640 | `gfx/gif_prim.c` | near 45 | Same code as func_00108518 with the context-2 GS registers (0x15/0x09/0x07/0x17); the func_00108518 draft adapted gives the same 45. Not drafted separately. | - |
| 0x108A18 | `func_00108A18` | 296 | `gfx/gif_prim.c` | near 6 of 74 | Two-vertex GIF primitive. The RTL before the second scheduling pass is in retail's order; that pass then starts the loop with the vertex word load instead of the cursor load (a tie between two ready loads). Tried: `do`/`while`, pointer increments, a reversed `for`, a comma expression, the vertex word in a local, a walking vertex pointer (all 6), the cursor through `SPR_GIF_AREA` (13, 18), the cursor store first (24). | [func_00108A18.c](near_misses/func_00108A18.c) [notes](near_misses/func_00108A18.md) |
| 0x108B40 | `func_00108B40` | 700 | `gfx/gif_prim.c` | not attempted | Same family as func_00108518 (four vertices, per-vertex colours, the uv rectangle picked by `i & 1` / `i < 2`). Not drafted; try it after func_00108518. | - |
| 0x108E00 | `func_00108E00` | 656 | `gfx/gif_prim.c` | not attempted | Same family as func_00108518 (tag order 0x8002/0x8004/0x8003, TEX1 0x60). Not drafted; try it after func_00108518. | - |
| 0x109090 | `func_00109090` | 296 | `gfx/gif_prim.c` | near 6 | Body identical to func_00108A18 and no callers; the func_00108A18 draft applies as is. | - |
| 0x109398 | `func_00109398` | 628 | `gfx/gif_prim.c` | near 83 of 157 (aligned) | Same family as func_00108518 (TEX1 data 0); the func_00108518 draft adapted gives 83, with the same register swap and one saved register fewer than retail. Not kept separately. | - |
| 0x109738 | `func_00109738` | 1,104 | not in a unit yet | near 48 of 276 (aligned) | Per-bone textured strip draw. Instruction count within three. The texture tag is now written through an `SprGifArea` local (retail's `$30` base); that local loses global allocation to the hoisted 0x700000D4 part-word address and is put back as constants, and the packet buffer and D_002CEAC0 addresses are hoisted further than in retail. Header return type is `s32` with no value (check `void`). Needs the headers diff and one declaration of D_002CEAC0. | [func_00109738.c](near_misses/func_00109738.c) [notes](near_misses/func_00109738.md) [headers](near_misses/func_00109738.headers.diff) |
| 0x109B88 | `func_00109B88` | 1,104 | not in a unit yet | near 48 (aligned) | Same code as func_00109738 with the PRIM mask 0xFFCFFFFF (clears FGE and ABE); the func_00109738 draft applies with that constant and a `void` return. | - |

## 0x109FD8-0x110CB0: Graphics: fogged strip and sky draws, screen overlays, particle draw, VU0 projection, GS state setters

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x109FD8 | `func_00109FD8` | 1,368 | not in a unit yet | near 75 of 342 (aligned) | Fog-projected strip draw; would be `gfx/model_strip_draw.c` (0x109738-0x10C4C0). Structure right (projection unrolled by three, clip/near/far counts, TEX pair per texture change, `EE_PREFETCH` in the vertex copy); retail keeps the model in a saved register, has two copies of the packet base, and stores the TEX pair in another order. Needs the headers diff. | [func_00109FD8.c](near_misses/func_00109FD8.c) [notes](near_misses/func_00109FD8.md) [headers](near_misses/func_00109FD8.headers.diff) |
| 0x10A530 | `func_0010A530` | 1,392 | not in a unit yet | near 72 of 348 (aligned) | Same draw as func_00109FD8 with bit 21 of the prim word cleared; same remaining differences. | [func_0010A530.c](near_misses/func_0010A530.c) [notes](near_misses/func_00109FD8.md) [headers](near_misses/func_00109FD8.headers.diff) |
| 0x10AAA0 | `func_0010AAA0` | 1,764 | not in a unit yet | near 30 of 442 | Sky model draw (unlit fog-by-distance strips). One instruction short: retail keeps a strip-count copy and `&icol` in saved registers; the rest is register choice in the strip loop. Needs pointer views for strip TEX0/TEX1, a VU0 copy macro and 32 spare stack bytes. | [func_0010AAA0.c](near_misses/func_0010AAA0.c) [notes](near_misses/func_0010AAA0.md) |
| 0x10B188 | `func_0010B188` | 3,848 | not in a unit yet | analysed, no draft | 3.8 KB shadow strip draw (called per visible caster by func_001198E8): sceVu0CopyMatrix, Vector_Subtract, sceVu0RotMatrixY/TransMatrix, sceVu0InversMatrix, then two passes of inline VU0 projection with four `pref` sites (`EE_PREFETCH`) and separate paths for parts with 0x200 or more vertices. | - |
| 0x10C090 | `func_0010C090` | 1,072 | not in a unit yet | near 169 of 268 (aligned) | Flat-colour strip draw of every model part. Structure and size right; register allocation left (retail spills the matrix pointer, frame 0x120 against 0x100, and keeps 0x70000000 and the constant 1 in registers). Needs the headers diff. | [func_0010C090.c](near_misses/func_0010C090.c) [notes](near_misses/func_0010C090.md) [headers](near_misses/func_00109FD8.headers.diff) |
| 0x10E468 | `func_0010E468` | 232 | `gfx/screen_overlay.c` | near 48 of 58 | Afterimage sprite: retail branches for the `u64` TEX0 choice where the draft uses `movz`. | [func_0010E468.c](near_misses/func_0010E468.c) |
| 0x10FB18 | `func_0010FB18` | 776 | not in a unit yet | near 153 of 194 | VMD point cull (no reference to it on the disc: dead code). Loop 1 hoists every scratchpad address; retail keeps a `lui` per access. `goto` loops, `volatile` and `count +=` forms tried. Needs a VU0 batch projection macro without a memory clobber. | [func_0010FB18.c](near_misses/func_0010FB18.c) [headers](near_misses/func_0010FB18.headers.diff) |
| 0x110588 | `func_00110588` | 236 | `gfx/gs_state.c` | near 49 of 61 | GS state setter: store scheduling. The draft holds it together with func_00110678. | [func_00110588.c](near_misses/func_00110588.c) |
| 0x110678 | `func_00110678` | 204 | `gfx/gs_state.c` | near 39 of 51 | GS state setter: store scheduling; 24 block orders change nothing. | [func_00110678.c](near_misses/func_00110678.c) |
| 0x110C00 | `func_00110C00` | 176 | `core/time_of_day_light.c` | near 9 of 44 | `mult` order and the target/now registers. | [func_00110C00.c](near_misses/func_00110C00.c) |

## 0x110CB0-0x115CE8: Time-of-day light, texture loading, animation binding, model animation, model shadow pass, model packet edits

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x111780 | `Texture_LoadTm2` | 568 | not in a unit yet | near 4 of 142 | The first `sceGsSetDefLoadImage` call computes `tbw` before `psm` (retail `psm` first); the first `sceGsExecLoadImage` loads `$5` before `$4`. A psm `if`/`else if` instead of a `switch` closed 76; psm/tbw locals, `(s16)` casts, header pointer spellings do not help. | [Texture_LoadTm2.c](near_misses/Texture_LoadTm2.c) |
| 0x112E18 | `func_00112E18` | 756 | `gfx/anim_pack_bind.c` | near 135 of 187 | Static-bank twin of `ModelAnim_BindClip`. One structural difference shifts every register: retail recomputes `bank->tracks` (`addiu $7, $8, 0x80`) at the join after the keyframe `if`; the draft hoists one tracks base. | [func_00112E18.c](near_misses/func_00112E18.c) [notes](near_misses/func_00112E18.md) |
| 0x113460 | `func_00113460` | 548 | `gfx/model_anim.c` | near 18 of 136 | Retail reloads `model->part_count` after the loop: some store in the loop aliases everything. One store through a union member gives 9 (the same as `-fno-strict-aliasing`); the lint-clean spelling of that store is not found. The other 9 are an n/settled register swap. | [func_00113460.c](near_misses/func_00113460.c) |
| 0x113688 | `func_00113688` | 664 | `gfx/model_anim.c` | near 21 of 167 | Same aliasing cause as func_00113460 (21 needs a union-cast store; 53 lint-clean). Retail also keeps `addiu 0xA0` + `mult` per iteration where gcc strength-reduces `i * 0xA0`. | [func_00113688.c](near_misses/func_00113688.c) |
| 0x1139C8 | `func_001139C8` | 252 | `gfx/model_anim.c` | near 2 of 63 | The `start` copy (`daddu $12, $16`) and `i = 0` swap around a `beqz` delay slot. Copy orders, `while` loop, reversed loop test tried. | [func_001139C8.c](near_misses/func_001139C8.c) |
| 0x113C30 | `func_00113C30` | 676 | `gfx/model_anim.c` | near 22 of 169 | Part marker position (candidate name `Model_GetPartMarkerPos`). Register choice only: retail keeps `part` in `$5`, the draft `$4`; strip loop registers differ. All 120 declaration orders tried. Needs `ModelStripVertex`/`ModelStripCursor` in game/gfx.h. | [func_00113C30.c](near_misses/func_00113C30.c) [notes](near_misses/func_00113C30.md) [headers](near_misses/func_00113C30.headers.diff) |
| 0x113ED8 | `func_00113ED8` | 760 | `gfx/model_anim.c` | near 30 of 190 | Same body as func_00113C30 with a skip count (returns the (skip+1)-th marker). Exactly func_00113C30's register problem. Needs that function's header diff and a typed prototype. | [func_00113ED8.c](near_misses/func_00113ED8.c) [headers](near_misses/func_00113ED8.headers.diff) |
| 0x1141D0 | `func_001141D0` | 640 | `gfx/model_anim.c` | near 9 of 160 | Counts red-marked strips of a part. Retail returns with no value when the part index is 0xFFFF (`$2` garbage), so even when closed it is blocked by the same rule as func_00114450. Left: strip loop registers (head/vert/n). | [func_001141D0.c](near_misses/func_001141D0.c) [headers](near_misses/func_001141D0.headers.diff) |
| 0x114450 | `func_00114450` | 100 | `gfx/model_anim.c` | exact, blocked by rule | Matches only as a value-returning function that falls off the end on one path (clang `-Wreturn-type`, rule 28). See PLAN.md, open decisions. | [func_00114450.c](near_misses/func_00114450.c) |
| 0x1145F8 | `func_001145F8` | 1,684 | not in a unit yet | near 183 of 414 | Model shadow pass, 1.7 KB. Projection and outer loop match with a struct-through-constant-pointer scratchpad form; retail does not treat the strip loop as a loop (recomputes every scratchpad address); the draft hoists. Needs two VU0 header macros and records. | [func_001145F8.c](near_misses/func_001145F8.c) [notes](near_misses/func_001145F8.md) [headers](near_misses/func_001145F8.headers.diff) |
| 0x1150C8 | `func_001150C8` | 524 | `gfx/model_packet_effects.c` | near 2 of 131 | Point light over a model packet. In the else arm retail loads `$6` before `jal Vector_Add` and fills the delay slot with the base-vertex increment; the draft does the reverse. Inverted condition, increments in the arms, address-of arguments, a local base-vertex cursor, the strip count decremented last, the scaled vector as `f32[4]` or Vec4 tried (three passes). | [func_001150C8.c](near_misses/func_001150C8.c) |
| 0x115408 | `func_00115408` | 448 | `gfx/model_packet_effects.c` | near 2 of 112 | Wave effect like the matched func_001152D8; retail moves the float-to-int index into `$4` before adding it, the draft into `$2`. Index local, `f32` temporary, operand orders tried. | [func_00115408.c](near_misses/func_00115408.c) [notes](near_misses/func_00115408.md) |

## 0x115CE8-0x119FE0: GS VRAM copies, stage load, stage scene and model setup, shadow receivers

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x115CE8 | `GsVram_CopyRectReverse` | 348 | not in a unit yet | near 76 of 86 | GS VRAM rectangle copy (TRXPOS direction 3). Register allocation. A plain-pointer shape has retail's instruction count and addressing but needs casts; a union cursor stepped per pair is 68-70 off. The draft includes a `gs_regs.h` that never landed: `GsAdPair` and `GsAdCursor` are now in include/gs_reg.h and were not available for these attempts. | [GsVram_CopyRectReverse.c](near_misses/GsVram_CopyRectReverse.c) |
| 0x116140 | `GsVram_CopyRect` | 340 | `gfx/vram_copy.c` | near 77 of 82 | Twin of `GsVram_CopyRectReverse` (direction 0); same register allocation problem; same note on `GsAdCursor`. | [GsVram_CopyRect.c](near_misses/GsVram_CopyRect.c) |
| 0x116450 | `func_00116450` | 4,040 | `core/stage_main.c` | analysed | Stage load, 4 KB. Calls func_00119318, func_00119670 x4, `ModelAnim_BindPack`, the texture upload table x2, the packet prim setter x12 and the model file readers. Plan: split the work by phase (file reads, arena carve, per-kind slot init, textures). | - |
| 0x117630 | `func_00117630` | 2,392 | `core/stage_main.c` | analysed | Stage model setup after `Stage_BeginPlay`, 2.4 KB: builds the shadow caster list (D_00202F60) and receiver list (D_00203F60) that func_001198E8 reads. Name those lists and the receiver record first. | - |
| 0x117FC0 | `func_00117FC0` | 4,148 | `core/stage_scene.c` | analysed | Frame draw with fades, 4.1 KB: GS state setters (x27), `sceGsSyncPath` x12, full-screen quads x5, overlay queue x3. | - |
| 0x119318 | `func_00119318` | 316 | `core/stage_scene.c` | near 7 of 79 | Model slot arrays. Register allocation only: retail reloads `memory_arena` into `$5` and the count into `$2`; the draft `$3`/`$5`. u16 count do-while, 24 count-type/order variants tried. | [func_00119318.c](near_misses/func_00119318.c) [headers](near_misses/func_00119318.headers.diff) |
| 0x119670 | `func_00119670` | 328 | `core/stage_models.c` | near 14 | Stage model init from its spawn record. Body exact (`ModelXform_BuildWorldMatrixScaled` through `CALL_UNPROTOTYPED`); only the prologue interleave differs (retail interleaves three saves with address setups). Flags ruled out; same class as func_00166410. | [func_00119670.c](near_misses/func_00119670.c) |
| 0x1198E8 | `func_001198E8` | 792 | not in a unit yet | near 141 of 194 | Shadow receiver pass. Instruction count 194 vs 190; needs records for the receiver list entries, the per-stage range table D_001F5910 and two members. Two calls were unprototyped in retail. | [func_001198E8.c](near_misses/func_001198E8.c) [notes](near_misses/func_001198E8.md) |

## 0x119FE0-0x11E488: The player's first-person controller (per-frame update, turning, weapon model, death camera) and the two per-stage player collision movers

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x119FE0 | `func_00119FE0` | 6,636 | `player/player_control.c` | analysed | The player's per-frame update, called once per frame from `main`: pad input, turning, walking, the collision mover, ring select bar, spell casting, weapon slot load, view matrices. Its matrix tail is the one of `Player_StepDeathCamera` (matched; the camera matrices and the `StageParams` record are declared). Plan: name the movement input bits, then attempt it phase by phase. | [notes](near_misses/func_00119FE0.md) |
| 0x11BB90 | `func_0011BB90` | 2,068 | `player/player_control.c` | analysed | Free-fly camera driven only by the held pad buttons; nothing calls it and no pointer to it exists on the disc (dead code). Uses `cam_vec_c`/`cam_vec_d` as `s32` velocity counters (needs an `s32` view or a retype of those `PlayerRenderWork` members; `core_w43_i.c` copies them as quadwords), velocities at +0x60/+0x68, the turn speed in `fog_scroll_delta[0..1]` (the camera turn velocity, misnamed), the camera path walk and the same matrix tail as `Player_StepDeathCamera`. Needs that retype first. | - |
| 0x11C858 | `func_0011C858` | 768 | `player/player_motion.c` | near 72 | First-person weapon model step (animate, bones, light, blade trail points, swing hits). The draft uses the tree's callees; it still needs the two `PlayerRenderWork` members in its headers diff, a type for D_0035B8CC, a model data header record and a func_00120EF0 prototype. Left: two stack slots swapped, `&effect_particle_extra` set up later in the prologue, the hit-bit clear loop (retail recomputes `&player_render_work` there; every spelling tried reuses the hoisted address, which gcse already shares) and the loop tail. | [func_0011C858.c](near_misses/func_0011C858.c) [notes](near_misses/func_0011C858.md) [headers](near_misses/func_0011C858.headers.diff) |
| 0x11CF80 | `func_0011CF80` | 2,652 | not in a unit yet | near 600 of 663 | Player collision mover, picked per stage by func_00119FE0 (`D_001F5910[stage].unk_00`): actor cylinders, then the stage and prop hit meshes (walls push out, floors give the height and kind), then fall/climb, platform and area. Not in a unit: the gap runs on to 0x120C78. The draft has retail's flow, length (660) and float registers; about 150 differ after aligning, all register choice: retail spills the next model pointer, floor model, kind, counts and landed flag and keeps the scratchpad base unhoisted, as in func_00121438. Needs the headers diff and a func_00122FD8 prototype. | [func_0011CF80.c](near_misses/func_0011CF80.c) [notes](near_misses/func_0011CF80.md) [headers](near_misses/func_0011CF80.headers.diff) |
| 0x11D9E0 | `func_0011D9E0` | 2,728 | not in a unit yet | not attempted | The other player collision mover: the same walks and calls as func_0011CF80 (`pref` included) with small differences in the start and the landing block. Not tried separately; it should follow func_0011CF80. | - |

## 0x11E488-0x122FD8: Actor collision movers, actor and player hit tests, floor queries over the stage hit meshes

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x11E488 | `func_0011E488` | 5,008 | `collision/actor_collision.c` | analysed | Per-frame actor collision mover, called from `main` (twin of func_0011F818). Clears the floor-step counters (`Actor_FallToFloor`/`Actor_ClimbToFloor`), pushes actors apart and off the player (`core_w45_d_cylinder_cylinder`, 0.8 of the height), then for each stage model whose hit mesh is in range moves the mesh into the scratchpad with VU0 (`pref`, the loop of func_00121438) and runs the wall test func_00122FD8 and the floor drops. Plan: land func_00121438 first (same mesh walk and records), then this one phase by phase. | - |
| 0x11F818 | `func_0011F818` | 4,884 | `collision/actor_collision.c` | analysed | Twin of func_0011E488 (same calls, same literal values; what tells the two apart is not read yet). Whatever lands one should carry over. | - |
| 0x120EF0 | `func_00120EF0` | 1,348 | `collision/collision_queries.c` | analysed | The player's weapon swing against the actors, called from the weapon model step func_0011C858: the blade segment from the weapon point table D_0035B8CC, `Collision_TestSegmentCylinder` per live actor, a once-per-swing hit bit per actor in `player_render_work` +0x140, the actor's `on_check_guard` callback, damage through func_001BB2C8 (`spell_damage_attacker_buf`/`_target_buf`) and a hit spark. Needs the `PlayerRenderWork` hit bits, the `ActorCtrl` callback types (see func_0017C738) and the inline `sqrtf`. | - |
| 0x121438 | `func_00121438` | 744 | `collision/collision_queries.c` | near 90 of 184 | Floor height under a point over the stage hit meshes (`pref`). Right length and frame; register allocation: retail spills three locals that the draft keeps in registers (or, with one counter, puts the transform counter in a saved register). Needs the hit mesh records and two VU0 macros (headers diff). | [func_00121438.c](near_misses/func_00121438.c) [notes](near_misses/func_00121438.md) [headers](near_misses/func_00121438.headers.diff) |
| 0x121720 | `func_00121720` | 2,428 | `collision/collision_queries.c` | not attempted | A player collision pass over the stage hit meshes (`pref`; `Stage_CullModelsByArea`, `Player_FallToFloor`, `Player_ClimbToFloor`, the wall test func_00122FD8), called from `core_w32_d_reset_stage_and_spells` and a script op. Same mesh walk as func_00121438. | - |
| 0x1220A0 | `func_001220A0` | 1,248 | `collision/collision_queries.c` | not attempted | Drops the stage actors onto the stage hit meshes (`pref`, `active_actor_slots`), called from `core_w32_d_reset_stage_and_spells`. Same mesh walk as func_00121438. | - |
| 0x122580 | `func_00122580` | 1,028 | `collision/collision_queries.c` | not attempted | Drops the stage props onto the stage hit meshes (`pref`, `stage_prop_model_slots`, `Matrix_Multiply` with D_001F5800). No caller in code or data. | - |

## 0x122FD8-0x128A18: Collision geometry tests (0x122FD8-0x12532C), per-stage init and update hooks (0x125330-0x128A04)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x122FD8 | `func_00122FD8` | 1,840 | `collision/triangle_tests.c` | near 176 of 460 | Upright cylinder against a triangle (walls): plane test, horizontal casts with `Collision_TestRayTriangle`, then the three edges against the axis. Retail flow and length; left is float register allocation before the early return and one reloaded direction component in the edge loop (48 differ aligned). Permuter candidate. | [func_00122FD8.c](near_misses/func_00122FD8.c) [notes](near_misses/func_00122FD8.md) |
| 0x1245A8 | `func_001245A8` | 1,596 | `player/item_pickup.c` | near 121 of 399 | Look-at target picker called from `main`: the camera ray against actor cylinders and prop hit meshes, then the nearest item and drop in front of the camera. Retail length and flow; left is register allocation (loop counters, one hoisted base in the item loop). Permuter candidate. | [func_001245A8.c](near_misses/func_001245A8.c) [notes](near_misses/func_001245A8.md) |
| 0x126250 | `func_00126250` | 232 | `map/stage_update.c` | near 22 of 58 | Register allocation and store order of the flag block after the loop. Setting bit 1 of slot 9 in a statement of its own after the others (combine folds it into one `ori`) brings the loads in line and the stores into source order; retail stores slot 14 first. Tried without gain: 300 random orders of the fourteen statements, the extra statement at every position (and other bit splits), `(u16)` casts, a slots pointer local. Permuter candidate. | [func_00126250.c](near_misses/func_00126250.c) |
| 0x127868 | `func_00127868` | 1,468 | not in a unit yet | near 299 of 367 | Owns `.rodata` 0x3543F0-0x354470 and a string, so it cannot sit in a new unit as INCLUDE_ASM; the draft reads the rodata through externs. Register allocation left. | [func_00127868.c](near_misses/func_00127868.c) [notes](near_misses/func_00127868.md) |

## 0x128A18-0x12FA18: Per-stage draw hooks, item drops, actor animation, attacks, bone aim

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x128A18 | `func_00128A18` | 1,172 | `map/stage_draw_hooks.c` | near 191 of 291 | Per-stage draw hook. This build turns the TEX0 tag choice into `movn` where retail branches: jump optimisation converts any arm that is one register set (modified constant, copy through a second local, inline helper, `switch` all tried in the second pass); the notes list what is left. | [func_00128A18.c](near_misses/func_00128A18.c) [notes](near_misses/func_00128A18.md) |
| 0x12A320 | `func_0012A320` | 304 | `item/item_drop.c` | near 21 of 76 | Item stage reset. Register choice only. A duplicated bit test in case 2 gives retail's registers but cross-jumping keeps the wrong copy; try case 2 before case 1 in the source, or the test as a macro used in both cases. | [func_0012A320.c](near_misses/func_0012A320.c) |
| 0x12C208 | `func_0012C208` | 220 | not in a unit yet | near 5 of 55 | Actor attack hits the player (`Actor_AttackPlayer`). The order of five independent stores into the two `DamageTarget` buffers. Store-order climbs, an inlined target init with all 24 orders, `DamageTarget *` locals: 5 at best. | [func_0012C208.c](near_misses/func_0012C208.c) |
| 0x12C360 | `func_0012C360` | 132 | not in a unit yet | near 28 of 32 | Spawn spell from actor. All register allocation: retail copies `ctrl` to `$3` because the bit index load takes `$4`. Computing the attack pointer first fixed pos/rot. Try the flags union written through a pointer. | [func_0012C360.c](near_misses/func_0012C360.c) [headers](near_misses/func_0012C360.headers.diff) |

## 0x12FA18-0x13A490: Actor control, debug modes, combat, ground enemies

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x131930 | `func_00131930` | 1,036 | `entity/actor_ctrl.c` | not attempted | Big actor init: struct copies via `ldl`/`ldr`. | - |
| 0x132A08 | `func_00132A08` | 660 | `entity/debug_mode.c` | near 8 of 165 | Debug animation viewer step. All in the `step_state == 0` init block: register for `step_state + 1`, and the `step_state` store scheduled before the anim bank reload. Needs an `ActorWorkDebugAnim` overlay. All 120 orders of the five middle init stores tried; next: a static inline for the three identical camera-save blocks. | [func_00132A08.c](near_misses/func_00132A08.c) |
| 0x133A60 | `func_00133A60` | 1,220 | not in a unit yet | not attempted | 1.2 KB; `entity_alloc_voice`'s 5-parameter prototype is in place. | - |
| 0x137CE0 | `func_00137CE0` | 1,264 | not in a unit yet | not attempted | Six-state jump table. | - |

## 0x13A490-0x142A68: Flying enemies and bosses

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x13D088 | `func_0013D088` | 752 | not in a unit yet | exact, blocked by rule | Patrol boss turn and charge (`PatrolBoss_TurnAndCharge`, would be collision/patrol_boss_turn.c 0x13D088-0x13D378). Matches only declared `s32` with no `return` (as `void` the compiler clobbers `$v0` in a delay slot, one instruction short); rule 28 (clang `-Wreturn-type`). | [func_0013D088.c](near_misses/func_0013D088.c) |
| 0x13EBA8 | `func_0013EBA8` | 684 | `enemy/hover_flyer.c` | near (one constant) | 0.2f is loaded once into `$f21` and reused after the call; retail loads it twice and keeps only `$f20` saved. The frame needs an unused `f32[4]`. If/else, ternary, `/ 5.0f`, flags tried; next: the `.cse` dump. | [func_0013EBA8.c](near_misses/func_0013EBA8.c) |
| 0x1418B8 | `func_001418B8` | 1,380 | `enemy/orb_stalker.c` | near (25 short) | One draft; the draft is 25 instructions shorter and saves `$f21`, which retail does not. Retail shares one func_00142788 call between the three turn cases: restructure as one `turn` per case, then a single call and a single yaw wrap. | [func_001418B8.c](near_misses/func_001418B8.c) |
| 0x142788 | `func_00142788` | 104 | not in a unit yet | near 2 | Retail does `mov.s $f2, $f0` and stores `$f2` (the stored value is a copy of the clamp result). 50+ spellings tried (chains, store-then-reload, inline clamps, ternaries). Next: `.lreg`/`.greg` dumps. | [func_00142788.c](near_misses/func_00142788.c) |
| 0x1427F0 | `func_001427F0` | 108 | not in a unit yet | near ~17 | Retail keeps PI in `$f0` and loads `*speed` after it. | [func_001427F0.c](near_misses/func_001427F0.c) |

## 0x142A68-0x150350: Hovering and ground enemies

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x144520 | `func_00144520` | 500 | not in a unit yet | near 14 of 125 | Hover patrol step. Only a `$17`/`$18` swap: retail puts `actor` in `$18` and `&ctrl->anchor_pos` in `$17`. Anchor local, compare operand order, a copy of `actor` tried. Needs two `.sdata` externs and its prototype in game/enemy.h. | [func_00144520.c](near_misses/func_00144520.c) |
| 0x144718 | `func_00144718` | 532 | not in a unit yet | near 2 of 133 | Hover dive/strike step. In the take-off block retail stores `hit_flag` (`sb`) before `move_speed` and puts `sh step_timer` in the delay slot; the draft swaps the `sb` and the `sh`. All orders of the block, chains, `+= 1` tried. A scheduling tie. Needs five `.sdata` externs in game/enemy.h. | [func_00144718.c](near_misses/func_00144718.c) |

## 0x150350-0x1598A8: Enemies (sentinel, wyvern, enemy debug menu), particle spawn and motion

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x153798 | `func_00153798` | 376 | not in a unit yet | near 5 of 94 | Sentinel first step. The counter `(D_0035C06C + 1) & 3` is computed in `$2` (retail `$3`) and retail schedules `sd $31` between `addiu` and `andi`. Many spellings, a local, a static inline tried; may be a file-static or an inlined helper. | [func_00153798.c](near_misses/func_00153798.c) |
| 0x154800 | `func_00154800` | 60 | not in a unit yet | near 7 of 14 | Caster summon check (60 bytes). Retail keeps the result in `$2` from the start with the loads in `$3`; the draft gives the result `$3` and copies it. If-chains, nested ifs, `&&`, ternaries, block-local result tried. | [func_00154800.c](near_misses/func_00154800.c) |
| 0x155CA8 | `func_00155CA8` | 560 | `enemy/wyvern_init.c` | near 2 of 140 | Wyvern init step. Only the operand order of two `addu` in the neck loop (retail `addu $2, $17, $2`). Dozens of index spellings never flip it. | [func_00155CA8.c](near_misses/func_00155CA8.c) |
| 0x156890 | `func_00156890` | 380 | `enemy/wyvern_update.c` | near 16 of 95 | Wyvern per-frame update. One cause: retail keeps `%hi(D_01ADE510)` in a saved register across the target loop and rebuilds the address after it; the draft rematerialises it (one saved register fewer). Loop forms tried; next: the `.gcse` dump. | [func_00156890.c](near_misses/func_00156890.c) |
| 0x157E40 | `func_00157E40` | 248 | `enemy/debug_menu_body.c` | near 2 of 62 | Enemy debug menu body page. The delay slot of the `DebugTune_EditS16` call: retail fills it with the last edit store, the draft with `move $7, $0`. 576 read/store orders tried; a sched2 tie. | [func_00157E40.c](near_misses/func_00157E40.c) |
| 0x1589C0 | `func_001589C0` | 280 | `gfx/model_pack.c` | near 4 of 70 | Model pack loader. Retail CSEs the data-advance count load with the rotated loop's first `i < header->count` test; the draft loads twice. 20 loop/struct shapes tried. Needs a `volatile u8 reserved[0x80]` for the frame. | [func_001589C0.c](near_misses/func_001589C0.c) |
| 0x159070 | `Particle_UpdateMotion` | 280 | `effect/particle_burst.c` | near 6 of 70 | `Particle_UpdateMotion`: an `$f4`/`$f5` swap. Statement orders and inline helpers tried; hypothesis: the per-axis product's pseudo must be created before `step_z`. | [Particle_UpdateMotion.c](near_misses/Particle_UpdateMotion.c) |
| 0x159600 | `func_00159600` | 328 | `effect/particle_spray.c` | near 11 of 82 | Spray particle update: `horiz` gets `$f0`, retail `$f3`. Same timer-copy tail as `Particle_UpdateMotion`. | [func_00159600.c](near_misses/func_00159600.c) |

## 0x1598A8-0x161CB8: Particle kind callbacks (init/update tables indexed by particle kind)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x159F58 | `func_00159F58` | 416 | `effect/particle_fly_fade.c` | near 3 of 104 | One `addu` of the cos_yaw address is scheduled after the two `sll`s in the draft. All 120 orders of the table reads tried; next: the `.sched` dump. | [func_00159F58.c](near_misses/func_00159F58.c) |
| 0x15A6E0 | `func_0015A6E0` | 280 | `effect/particle_spin_grow.c` | not attempted | Inlines func_00162D80 (still asm) and `item_w44_c_find_active_part`: match func_00162D80 first and share it as a static inline. | - |
| 0x15AE00 | `func_0015AE00` | 624 | `effect/particle_fly_grow.c` | near 13 of 156 | Kinds 20/21 update. Movement head only: retail loads cos_yaw into `$f6` and `rot[2]` into `$f5`; the draft does the reverse. 400 trig-local variants tried. | [func_0015AE00.c](near_misses/func_0015AE00.c) |
| 0x15B180 | `func_0015B180` | 204 | not in a unit yet | near 2 of 51 | Kind 22 init (ring burst). `sw timer` and `sb sub_state` swapped. Needs a `ParticleWorkRingBurst` record (in the .md). 5040 store orders and many sub_state/timer spellings tried. | [func_0015B180.c](near_misses/func_0015B180.c) [notes](near_misses/func_0015B180.md) |
| 0x15B250 | `func_0015B250` | 1,000 | not in a unit yet | near 4 of 250 | Kind 22 update. The two spill slots of the `particle->rot` address (retail sp+0x44) and `&scale` (sp+0x40) are swapped. Needs the ring-burst record and `game_camera_rot` in a game/ header. | [func_0015B250.c](near_misses/func_0015B250.c) |
| 0x15C0E0 | `func_0015C0E0` | 1,072 | `effect/particle_drop.c` | not attempted | Double math and the spell spawner. | - |
| 0x15F408 | `func_0015F408` | 1,116 | not in a unit yet | not attempted | Expected to share func_001608F0's constant-placement problem. | - |
| 0x15F958 | `func_0015F958` | 976 | `effect/particle_orb_gather.c` | near 80 of 244 | Orb gather, state 0. The move section: retail recomputes `&D_00210BB0[id]` per statement into alternating registers; and the target store / `pos[1]` load order at the top (630 orders tried). Shares the move-section problem with func_0015FD28. | [func_0015F958.c](near_misses/func_0015F958.c) |
| 0x15FD28 | `func_0015FD28` | 1,400 | `effect/particle_orb_gather.c` | near 142 of 350 | Orb gather, state 1. Same instruction count as retail. Move section: retail keeps `&D[slot]` unfolded with 4/8 offsets; the draft folds `D+4`/`D+8` into the symbol. Find the spelling on func_0015F958 first and carry it over. | [func_0015FD28.c](near_misses/func_0015FD28.c) |
| 0x1608F0 | `func_001608F0` | 500 | `effect/particle_bolt.c` | near 16 of 125 | Bolt segment burst. The 1/65536 constant is set before the first palette call in the draft, after it in retail; the parameter stores schedule around it. Store orders, a rand-scale local, a static inline tried. | [func_001608F0.c](near_misses/func_001608F0.c) |

## 0x161CB8-0x165580: Particle helpers, effect aim, sound BGM and sound-effect layer

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1627A0 | `func_001627A0` | 416 | not in a unit yet | near 67 of 92 | Floating ember update. Retail keeps the `/ 60 * 128` per branch and shares only the three colour stores; the draft cross-jumps them. Needs a `ParticleWorkEmber` overlay. Last pass: the effect-work form (hold length as phase, sway from speed, rise from the second velocity), a split local, reordered arms and default-first all keep the cross-jump (67 of 92). | [func_001627A0.c](near_misses/func_001627A0.c) |
| 0x162D80 | `func_00162D80` | 168 | `effect/particle_scatter_end.c` | near 39 of 40 (aligned) | Counts the model's parts whose `hidden` byte is clear and, when two or more, renumbers the hidden ones. Control flow decoded; retail tests `i < count` a second time inside the loop, a redundant test gcc removes in every spelling tried (`for`, guarded `do`/`while`, `!(a && b)`, nested ifs). Last pass done. | [func_00162D80.c](near_misses/func_00162D80.c) |
| 0x163368 | `func_00163368` | 312 | `effect/particle_fly_drop_step.c` | near 16 of 78 | Particle spawn between two orb slots. Register choice of the 1/100 constant and the params/extra base registers plus three store slots. Hill-climbed 15 stores twice. Last pass: pointer locals plus 150 random store orders (39 at best), an early return (16), `>=` tests (18). Permuter candidate. | [func_00163368.c](near_misses/func_00163368.c) |
| 0x164198 | `func_00164198` | 136 | `sound/sound_bgm_volume.c` | near 5 of 34 | Night test: retail computes `andi 0xFF`, then `sltu`, then `sll 1`; every spelling tried drops the `andi` or if-converts. The same hour-bucket idiom is in Damage_CalcAgainstActor (matched: its six independent ifs give the movz chain once the element local is a plain register local). Last pass: unsigned types, a ternary, and a two-statement compare (gives `sltiu`/`xori`, still no `andi`) all stay at 5. Untried: a `u8` local copied from the hour and a range test on it, which keeps the `andi` in StatusPanel_DrawClock. | [func_00164198.c](near_misses/func_00164198.c) |
| 0x164CA0 | `func_00164CA0` | 884 | not in a unit yet | needs records | Sound-effect voice start; logic exact (111 of 221). Needs `StageControl.se_map` at 0x76280. Remaining: index/constant-1 register swap and per-case store tails. | [func_00164CA0.c](near_misses/func_00164CA0.c) |

## 0x165580-0x168CD8: Ring menu, item menu icons and cursor

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x166410 | `func_00166410` | 428 | `gfx/page_upload.c` | near 2 of 107 | Prologue only: `sd $21` / `lui $16` swapped. 28 flag sets and the older compiler ruled out; likely a sched2 priority tie. | [func_00166410.c](near_misses/func_00166410.c) |
| 0x166A60 | `func_00166A60` | 136 | `ui/menu_panel.c` | near 6 of 32 | The last range test is if-converted in the draft; retail has a dead 0x7F load. Case-range `switch` gives 22/24. | [func_00166A60.c](near_misses/func_00166A60.c) |
| 0x166BE8 | `func_00166BE8` | 228 | `item/item_menu_icons.c` | near 3 of 57 | Last compare: the draft's `movn`, retail `beql`. Plain, else-if, `!=`, result variable, `switch` and flag sets tried. | [func_00166BE8.c](near_misses/func_00166BE8.c) |
| 0x166CD0 | `func_00166CD0` | 1,232 | `item/item_menu_icons.c` | near 55 of 308 | Both loops exact; prologue save order and the argument-move order of the first four draws differ. Store orders, declaration orders, pointer locals and flags tried. | [func_00166CD0.c](near_misses/func_00166CD0.c) |
| 0x167410 | `func_00167410` | 684 | not in a unit yet | near 31 of 171 | Loop exact with an `s32 cell = 8` local; first draw block registers and prologue order remain. | [func_00167410.c](near_misses/func_00167410.c) |
| 0x167B20 | `func_00167B20` | 1,488 | `item/item_menu_cursor.c` | near 304 of 369 | Framed box drawer (corner sprites and edges). Argument registers and call order right with the corner coordinates written inline from the parameters; retail keeps four values in saved registers, stores seven precomputed values to the stack after the alpha setup and recomputes `pos_x + right` per corner. Locals for the corners (337 off) and a coordinate array (worse) ruled out. | [func_00167B20.c](near_misses/func_00167B20.c) |
| 0x1683B0 | `func_001683B0` | 760 | `item/item_menu_cursor.c` | near 53 of 190 | Three-piece bar: the image ternary comes out `movz`, not `movn`, whatever the spelling; retail computes the right end as `(x + 48) + (width + 0x6F0)`. Its twin `MenuBar_DrawStyled` (same file) matched with the GS waits written as bare `while` loops and, after the first wait, `x_end = width + GS_SCREEN_ORIGIN_X + 48; x_mid = pos_x + 48;` (the right end as `x_mid + x_end`): carry that over first (not retried here, pass limit). | [func_001683B0.c](near_misses/func_001683B0.c) |
| 0x1689C0 | `func_001689C0` | 788 | `item/item_menu_cursor.c` | near 6 of 197 | Menu-font text draw: only the saved registers of `pos_x + 0x6C0` and `pos_y + 0x790` are swapped. Needs `ui_text_colors[16]` and `ui_glyph_chars[64]` declared. Next: how the glyph search is written (`for` with `break` vs `while`). | [func_001689C0.c](near_misses/func_001689C0.c) |

## 0x168CD8-0x175D38: Menu screens: ui/status_panel.c (one retail file, 0x168CD8-0x1748E0) and ui/load_save_shop.c

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x168E28 | `func_00168E28` | 504 | `ui/status_panel.c` | near 10 of 126 | Store order fixed; retail adds 0x40 to `pos_x` then `x`, the draft folds 0x40 into `x`. | [func_00168E28.c](near_misses/func_00168E28.c) |
| 0x1694A0 | `func_001694A0` | 2,180 | `ui/status_panel.c` | near 502 of 535 | Same length; ~20 position values are kept in stack slots in retail and the constant 1 in a spill slot shared with the loop counter: the source probably held the colour in a variable and computed positions into locals up front. Owns the element-name initialiser that func_0016DFF8 copies. | [func_001694A0.c](near_misses/func_001694A0.c) |
| 0x16B6F0 | `func_0016B6F0` | 1,352 | `ui/status_panel.c` | near 6 of 338 | List menu update and draw. Owns the `"%s"` literal that func_0016CAC0 reads. Register swap only: the two coordinate stores of the second arm and the reload of the confirm value take `$3`/`$2` the other way round. Needed for the rest: `break` (not `return`) in the case-2 arm, a ternary for the cursor x in arm 3, `((sel == 0) ? count : sel) - 1`. Permuter candidate. | [func_0016B6F0.c](near_misses/func_0016B6F0.c) |
| 0x16C2D8 | `func_0016C2D8` | 1,156 | `ui/status_panel.c` | near 28 of 289 | Entry icon/name/description draw. Six stores after `func_00110748` (retail `rgba[3]`, four position zeros, then `rgba[2..0]`) and the ring pointer register (retail `$16`). | [func_0016C2D8.c](near_misses/func_0016C2D8.c) |
| 0x16CAC0 | `func_0016CAC0` | 3,300 | `ui/status_panel.c` | blocked by func_0016B6F0 | Prints `"%s"`, owned by the still-asm func_0016B6F0. Draft 699 of 813 opcode-equal: retail spills `top` and two row values; more live pseudos in its source. | [func_0016CAC0.c](near_misses/func_0016CAC0.c) |
| 0x16D7A8 | `func_0016D7A8` | 692 | `ui/status_panel.c` | near 4 of 173 | The saved copies of `&rgba` / `&tex_uv` swap `$17`/`$21`. | [func_0016D7A8.c](near_misses/func_0016D7A8.c) |
| 0x16DA60 | `func_0016DA60` | 1,428 | `ui/status_panel.c` | near 406 of 455 | Ring details page. Text complete but the draft's frame is 0x290 (retail 0x260): the draft spills ~12 more pseudos. Retail keeps many repeated coordinates in spill slots. Owns `"_777Back"` that func_00170D18 prints. | [func_0016DA60.c](near_misses/func_0016DA60.c) |
| 0x16DFF8 | `func_0016DFF8` | 388 | `ui/status_panel.c` | blocked by func_001694A0 | Copies func_001694A0's 0x80-byte element-name initialiser (and never reads it); ee-gcc emits one copy per file, owned by func_001694A0. | - |
| 0x16E910 | `func_0016E910` | 744 | `ui/status_panel.c` | near 4 of 186 | Ring craft top menu. After func_001683B0 the `item_tex_state` reload and the 0x50 label stride swap `$2`/`$3`. All 120 declaration orders tried. | [func_0016E910.c](near_misses/func_0016E910.c) |
| 0x16EBF8 | `func_0016EBF8` | 3,940 | `ui/status_panel.c` | near 787 of 988 (aligned 320) | Magic combine state machine, 3.9 KB. Last pass: name and tag colours written as `(state != 8) ? hi : lo` and the upload index as `(id != 0x7F) ? id : 0` give retail's `movn` shapes (aligned 314 to 320; the raw count rises because the code length shifts); the alpha pick still branches (nested ternary and split statements worse). Retail if-converts the orb highlight and the upload index (`movn`) where the draft branches; 0x30/0x80 constants in saved registers. Owns the strings and initialisers of func_0016FD70. | [func_0016EBF8.c](near_misses/func_0016EBF8.c) |
| 0x16FD70 | `func_0016FD70` | 3,404 | `ui/status_panel.c` | blocked by func_0016EBF8 | Uses func_0016EBF8's strings and two position initialisers. Draft (func_0016EBF8's text with the differences) 811 of 858 opcode-equal. Last pass: the same colour forms as func_0016EBF8 take it from 705 to 646 of 856 differing. Both drafts need `extern char D_00342E38[][8];`. | [func_0016FD70.c](near_misses/func_0016FD70.c) |
| 0x170D18 | `func_00170D18` | 2,704 | `ui/status_panel.c` | blocked by func_0016DA60 | Ring collection screen; prints `"_777Back"`, owned by func_0016DA60. Draft 624 of 678: title fields are `effect_config_menus[20].width` / `.labels`. | [func_00170D18.c](near_misses/func_00170D18.c) |
| 0x171D38 | `func_00171D38` | 1,624 | `ui/status_panel.c` | near 172 of 406 | Ring equip screen. Saved registers shifted (`sel` in `$20` not `$19`); retail has an `andi` into a temporary then a copy into `slot`. Last pass: `result &= 0xFF` with `result` reused as the slot brought it from 208 to 172; spelled-out selection forms (173) and an `s32` slot (337) ruled out. Retail quirk: two loops index with the stale name-loop variable. | [func_00171D38.c](near_misses/func_00171D38.c) |
| 0x172390 | `func_00172390` | 1,088 | `ui/status_panel.c` | near 14 of 272 | Weapons equipped screen; all opcodes equal. The setup constants and the copy-loop count take `$4-$7, $2, $3` where retail has `$3, $2, $4-$7`: pseudo creation order in the setup block. 126 store orders tried. Last pass: the selection spelled as `if`/`else` (199), an `&&` form (14), a flag set first (28), a `while` copy loop (14), no buffer local (25). Permuter candidate. | [func_00172390.c](near_misses/func_00172390.c) |
| 0x1750F0 | `func_001750F0` | 3,144 | `ui/load_save_shop.c` | near 3 of 786 | Gem shop. The blink at the head written as `x % 32` in the test and both arms fixed two of the swaps. One `$2`/`$3` swap left: the `item_tex_state` pointer after the `func_0017ADC0` call (retail gives it the higher register); `!x`, `[0]`, `(*p)`, `0 == x` and swapped if-arms tried. The draft needs `#include "game/input.h"`. Permuter candidate. | [func_001750F0.c](near_misses/func_001750F0.c) |

## 0x175D38-0x17BBB8: HUD: frame box, key repeat, sound-effect pan, HUD draw, ring select bar, message pool

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x175DD8 | `func_00175DD8` | 1,432 | `ui/frame_box.c` | near 323 of 358 | Frame box: nine func_00178700 draws; a dead `alpha / 1000` keeps the trap. Retail spills seven position/size sums to the stack; register allocation and the schedule of the argument blocks differ (see the .md). | [func_00175DD8.c](near_misses/func_00175DD8.c) [notes](near_misses/func_00175DD8.md) |
| 0x1765B0 | `func_001765B0` | 288 | `ui/menu_key_repeat.c` | near 33 of 72 | Menu key repeat. Last pass: `limit = 30` as a local and a second read of `pad_buttons_held` in the pressed half give retail's structure; only the register of the held-button copy (and so every later one) differs. 36 declaration/initialisation orders all 33. Permuter candidate. | [func_001765B0.c](near_misses/func_001765B0.c) [notes](near_misses/func_001765B0.md) |
| 0x1768F0 | `func_001768F0` | 424 | `sound/se_pan.c` | near 55 of 105 | Sound-effect distance volume/pan. Last pass: retail subtracts the camera angle from the sound angle (the draft had it the other way; same count); the `diff < 0` wrap is a select into a fresh register and `diff > 180` a branch-likely; four if/select forms of the wrap give 55 or 64. The rest is register allocation of the volume, range and result pointer. Needs a three-word result record (the draft declares one). Permuter candidate. | [func_001768F0.c](near_misses/func_001768F0.c) |
| 0x177858 | `func_00177858` | 1,996 | `ui/hud_draw.c` | near 452 of 500 | Small-font HUD text draw, sibling of func_00178028 plus a small ASCII path; first draft from the func_00178028 one, same remaining differences. | [func_00177858.c](near_misses/func_00177858.c) [notes](near_misses/func_00177858.md) |
| 0x178028 | `func_00178028` | 1,752 | `ui/hud_draw.c` | near 399 of 438 | HUD text draw (glyph table, table search, ASCII map, colour escapes). First draft, structure right (opcode-aligned 390 of 434); left: the table search loop, where the punctuation chain reloads the character, initialisation order. | [func_00178028.c](near_misses/func_00178028.c) [notes](near_misses/func_00178028.md) |
| 0x178700 | `func_00178700` | 712 | `ui/hud_draw.c` | near 147 of 178 | Textured strip draw: func_00108518's body plus a `setup == 1` texture-register block. The item.h prototype has the wrong parameter names (the diff fixes them). Retail reloads the cursor from the scratchpad after every store; a volatile area is worse (152). | [func_00178700.c](near_misses/func_00178700.c) [notes](near_misses/func_00178700.md) [headers](near_misses/func_00178700.headers.diff) |
| 0x1789C8 | `func_001789C8` | 664 | `ui/hud_draw.c` | near 9 of 166 | Message window frame. `bottom = pos_y + (height + 0x790)` add order, and 0.5f/0.749f register swap in the second block. Last pass: bottom before top (11), `height +=` first (48), reassociated sums (124, 129), the uv stores swapped (13). Permuter candidate. | [func_001789C8.c](near_misses/func_001789C8.c) |
| 0x178C60 | `func_00178C60` | 3,608 | `ui/hud_draw.c` | not attempted | HUD draw, 3.6 KB. | - |
| 0x179B30 | `func_00179B30` | 1,896 | `ui/hud_status.c` | not attempted | HUD status draw, 1.9 KB. | - |
| 0x17A300 | `func_0017A300` | 1,432 | `ui/ring_select_bar.c` | near 334 of 359 | Ring select bar. No new record needed: two `== 0` byte-field tests joined by `&&` fold into retail's masked 64-bit load. First draft (opcode-aligned 322 of 359); returns 0 early and falls off the end otherwise. Left: array addresses in saved registers, vertex store order, the icon fade. | [func_0017A300.c](near_misses/func_0017A300.c) [notes](near_misses/func_0017A300.md) |
| 0x17AA60 | `func_0017AA60` | 300 | `ui/hud_messages.c` | near 40 of 77 | GIF triangle into the scratchpad packet. Last pass with the current records: area local for the tag, count from the cursor after the loop (40). Retail reads the cursor in the loop at its absolute address; every form tried lets the scratchpad base be hoisted. `end` local 48, volatile read 51. | [func_0017AA60.c](near_misses/func_0017AA60.c) [notes](near_misses/func_0017AA60.md) |
| 0x17AB90 | `func_0017AB90` | 556 | `ui/hud_messages.c` | near 82 of 138 | Inlines func_00108A18's body. Last pass: the old draft measured 114 with the current headers; the area as an inline parameter, the loop cursor at its absolute address and an `end` local give 82 with the loop matching. Left: retail keeps the area base in a callee-saved register (frame 0xA0 vs 0x90). | [func_0017AB90.c](near_misses/func_0017AB90.c) [notes](near_misses/func_0017AB90.md) |
| 0x17ADC0 | `func_0017ADC0` | 572 | `ui/hud_messages.c` | near 68 of 143 | Message window fill: func_00108A18's body as a static inline plus `CALL_UNPROTOTYPED` for the send. Retail stores the tag through one base register, reloads the cursor after it and addresses the colour array off the stack pointer. | [func_0017ADC0.c](near_misses/func_0017ADC0.c) [notes](near_misses/func_0017ADC0.md) |
| 0x17B000 | `func_0017B000` | 892 | `ui/hud_messages.c` | near 52 of 223 | Textured quad through the scratchpad (two A+D blocks, four vertices). First pass: pair local with `pair += n`, per-vertex pointers, count before the cursor store; left: the store order of the first A+D block and the constant registers. Permuter candidate. | [func_0017B000.c](near_misses/func_0017B000.c) [notes](near_misses/func_0017B000.md) |
| 0x17B380 | `func_0017B380` | 900 | `ui/hud_messages.c` | near 54 of 225 | Same quad as func_0017B000 with a colour per vertex; same draft, same remaining differences. Permuter candidate. | [func_0017B380.c](near_misses/func_0017B380.c) [notes](near_misses/func_0017B380.md) |

## 0x17BBB8-0x181EF8: Talk window, spell system core, spell kinds 0-0xA

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x17C738 | `func_0017C738` | 724 | `item/spell_hit_test.c` | needs records | Spell hit test. Calls `ActorCtrl` `on_alert` / `on_check_guard` (`void *` members) and reads the scratchpad hit record that has two legacy views. Typing the members means giving ~16 legacy callbacks one signature (see the .md). | [notes](near_misses/func_0017C738.md) |
| 0x17DA70 | `func_0017DA70` | 292 | not in a unit yet | near 54 | Spell update loop. Retail keeps `D_0034C320[count]` as `sll`/`addu` (no strength reduction) and fills each test's branch-likely slot with the decrement. Retail tests the two flag bits separately with the decrement between them; one combined test merges into `& 3`. Last pass: `do`/`while (--i)`, `while (i--)`, the decrement in both arms and `D[count++]` (63-65) all lose; the draft also needs a declaration of the spell function table. | [func_0017DA70.c](near_misses/func_0017DA70.c) |
| 0x17E6A8 | `func_0017E6A8` | 1,688 | `ring/hold_bolt_spell.c` | near 118 of 422 | Hold bolt flight. Pass 2: the pitch negation before the distance `rand()` call (123) and the order of the six particle parameter stores (118). Left: the float register allocation of pitch, yaw, distance and the constants in both loops. | [func_0017E6A8.c](near_misses/func_0017E6A8.c) |
| 0x17F580 | `func_0017F580` | 1,348 | not in a unit yet | near 9 | Kind 2 (one-frame burst). Last block only: the `color.vec[1] = 64` store is late and three `mtc1` register numbers differ. | [func_0017F580.c](near_misses/func_0017F580.c) |
| 0x17FE48 | `func_0017FE48` | 948 | not in a unit yet | near 7 | Kind 5 (fan bolt). The block-2 `ctrl = 0` store sinks below the colour stores; the ring-word store vs `extra.color[2] = 192` order. Needs a fan-bolt work overlay with `u32` bit-fields. | [func_0017FE48.c](near_misses/func_0017FE48.c) [headers](near_misses/func_0017FE48.headers.diff) |
| 0x1808E8 | `func_001808E8` | 2,340 | not in a unit yet | near 2 | Kind 7 (orb storm, 2.3 KB). Only the order of `effect_particle_params.ctrl = 0` and `effect_particle_extra.unk_10 = 0.005f` in one block. The control-byte bit-field idiom (docs/MATCHING.md) is the first thing to try. | [func_001808E8.c](near_misses/func_001808E8.c) |
| 0x181838 | `func_00181838` | 540 | not in a unit yet | near 17 of 135 | Kind 9 (beam). Last pass: the store order in the draft (from trying each store's position) takes it from 20 to 17; three constant stores still sit differently against the end-point loads. Chained zero stores (20-21) and bit-fields (67) lose. Permuter candidate. | [func_00181838.c](near_misses/func_00181838.c) [notes](near_misses/func_00181838.md) [headers](near_misses/func_00181838.headers.diff) |

## 0x181EF8-0x1B9C28: Spell kinds 0xA and up (0x1A8F58-0x1B9C28 is one retail file)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x187150 | `func_00187150` | 1,260 | `ring/arc_burst_spell.c` | near 32 of 315 | FP register allocation in the `timer > 0x96` arm: retail loads 0.5f before 32.0f and keeps 128.0f in a scratch register. Next: the `(f32)(u32)` conversions through one `u32` local. | [func_00187150.c](near_misses/func_00187150.c) |
| 0x187BD8 | `func_00187BD8` | 928 | `ring/arc_burst_spell.c` | near 11 of 232 | 192.0f/2.5f register swap in the last block (local-alloc priority; sched2 follows it). | [func_00187BD8.c](near_misses/func_00187BD8.c) |
| 0x1883E8 | `func_001883E8` | 1,724 | `ring/mark_spell.c` | near 5 of 431 | After the loop retail stores fade and ctrl before `extra.color[0]`; the draft stores `color[0]` first. The loop spot was closed with the control-byte bit-field. | [func_001883E8.c](near_misses/func_001883E8.c) |
| 0x1893E0 | `func_001893E0` | 1,068 | `ring/lob_spell_impact.c` | near 18 of 267 | First-block FP register numbering and the 32.0f / -PI hoist order of loop 1; one extra instruction in the draft. Needs `extern const Vec4 D_00355CB0` in a game/ header. | [func_001893E0.c](near_misses/func_001893E0.c) |
| 0x18CAD0 | `func_0018CAD0` | 1,688 | not in a unit yet | near 365 of 418 | Allocation cascade: retail frame 0x130 vs 0x120; retail keeps `spell->pos` in a stack slot. Same family as func_0018DA18 and func_0018FC78. | [func_0018CAD0.c](near_misses/func_0018CAD0.c) |
| 0x18DA18 | `func_0018DA18` | 1,892 | not in a unit yet | near 360 of 471 | Allocation cascade: retail rematerialises the life constant 0x18 at each spawn; the draft holds it in a saved register. Same family as func_0018FC78. | [func_0018DA18.c](near_misses/func_0018DA18.c) |
| 0x18EF08 | `func_0018EF08` | 616 | `ring/ground_trail_spell.c` | near 6 of 154 | Retail loads `spell->rot[1]` into `$f0` and 4.0 into `$f2` (the draft swapped) and materialises the zero before the extra base. Next: a block-local `f32 zero = 0.0f`. | [func_0018EF08.c](near_misses/func_0018EF08.c) |
| 0x18FC78 | `func_0018FC78` | 1,320 | not in a unit yet | near 293 of 332 | cse1 threads block 1's skip jump through block 2's identical `!(spell->timer & 7)` test, so 1.0f is shared in `$f23` (retail rematerialises it). Next: a shape where the two tests are not provably equal. | [func_0018FC78.c](near_misses/func_0018FC78.c) |
| 0x19A4C0 | `func_0019A4C0` | 804 | `ring/wave_spell.c` | near 197 of 207 | Wave spell state 1: frame 0xE0 vs 0xC0. gcse PRE copies `&pos_a`/`&pos_b` while cse keeps the memset's address pseudo: two saved registers per array where retail has one. Next: the arrays' addresses passed from pointer locals assigned after the state call. | [func_0019A4C0.c](near_misses/func_0019A4C0.c) |
| 0x19A7E8 | `func_0019A7E8` | 1,260 | `ring/wave_spell.c` | near 32 of 315 | FP register numbering in the orbit/scale block (retail 128.0 in `$f1` then size in `$f20`). | [func_0019A7E8.c](near_misses/func_0019A7E8.c) |
| 0x19B270 | `func_0019B270` | 928 | `ring/wave_spell.c` | near 10 of 232 | Last block: retail holds 192.0 in `$f2` / 2.5 in `$f0` and a different colour/scale store order. | [func_0019B270.c](near_misses/func_0019B270.c) |
| 0x19B6D0 | `func_0019B6D0` | 308 | not in a unit yet | near 14 of 77 | Aura glows: `%hi(player_render_work)` and the full address swap `$18`/`$19`. Next: read the byte through a `u8` member so the loop and the final test use different expressions. | [func_0019B6D0.c](near_misses/func_0019B6D0.c) |
| 0x19B808 | `func_0019B808` | 396 | not in a unit yet | near 10 | Same `$18`/`$19` swap as func_0019B6D0 (table address vs its `%hi`). | [func_0019B808.c](near_misses/func_0019B808.c) |
| 0x19DD48 | `func_0019DD48` | 752 | `ring/spell_bank.c` | near 13 | Size stores (`$f1` vs `$f3`), and in the second block the `lbu`/life store order and the PI/8 load hoisted above `rand() % 3`. | [func_0019DD48.c](near_misses/func_0019DD48.c) |
| 0x19F440 | `func_0019F440` | 1,112 | not in a unit yet | near 7 of 278 | Orbit sparks. Only the radius step's branch shape. A second draft (in the .md) gets the exact branch shape with 12 off (`$f1`/`$f2` swap). Must read the kinds through `extern` D_00355D40 (this file cannot own it). | [func_0019F440.c](near_misses/func_0019F440.c) [notes](near_misses/func_0019F440.md) |
| 0x1A2BE0 | `func_001A2BE0` | 888 | `ring/pillar_spell_strike_fx.c` | near 7 | FP registers of the three `spell->pos` loads (retail pos0 `$f5`, pos1 `$f4`, pos2 `$f3`). Needs `extern const Vec4 D_00355E40` in effect.h. Next: the three loads as one `sceVu0FVECTOR` copy. | [func_001A2BE0.c](near_misses/func_001A2BE0.c) |
| 0x1A47B0 | `func_001A47B0` | 692 | `ring/vortex_spell_fx.c` | near 17 | The two `(f32)timer` conversions land in `$f12` (retail `$f1`, PI/2 in `$f12`). | [func_001A47B0.c](near_misses/func_001A47B0.c) |
| 0x1A7000 | `func_001A7000` | 300 | `ring/target_snare_spell_fx.c` | near 13 | Temporaries `$8/$9/$10` vs the draft `$6/$7/$8`; same body as `WaveSpell_EmitBeam`, which matches. Find what occupies `$6`/`$7` in retail (an argument kept live?). | [func_001A7000.c](near_misses/func_001A7000.c) |
| 0x1ACA68 | `func_001ACA68` | 1,664 | `ring/bound_spell.c` | near 107 of 416 | Bound spell flight. Spark-loop FP registers (retail pitch `$f21`, yaw `$f20`, dist `$f22`) and first-block stores. Next: the angle math through a static inline, or pitch/yaw as one local array. | [func_001ACA68.c](near_misses/func_001ACA68.c) |
| 0x1AE7A0 | `func_001AE7A0` | 1,204 | `ring/rank_spell.c` | near 12 | Particle store block order and the 0x1E constant / ctrl-byte address registers. Retail clears ctrl (`sw $0`) after the `\|= 1` on its top byte. | [func_001AE7A0.c](near_misses/func_001AE7A0.c) |
| 0x1AFBE0 | `func_001AFBE0` | 1,680 | not in a unit yet | near 276 | Structure right; FP register assignment (64.0f in `$f20` retail, `$f22` the draft; -4.0/PI/8 swapped). Not in a unit yet. | [func_001AFBE0.c](near_misses/func_001AFBE0.c) |
| 0x1B19F0 | `func_001B19F0` | 464 | `ring/wheel_spell.c` | near 4 | Retail stores the 0.0f chain tails before the 1.0f tails. All 720 orders of the five 1.0 stores + the 0.0 chain tried; next: the 1.0 group as two chains. | [func_001B19F0.c](near_misses/func_001B19F0.c) |
| 0x1B55E8 | `func_001B55E8` | 1,664 | `ring/crawl_spell.c` | near 272 of 414 | Kind update with func_001B5C68 as its move step. Matches to 0x1B5774; then register pairs swap (table pointer, 64.0f/TWO_PI, PI/12/-8.0f). Pass 2 only re-measured it in its unit. | [func_001B55E8.c](near_misses/func_001B55E8.c) |
| 0x1B5C68 | `func_001B5C68` | 508 | `ring/crawl_spell.c` | near 17 of 127 | Ground move step. Writing the last tests as separate `if (!(...)) return 0;` fixed the tail order. Still different: retail's first `return 1` jumps to the shared final `return 1`, and the second `hit != 0` test is a branch-likely. Tried: a shared return through `else` or `goto` (worse). | [func_001B5C68.c](near_misses/func_001B5C68.c) |

## 0x1B9C28-0x1BCD68: Player and actor state, stats, damage, ring forging

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1BA038 | `func_001BA038` | 2,060 | `player/player_frame.c` | needs records | Per-frame stage actor and player update, called from `main`. Needs an `ActorCtrl` 64-bit bit-field word at 0x58 (`ld 0x58` & 0xC00000), `ActorInfo` 0x34/0x72-0x77, `GameWork` 0x219/0x282, `PlayerRenderWork` 0x163. Not attempted in pass 2. | - |
| 0x1BA848 | `func_001BA848` | 216 | `player/player_frame.c` | near 12 of 54 | Red damage flash (`GameWork.damage_flash`). A `GameWork *` local for the reads plus `game_work_state.damage_flash--` gives retail's `$16`/`$17` split. Still different: retail reloads the counter in the fall-through arm, and loads it for the decrement only after the camera store. Making the pointer or the field `volatile` is worse. | [func_001BA848.c](near_misses/func_001BA848.c) |
| 0x1BA920 | `func_001BA920` | 388 | `player/player_frame.c` | near ~16 | Poison wobble: phase and level are in `$7/$8` where retail has `$6/$7`. In the first HP block retail rebuilds both the `&game_work_state` address and the -1. Tried in pass 2: a `GameWork *` local for the reads (no change), an early return (worse: it adds a stack frame), `s16` locals (worse). | [func_001BA920.c](near_misses/func_001BA920.c) |
| 0x1BC318 | `func_001BC318` | 1,272 | `ring/forge_roll.c` | analysed | Ring forging result roll, 1.3 KB: the roll code of func_001BC810, twice. Attempt it after func_001BC810. | - |
| 0x1BC810 | `func_001BC810` | 992 | `ring/forge_roll.c` | near 206 of 245 | Ring forging result roll. A typed `MagicInfo *` fixes the record index. Each pick loop is `while (roll < lo \|\| roll >= hi)` with a `goto` past `first = i` when i reaches 6; this gives retail's rotated loop with the first test peeled. Still different: the first loop copies `magic_id`, and after the picks the rank code (movz against branches, then the jump table). | [func_001BC810.c](near_misses/func_001BC810.c) |

## 0x1BCD68-0x1BE2C8: Script VM (script/script_vm.c, one retail file)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1BCF68 | `func_001BCF68` | 72 | `script/script_vm.c` | exact, blocked by rule | First free command slot: falls off the end after `if (i == 16)` (retail returns `$2 = 16`, the compare constant). Rule 28 (clang `-Wreturn-type`). | [func_001BCF68.c](near_misses/func_001BCF68.c) |
| 0x1BD790 | `func_001BD790` | 812 | `script/script_vm.c` | near ~10 (50 of 204 counted) | Script assignment expression. Putting `case 0xFF` first in the int and float switches, plus the union select, gives retail's if-conversion. Still different: an extra `daddu` before the final `movz`, and the constant 2 of the kind compare is in the other register. Tried: ternary, if forms, selecting through the kind local, no `packed` local. | [func_001BD790.c](near_misses/func_001BD790.c) |

## 0x1BE2C8-0x1C20E8: Script commands, CD archive reader, memory card screen

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1C1E38 | `McSave_WatchPorts` | 632 | `save/mc_save_update.c` | near 8 of 158 | `McSave_WatchPorts`: only the status-path tail: retail reloads `&mc_save_work` for `op_seq++`, so the load is not hoisted above the port store. Pass 2: a `McSaveWork *` local for the status path (two spellings) changed nothing. | [McSave_WatchPorts.c](near_misses/McSave_WatchPorts.c) |

## 0x1C20E8-0x1C4DEC: Memory card (save/mc_save_load.c, one retail file)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1C2448 | `func_001C2448` | 1,732 | `save/mc_save_load.c` | near 13 of 433 | Read card slots. One register swap in the case 2 success block (offset/pointer vs title/label). Many title/offset spellings tried. Owns the strings that the next five functions use. | [func_001C2448.c](near_misses/func_001C2448.c) [notes](near_misses/func_001C2448.md) [headers](near_misses/func_001C2448.headers.diff) |
| 0x1C2FC8 | `func_001C2FC8` | 104 | `save/mc_save_load.c` | blocked by func_001C2448 | Exact in a draft, but it would emit a second `"/BISLUS-20015"` (owned by func_001C2448). | [func_001C2FC8.c](near_misses/func_001C2FC8.c) |
| 0x1C3118 | `func_001C3118` | 2,152 | `save/mc_save_load.c` | blocked by func_001C2448 | Reads `"/BISLUS-20015"`; owns `"ETERNAL.ICO"` and the format-wait message that func_001C4118 and func_001C4B40 use. Not attempted. | - |
| 0x1C3980 | `func_001C3980` | 880 | `save/mc_save_load.c` | blocked by func_001C2448 | Reads `"/BISLUS-20015"`. Not attempted. | - |
| 0x1C4118 | `func_001C4118` | 292 | `save/mc_save_load.c` | blocked by func_001C3118 | Format wait: reads a message owned by func_001C3118. Not attempted. | - |
| 0x1C4B40 | `func_001C4B40` | 684 | `save/mc_save_load.c` | blocked by func_001C3118 | icon.sys build: its local initialiser points at func_001C3118's `"ETERNAL.ICO"`. Not attempted. | - |

## 0x1C4DEC-0x1C8EE0: Movie player (Sony's ezmpeg sample code)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1C6160 | `MovieDisplay_BuildFieldPackets` | 916 | not in a unit yet | near 16 of 229 | Prologue only: retail computes the texture base as `rows * (buffer_width << 6)`; the draft always folds to `(rows << 6) * buffer_width`. Every spelling tried; the value may come from something gcc cannot fold. | [MovieDisplay_BuildFieldPackets.c](near_misses/MovieDisplay_BuildFieldPackets.c) |
| 0x1C8120 | `MovieStream_IsStampAt` | 156 | not in a unit yet | near 16 of 39 | Retail has no divide trap on `% size`: the region test is a static inline (Sony vibuf.c's `IsPtsInRegion` shape). Left: registers of the two flags and load order. | [MovieStream_IsStampAt.c](near_misses/MovieStream_IsStampAt.c) |
| 0x1C8460 | `MovieStream_GetStamp` | 416 | not in a unit yet | near 25 of 104 | Register allocation: retail keeps `count` in `$9` with a copy in `$8` (first index and final `min`). Hypothesis: a second local `n = count`. | [MovieStream_GetStamp.c](near_misses/MovieStream_GetStamp.c) |

## 0x1C8EE0-0x1C9B18: Debug pages (debug/debug_pages.c)

| address | name | size | unit | state | what differs / what blocks it | attempt |
| --- | --- | ---: | --- | --- | --- | --- |
| 0x1C8EE0 | `func_001C8EE0` | 1,004 | `debug/debug_pages.c` | near 85 of 249 | Debug stage walk (no callers). Retail copies the loaded `part_count` into a separate register for the spin counter; the draft spins in the loaded register. Needs three header members. | [func_001C8EE0.c](near_misses/func_001C8EE0.c) [headers](near_misses/func_001C8EE0.headers.diff) |
| 0x1C9680 | `func_001C9680` | 1,176 | `debug/debug_pages.c` | exact, blocked by rule | Fog debug page. Exact only with `((u8 *)fog)[0xA2]` (a raw pointer cast, rules 14 and 18). Typed through StageControl it is 20 off. See PLAN.md, open decisions (the byte is StageControl 0x122, two bytes past the end of `StageFog`). | [func_001C9680.c](near_misses/func_001C9680.c) [headers](near_misses/func_001C9680.headers.diff) |
