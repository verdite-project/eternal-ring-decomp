# Project plan

Where the matching decompilation of Eternal Ring (`SLUS_200.15`) stands, what is left, and the
decisions the maintainers still have to make. The per-function detail is in
[NEAR_MISSES.md](NEAR_MISSES.md); the rules for new code are in [AGENTS.md](../AGENTS.md).

## State (2026-12-11)

Measured with `make progress` on a clean build:

| | functions | code bytes | |
| --- | ---: | ---: | ---: |
| game (`src/game/`) | 2,593 / 2,830 | 589,548 / 838,368 | 70.32% |
| Sony SDK, libc, libm, libgcc (`src/sce/`) | 762 / 779 | 129,872 / 138,716 | 93.62% |
| overall | 3,355 / 3,609 | 719,420 / 977,084 | 73.63% |

When the repository was taken over, 1,915 of the 2,830 game functions were matched, 274,296
bytes or 32.7% of the game code. 237 game functions are left, 248,820 bytes; each has a row
in [NEAR_MISSES.md](NEAR_MISSES.md).

"Matched" means byte-identical: every C unit is compiled with the period toolchain, placed in
the retail image and must equal it byte for byte, and the linked `build/er.rom` must have the
retail SHA-1 (`build/er.rom: OK (matches retail)`). A function counts as matched only when it
is C; functions still written as `INCLUDE_ASM` lines are included from retail's own
disassembly and do not count. The build still needs the game disc: the disassembly, the data
and the parts no unit covers yet come from the user's own disc image (see
[BUILD.md](BUILD.md)). Making the build work from the SHA-1s alone is the last step of the
plan below.

## How the tree is meant to end up

[AGENTS.md](../AGENTS.md) is written for writing a function the first time: a new file has to
meet every rule there (names, one declaration each, records in `include/`, no casts, no
labels from work batches) so that no cleanup pass is needed later, and `tools/lint.py` checks
the mechanical half. [BUILD.md](BUILD.md) explains the build, `INCLUDE_ASM` and the unit tools;
[MATCHING.md](MATCHING.md) lists every code-generation fact found by building, each with an
example function.

A newcomer will see two kinds of source file under `src/game/`:

- **New units**, named for what they hold (`ui/status_panel.c`, `script/script_vm.c`,
  `ring/arc_burst_spell.c`). A file not listed in `config/lint_legacy.txt` is new and must
  have zero lint findings.
- **Legacy fragment files** from before the takeover, with names like `item_act_d.c`,
  `core_w44_b.c` or `ring_cast_a2.c` (a work-batch label, a fragment letter or a number). Each
  is a piece of a larger retail file, often in the wrong directory (enemy code under
  `collision/`, the script VM's pieces under `libdev/` and `save/`), and many include a
  per-file header under `src/game/`. They are listed in `config/lint_legacy.txt` (750 of the
  1,143 game `.c` files). Their lint counts are held to floors in `config/lint_floors.txt`,
  which only go down: a change may remove findings, never add them.

## Map of the game's code by address

The game's `.text` runs from 0x1000C0 to 0x1C9B18; after it come three small units that keep
plain `-G 8` (`text_log.c`, `pad.c`, `sound.c`) and then the SDK. Retail file boundaries are
known only where the data proves them (shared literals, `static` data, local initialisers,
jump tables, float-constant runs); everywhere else the files are units formed per gap, and
their boundaries are unproven. "Left" counts the functions in [NEAR_MISSES.md](NEAR_MISSES.md).

| range | what the code is | files | left |
| --- | --- | --- | ---: |
| 0x1000C0-0x103518 | `main`, frame tick, display init, memory arenas, game pad, ring menu loop, title sequence, CD read wait | `core/frame_tick.c`, `core/memory.c`, `input/game_pad_update.c`, `core/ring_menu_loop.c`, `core/title_sequence.c`; `main` in no unit. `main` and the title sequence (func_00101F20) are separate retail files (each has its own copies of the memory card strings) | 6 |
| 0x103518-0x104D48 | model file loaders (`Model_LoadTp2`/`Omd`/`Op2`/`Vmd`/`HmdFile` and their parsers), TEX0 bank shift, a debug texture tool | legacy fragments; the loaders are one retail file from about 0x103518 to past 0x103EC8 (proven) | 9 |
| 0x104D48-0x109FD8 | graphics: VU0 model draws that build GIF packets (lights, fog, projection) and the bone transform; VIF1 light and matrix packet senders; VIF1 DMA chain senders for model packets; immediate-mode GIF primitives drawn through the scratchpad draw area into the GIF packet double buffer; per-bone textured strip draws | `gfx/model_gif_draw.c` (0x104D48-0x107BE0), legacy `core/game_loop_a.c` (the VIF1 light/matrix senders, misnamed), `gfx/vu1_model_send.c` (0x107F50-0x108508), `gfx/gif_prim.c` (0x108518-0x109610), legacy `gfx/gfx_w28_h.c`; 0x109738-0x109FD8 in no unit yet (boundaries unproven) | 12 |
| 0x109FD8-0x110CB0 | fogged strip draws and sky draw, model packet bone binders, light matrix, afterimage and letterbox overlays, particle draw, frame backup, VU0 projection and model cull tests, GS state setters | `gfx/model_packet_bones.c`, `gfx/light_matrix.c`, `gfx/screen_overlay.c`, `effect/particle_draw.c`, `gfx/frame_backup.c`, `gfx/model_cull.c`, `gfx/gs_state.c` (one retail file with its neighbour: consecutive `.bss` packet buffers), `gfx/draw_env.c` | 11 |
| 0x110CB0-0x115CE8 | time-of-day light, TM2 and texture table upload, animation pack/clip binding, model animation steps, part marker search, model shadow pass, model packet colour and mirror edits | `core/time_of_day_light.c`, `gfx/texture_upload.c`, `gfx/anim_clip_bind.c`, `gfx/anim_pack_bind.c`, `gfx/model_anim.c`, `gfx/model_packet_edit.c`, legacy `gfx/tex_ops_*.c` | 13 |
| 0x115CE8-0x119FE0 | GS VRAM rectangle copies, stage load, stage model setup and shadow lists, frame draw with fades, stage colours and matrices, model slot arrays, stage model init, shadow receiver pass | `gfx/vram_copy.c`, `core/stage_main.c`, `core/stage_scene.c`, `core/stage_models.c` (boundaries unproven) | 8 |
| 0x119FE0-0x11E488 | the player's first-person controller: the per-frame update called from `main` (input, turning, walking, ring select bar, casting, camera), angle-step helpers, an unreferenced free-fly camera, walk cycle, fall and climb to the floor, platform and camera recoil, weapon model step, death camera; then the two player collision movers chosen per stage | `player/player_control.c` (0x119FE0-0x11C518), legacy `core/core_w33_h.c`, `player/player_motion.c` (0x11C620-0x11CE58), legacy `core/game_loop_d.c`; the movers (from 0x11CF80) in no unit. Probably one retail file with the two fragments inside it (inferred from the calls; no shared data proves it) | 8 |
| 0x11E488-0x122FD8 | never attempted. Its legacy neighbours `core/core_w33_i.c` (bone and spell hit checks against the player and actors) and `core/core_w45_h.c` (a point-against-capsule test), and six functions that contain `pref`, suggest collision and hit tests; unproven | two legacy fragments, the rest in no unit | 11 |
| 0x122FD8-0x12532C | collision geometry tests (result record in the scratchpad at 0x70000000, VU0 macros); two are called from `main` | `collision/range_xz.c`, legacy fragments | 5 |
| 0x125330-0x128A04 | per-stage hooks: init table at 0x32F080, update table at 0x32F210, draw hooks at 0x32F3A0; the orb ceremony timeline steps | `map/stage_*.c`; the legacy neighbours named `core_w32_d`, `gfx_*`, `entity_act_a*` are stage hooks too | 7 |
| 0x128A18-0x12FA18 | per-stage draw hooks, light brightness, item drops and inventory, actor animation play/reset, attacks on the player, bone aim, matrix to Euler angles, debug value editors | `gfx/light_brightness.c`, `item/item_drop.c`, `entity/anim_play.c`, `entity/bone_aim.c`, `entity/matrix_euler.c`, `debug/debug_tune.c`, ... | 8 |
| 0x12FA18-0x13A490 | actor control and update, actor debug menu, debug mode, combat moves, ground enemies (stalker, sentinel) | `entity/actor_*.c`, `model/combat_*.c`, `model/stalker.c`, `model/sentinel*.c`, ... | 4 |
| 0x13A490-0x142A68 | flying enemies and bosses (flyers, patrol boss, part boss, orb stalker, guard) | `enemy/*.c`, some under `collision/`, `map/`, `model/`, `script/` by their legacy neighbours | 5 |
| 0x142A68-0x150350 | hovering and ground enemies (hover guard, colossus, guardian, lurker, swooper, leaper, ambusher, beholder, drake) | `enemy/*.c`, `map/*.c`, `map_object/*.c` | 2 |
| 0x150350-0x1598A8 | orb, strafe and home-return enemies, wyvern, wind zone, enemy debug menu, shockwave, particle spawn and motion | `enemy/*.c`, `effect/particle_spawn.c`, `effect/particle_burst.c`, ... | 8 |
| 0x1598A8-0x161CB8 | particle kind callbacks (init table at 0x330738, update table at 0x330830, both indexed by kind) | `effect/particle_*.c` | 10 |
| 0x161CB8-0x165580 | particle helpers, effect aim, sound: stage banks, BGM, sound-effect voices; ring menu init | `effect/*.c`, `sound/*.c`, `ring/ring_menu.c` | 7 |
| 0x165580-0x168CD8 | ring menu screens, page upload, menu panel, item menu icons and cursor | `ring/ring_menu.c`, `ring/ring_category_list.c`, `ring/ring_equip_labels.c` (proven), `gfx/page_upload.c`, `ui/menu_panel.c`, `item/item_menu_icons.c`, `item/item_menu_cursor.c` (0x167B20-0x168CD8, proven: one shared `.rodata` initialiser) | 9 |
| 0x168CD8-0x1748E0 | status panel and the menu screens (stats, rings, gems, weapons, items, sound, options, ring craft, magic combine) | `ui/status_panel.c`: one retail file, proven (shared `"~%3d"`, `"%s"`, `"_777OK"`, `"r"` literals and copied initialiser blocks) | 18 |
| 0x1748E0-0x175D38 | load and save screens, gem shop | `ui/load_save_shop.c` (no data tie to either neighbour: boundary unproven) | 1 |
| 0x175D38-0x17BBB8 | HUD: frame box, key repeat, sound-effect pan, ring charge gauge, HUD draw, ring select bar, message pool | `ui/frame_box.c`, `ui/menu_key_repeat.c`, `sound/se_pan.c`, `ui/ring_charge.c`, `ui/hud_draw.c`, `ui/hud_status.c`, `ui/ring_select_bar.c`, `ui/hud_messages.c`, legacy font fragments between. At least 0x1776D8-0x17B788 is one retail file (a shared `.sdata` string), not merged | 16 |
| 0x17BBB8-0x17C3D8 | talk/message window state (called from `main`) | `ui/hud_messages.c`, a legacy fragment | 0 |
| 0x17C3D8-0x17DC30 | spell system core: steering, aimed-actor search, hit test, slot allocator, view-cone check, update loop | `item/spell_*.c`, `effect/spell_slot_alloc.c` | 2 |
| 0x17DC30-0x181EF8 | spell kinds 0-9 and the first state of 0xA (init table at 0x34BB30, update table at 0x34BD68) | `ring/*_spell.c` | 5 |
| 0x181EF8-0x1A8F58 | spell kinds 0xA onwards: per-kind states and the sprite/particle spawners | `ring/*.c`, `effect/trail_emitter.c`, `effect/burst_emitter.c`. 0x18C780-0x1962F4 is probably one retail file (a double literal sits inside the block of initialiser vectors that its spell functions copy), not merged | 18 |
| 0x1A8F58-0x1B9C28 | spell kinds (seek, faction, bound, lasting, rank, burst, wheel, prism bolt, pillar, ...) and shared spell colour/spark helpers | one retail file, proven by one `.rodata` run of `Vec4` initialisers and doubles used across the whole range; today ~89 units (`ring/*.c`) that read those initialisers through `extern const` until they are joined | 6 |
| 0x1B9C28-0x1BBC00 | player and actor state: screen status effects (pulse, poison wobble, damage flash), actor culling and range callbacks, the per-frame actor/player update called from `main`, player stat init, ring element bonuses, the two damage calculations | `libdev/actor_culling.c`, `libdev/player_stats.c`, ... (the `libdev` directory is a legacy label, not a subsystem) | 6 |
| 0x1BBC00-0x1BCD68 | element power, overlay queue, level up, ring forging result rolls | `libdev/overlay_queue.c`, `libdev/level_up.c` | 3 |
| 0x1BCD68-0x1BE2C8 | script VM: VM init, operand read, conditions, run loops, assignment | `script/script_vm.c`: one retail file, proven (shared `.sbss` statics) | 6 |
| 0x1BE2C8-0x1C10E0 | script command handlers (opcode tables at 0x34CCA0 for 0x64.. and 0x34CE30 for 0xC8..) | `script/*.c`, legacy `save_*` and `event_ops*` fragments | 1 |
| 0x1C10E0-0x1C20E8 | CD archive reader, memory card screen | `core/cd_archive_read.c`, `save/mc_save_update.c` | 1 |
| 0x1C20E8-0x1C4DEC | memory card: check, slots, format, save and load, icon.sys | `save/mc_save_load.c`: one retail file, proven (shared `"/BISLUS-20015"`, `"ETERNAL.ICO"`); probably starts at 0x1C1928 and runs to 0x1C4F64 | 6 |
| 0x1C4DEC-0x1C8EE0 | movie player: Sony's ezmpeg sample code (`vibuf.c`, `audiodec.c`, `main.c`), memory card unformat | legacy `gfx/movie_*.c`, `save/mc_unformat_*.c` | 3 |
| 0x1C8EE0-0x1C9B18 | debug pages (stage walk, light matrix and fog tune pages) | `debug/debug_pages.c` (one unit by `tools/unit.py funcs`) | 2 |

## What is left

Counts from [NEAR_MISSES.md](NEAR_MISSES.md) (237 functions, 248,820 bytes):

| state | functions | bytes |
| --- | ---: | ---: |
| near (an attempt exists) | 145 | 103,308 |
| exact, blocked by rule | 4 | 2,100 |
| blocked by another function | 10 | 14,452 |
| needs records | 6 | 6,424 |
| analysed | 9 | 23,048 |
| not attempted | 63 | 99,488 |

- **A few instructions off.** 52 functions are 10 instructions or fewer off, 11 of them by 2:
  func_00103160, func_001139C8, func_001150C8, func_00126A78, func_00142788, func_00144718,
  func_00155CA8, func_00157E40, func_0015B180, func_00166410, func_001808E8. Most of these
  are a register swap or a store-order tie that dozens of hand-written spellings did not move.
  They are the natural candidates for an automated permuter; none has been run yet (see the
  open decisions). Before that, try the code-generation facts in [MATCHING.md](MATCHING.md)
  that came later than the attempt (the control-byte bit-field, chained stores, loop-body
  temporaries, `sceVu0FVECTOR` initialisers): several rows predate them. Some rows come in
  families where one fix should close several: func_00108A18 and func_00109090 (identical
  bodies), func_0011B9D0 and func_0011BAB0 (the same body with the yaw or pitch angle), and
  func_00108518 with func_00108798, func_00109398, func_00108B40 and func_00108E00 (the same
  GIF primitive code with other registers or vertex counts; inferred, not tested).
- **Blocked by a still-asm owner of shared data.** A string or local initialiser belongs to the
  first function in the file that uses it; C for a later user would emit a second copy. The
  chains:
  - func_0016B6F0 (`"%s"`) -> func_0016CAC0
  - func_001694A0 (element-name initialiser) -> func_0016DFF8
  - func_0016EBF8 (strings, two position initialisers) -> func_0016FD70
  - func_0016DA60 (`"_777Back"`) -> func_00170D18
  - func_0016A808 (`"r"`) -> func_001746C0
  - func_001C2448 (`"/BISLUS-20015"`) -> func_001C2FC8 (exact in a draft), func_001C3118,
    func_001C3980; func_001C3118 (`"ETERNAL.ICO"`, the format message) -> func_001C4118,
    func_001C4B40
  - also func_00162D80 -> func_0015A6E0, which inlines it.
- **Shared records first.** func_00164CA0 (`StageControl.se_map`), func_0017A300 (a
  bit-field view of `GameWork` 0x268), func_0017C738 (typed `ActorCtrl` callbacks; about 16
  legacy callbacks must take one signature, see its notes), func_001BA038 (an `ActorCtrl`
  64-bit bit-field word and several members), func_001BB2C8 (`ActorAttack` status entries),
  and `Memory_ConfigureArenas` (func_001012C8), which is exact in its draft but needs a unit
  of its own (retail compiled it without `Memory_ZeroWords`' prototype in scope) and names for
  three data symbols. Many near rows also list records they need: the player controller
  (func_0011CB58, func_0011BB90, func_00119FE0) needs the camera matrix globals named and a
  `StageParams` record for the per-stage table D_001F5910.
- **Large functions never attempted (or only analysed).** `main` (2.9 KB), the player's
  per-frame update func_00119FE0 (6.6 KB, analysed with a plan in its notes), the title sequence
  func_00101F20 (4.7 KB), the stage load func_00116450 (4.0 KB), the frame draw func_00117FC0
  (4.1 KB), the stage model setup func_00117630 (2.4 KB), the menu functions func_00167B20,
  func_00169FC8, func_0016AFB8, func_0016B6F0, the HUD draws func_00177858, func_00178028,
  func_00178C60, func_00179B30, the collision tests func_00122FD8, func_00123DF8,
  func_001245A8, func_00124BE8 (they need VU0 macros and a collision result record), and the
  eighteen functions that contain `pref` (open decision 2).
- **The range 0x11E488-0x122FD4** (11 functions, 18,480 bytes, around two legacy fragments)
  has never been attempted; six of its functions contain `pref`.

## Open decisions

For the maintainers. Each needs a yes or no before the affected functions can land.

1. **Value-returning functions with a path that returns nothing.** func_0013D088,
   func_00114450 and func_001BCF68 match exactly only when declared as returning a value
   while one path falls off the end (retail leaves a live value in `$v0`; as `void` the
   compiler clobbers it in a delay slot). func_001141D0 has the same shape and is 9 off. clang
   `-Wreturn-type` flags them, and rule 28 with the zero-findings rule for new files blocks
   them. Options: a lint exemption with a kept one-line reason (like rule 21's kept
   spellings); a marker macro in `include/common.h` that documents the fall-through; or leave
   them as asm. These three are the `exact, blocked by rule` rows of this kind in
   [NEAR_MISSES.md](NEAR_MISSES.md); the fourth row in that state, func_001C9680, is blocked
   by a raw pointer cast instead (decision 5).
2. **`pref` instructions.** Twelve functions that have rows with what is known about them
   contain `pref`, which C cannot produce: func_00104D48, func_00106230, func_00106A38,
   func_00109FD8, func_0010A530, func_0010B188, func_0010C090, func_0010E690, func_001152D8,
   func_00115408, func_0011CF80 and func_0011D9E0 (26,768 bytes). Six more in the
   never-attempted range contain it too: func_0011E488, func_0011F818, func_00121438,
   func_00121720, func_001220A0 and func_00122580 (15,340 bytes; 42,108 bytes for all
   eighteen). Rule 23 allows asm only as a header macro around VU0 instructions plus a few
   helper moves (`tools/lint.py`, `asm_in_h`); one legacy file, `gfx/gfx_w29_h.c`, already
   matches a function with an inline `pref` statement and is counted by `asm_in_c`. The Shadow Tower Abyss project's policy, which this one
   follows, allows VU0 header macros plus three named exceptions (quadword copy, `ei`, DMA
   wait). The proposed route is one more named exception: a single `pref` macro in one header,
   accepted by the lint check by name. Related and also open: `Vector_Copy` and
   `Vector_CopyQuadword` keep inline asm in a `.c` file (register copy helpers with no VU0
   instruction).
3. **Calls retail made without a prototype in scope.** AGENTS.md rule 15: the caller keeps a
   commented file-local declaration when the true prototype's header is not otherwise needed,
   else writes `CALL_UNPROTOTYPED(ret, fn, (params))(args)` (`include/common.h`). It is in use
   throughout (154 calls in 38 files) and still can be overruled, for example in favour of
   always the kept declaration, or a per-callee wrapper macro.
4. **How units are formed from fragments.** So far fragments are merged only on retail-file
   evidence (a shared literal, `static`, local initialiser, jump table or float-constant run;
   a merge that shifts bytes marks a boundary), and gaps without evidence become one new unit
   per gap. The alternative, used elsewhere, is to merge link-order neighbours of one theme and
   accept a merge when the build stays byte-identical. Evidence-only is the current practice;
   confirm or change it before the legacy files are merged in bulk.
5. **The fog debug page, func_001C9680.** It matches exactly only as `((u8 *)fog)[0xA2]`. In
   the tree `StageFog` is 0xA0 bytes at `StageControl` + 0x80, so `fog + 0xA2` is
   `StageControl` + 0x122, which is `pad_122[0]`: two bytes past the end of `StageFog`, still
   not a member reachable from the fog pointer. Spelled through `stage_control` it is 20 off
   (retail addresses it from the fog pointer). Options: let `StageFog` run past 0xA3 (moving
   `time_of_day_light`, `unk_121` and the byte into it); a separate record for the block from
   `StageControl` + 0x80 to + 0x124; or leave it as asm.
6. **Running a permuter.** No permuter has been run. The 52 rows at 10 or fewer are ready
   (each has a draft). Open: whether to run one, who does, and how a result lands: permuter
   output must be rewritten to pass every rule (lint `match_artifacts` rejects its leftovers),
   and the build's SHA-1 check, not the permuter's score, decides.

## Structural work beyond matching

Matching is not the end. In order:

1. **Merge the legacy fragment files into retail files**, by the evidence above (`tools/unit.py
   merge`), renaming each merged file for what it holds and moving it to the right directory.
   The lint counts that measure this (floors in `config/lint_floors.txt`):
   - `legacy_include` 817: `#include`s of a per-file header under `src/game` (a merged unit
     includes only `include/` headers);
   - `label_files` 663: game `.c` file names with a work-batch label, fragment letter or number;
   - `label_funcs` 955: game function names in `config/symbol_addrs.txt` with a work-batch or
     file label (each needs a real name with evidence, or `func_<ADDR>`);
   - `d_refs` 1,211: references to `D_<ADDR>` data placeholders in legacy files (another 775
     in new files are counted for information).
2. **Name the data**: 333 of 1,800 game globals have names (`make progress`, readability).
3. **Remove the per-file headers** under `src/game` (267 left, `game_headers_in_src`) by moving
   each record and prototype to its subsystem header.
4. **Data ownership**: define every data object in the C file that owns it, in retail order
   (rule 10), and the four VU1 microprograms in the ELF's `.DVP.overlay` sections, so that the
   build no longer needs the disc and checks only the SHA-1.

Two tool gaps slow this down: `tools/rename.py` renames functions only, so there is no
supported way to rename a `D_<ADDR>` global (and the `d_refs` floor blocks new `D_`
references in legacy files); and the certainty count table at the top of
[FUNCTION_NAMES.md](FUNCTION_NAMES.md), which `tools/rename.py` rewrites, conflicts on every
rebase (it currently lists certainty 1 twice).

## Picking something up

1. Choose a row in [NEAR_MISSES.md](NEAR_MISSES.md). Read its notes and the facts in
   [MATCHING.md](MATCHING.md); check the open decisions above if its state is
   blocked by a rule.
2. Build the tree once as [BUILD.md](BUILD.md) describes (`make`, which ends with
   `build/er.rom: OK (matches retail)`), then `make progress` and keep a copy of the matched
   function list from `build/report.json`.
3. Find the function's unit: the table's unit column, or `tools/unit.py funcs <start> <end>`.
   If it is in no unit, create one over its gap with `tools/unit.py new <path> <start> <end>`.
   Check the end address against `tools/unit.py funcs` first: with a wrong end address `new`
   can overwrite an existing unit, the function it held falls back to asm, and the build
   still passes because the asm is byte-exact.
4. Replace the `INCLUDE_ASM(<name>);` line with the draft from `near_misses/`, apply its
   header diff by hand (the headers have moved since), and update renamed callees and members.
5. Iterate with `make` and `tools/match.py diff <unit>`. `match.py diff` reports OK for
   functions that are still `INCLUDE_ASM` and masks `$gp` offsets, so two swapped
   gp-relative stores look identical there: only the build's SHA-1 check decides.
6. When it matches, make it meet [AGENTS.md](../AGENTS.md) (names with evidence through
   `tools/rename.py`, prototypes in the subsystem header, no new casts or `extern`s), run
   `FORMAT_UNCRUSTIFY=1 tools/format.py <files>` on the touched sources (lint's `format`
   check runs the formatter with uncrustify; plain `tools/format.py` drops the blank lines
   uncrustify adds, and lint then reports `format=N`), and run `tools/lint.py`.
7. `make progress` again and compare the matched function list with the copy from step 2:
   nothing may have dropped out. Delete the draft from `near_misses/` and the row from
   [NEAR_MISSES.md](NEAR_MISSES.md) in the same commit.
8. Every commit: the build's SHA-1 check and `tools/lint.py` both pass.
