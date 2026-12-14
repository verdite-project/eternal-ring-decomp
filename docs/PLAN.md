# Project plan

Where the matching decompilation of Eternal Ring (`SLUS_200.15`) stands, what is left, and the
decisions the maintainers still have to make. The per-function detail is in
[NEAR_MISSES.md](NEAR_MISSES.md); the rules for new code are in [AGENTS.md](../AGENTS.md).

## State (2026-12-14)

Measured with `make progress` on a clean build:

| | functions | code bytes | |
| --- | ---: | ---: | ---: |
| game (`src/game/`) | 2,671 / 2,830 | 646,720 / 838,368 | 77.14% |
| Sony SDK, libc, libm, libgcc (`src/sce/`) | 762 / 779 | 129,872 / 138,716 | 93.62% |
| overall | 3,433 / 3,609 | 776,592 / 977,084 | 79.48% |

When the repository was taken over, 1,915 of the 2,830 game functions were matched, 274,296
bytes or 32.7% of the game code. 159 game functions are left, 191,648 bytes; each has a row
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
  per-file header under `src/game/`. They are listed in `config/lint_legacy.txt` (about 750 of
  the 1,165 game `.c` files). Their lint counts are held to floors in `config/lint_floors.txt`,
  which only go down: a change may remove findings, never add them.

## Map of the game's code by address

The game's `.text` runs from 0x1000C0 to 0x1C9B18; after it come three small units that keep
plain `-G 8` (`text_log.c`, `pad.c`, `sound.c`) and then the SDK. Retail file boundaries are
known only where the data proves them (shared literals, `static` data, local initialisers,
jump tables, float-constant runs); everywhere else the files are units formed per gap, and
their boundaries are unproven. "Left" counts the functions in [NEAR_MISSES.md](NEAR_MISSES.md).

| range | what the code is | files | left |
| --- | --- | --- | ---: |
| 0x1000C0-0x103518 | `main`, frame tick, display init, memory arenas, game pad, ring menu loop, title sequence, CD read wait | `core/frame_tick.c`, `core/memory.c`, `core/memory_config.c`, `input/game_pad_update.c`, `core/ring_menu_loop.c`, `core/title_sequence.c`; `main` in no unit. `main` and the title sequence (func_00101F20) are separate retail files (each has its own copies of the memory card strings) | 4 |
| 0x103518-0x104D48 | model file loaders (`Model_LoadTp2`/`Omd`/`Op2`/`Vmd`/`HmdFile` and their parsers), TEX0 bank shift, a debug frame-page viewer | legacy fragments; the loaders are one retail file from about 0x103518 to past 0x103EC8 (proven) | 3 |
| 0x104D48-0x109FD8 | graphics: VU0 model draws that build GIF packets (lights, fog, projection) and the bone transform; VIF1 light and matrix packet senders; VIF1 DMA chain senders for model packets; immediate-mode GIF primitives drawn through the scratchpad draw area into the GIF packet double buffer; per-bone textured strip draws | `gfx/model_gif_draw.c` (0x104D48-0x107BE0), legacy `core/game_loop_a.c` (the VIF1 light/matrix senders, misnamed), `gfx/vu1_model_send.c` (0x107F50-0x108508), `gfx/gif_prim.c` (0x108518-0x109610), legacy `gfx/gfx_w28_h.c`; 0x109738-0x109FD8 in no unit yet (boundaries unproven) | 12 |
| 0x109FD8-0x110CB0 | fogged strip draws and sky draw, model packet bone binders, light matrix, afterimage and letterbox overlays, particle draw, frame backup, VU0 projection and model cull tests, GS state setters | `gfx/model_packet_bones.c`, `gfx/light_matrix.c`, `gfx/screen_overlay.c`, `effect/particle_draw.c`, `gfx/frame_backup.c`, `gfx/model_cull.c`, `gfx/gs_state.c` (one retail file with its neighbour: consecutive `.bss` packet buffers), `gfx/draw_env.c` | 9 |
| 0x110CB0-0x115CE8 | time-of-day light, TM2 and texture table upload, animation pack/clip binding, model animation steps, part marker search, model shadow pass, model packet colour and mirror edits | `core/time_of_day_light.c`, `gfx/texture_upload.c`, `gfx/anim_clip_bind.c`, `gfx/anim_pack_bind.c`, `gfx/model_anim.c`, `gfx/model_packet_edit.c`, legacy `gfx/tex_ops_*.c` | 11 |
| 0x115CE8-0x119FE0 | GS VRAM rectangle copies, stage load, stage model setup and shadow lists, frame draw with fades, stage colours and matrices, model slot arrays, stage model init, shadow receiver pass | `gfx/vram_copy.c`, `core/stage_main.c`, `core/stage_scene.c`, `core/stage_models.c` (boundaries unproven) | 8 |
| 0x119FE0-0x11E488 | the player's first-person controller: the per-frame update called from `main` (input, turning, walking, ring select bar, casting, camera), angle-step helpers, an unreferenced free-fly camera, walk cycle, fall and climb to the floor, platform and camera recoil, weapon model step, death camera; then the two player collision movers chosen per stage | `player/player_control.c` (0x119FE0-0x11C518), legacy `core/core_w33_h.c`, `player/player_motion.c` (0x11C620-0x11CE58), legacy `core/game_loop_d.c`; the movers (from 0x11CF80) in no unit. Probably one retail file with the two fragments inside it (inferred from the calls; no shared data proves it) | 4 |
| 0x11E488-0x122FD8 | the two per-frame actor collision movers, the player's weapon swing against the actors, floor height and player passes over the stage hit meshes, the stage actor and prop drops, sphere-triangle test | `collision/actor_collision.c` (0x11E488-0x120C78), legacy `core/core_w33_i.c`, `collision/collision_queries.c` (0x120DA0-0x122988), legacy `core/core_w45_h.c`, `collision/sphere_triangle.c` (boundaries unproven) | 7 |
| 0x122FD8-0x12532C | collision geometry tests (result record in the scratchpad at 0x70000000, VU0 macros), the look-at target picker and item pickup; two are called from `main` | `collision/triangle_tests.c`, `collision/range_xz.c`, `collision/segment_cylinder.c`, `player/item_pickup.c`, legacy fragments | 2 |
| 0x125330-0x128A04 | per-stage hooks: init table at 0x32F080, update table at 0x32F210, draw hooks at 0x32F3A0; the orb ceremony timeline steps | `map/stage_*.c`; the legacy neighbours named `core_w32_d`, `gfx_*`, `entity_act_a*` are stage hooks too | 2 |
| 0x128A18-0x12FA18 | per-stage draw hooks, light brightness, item drops and inventory, actor animation play/reset, attacks on the player, bone aim, matrix to Euler angles, debug value editors | `gfx/light_brightness.c`, `item/item_drop.c`, `entity/anim_play.c`, `entity/bone_aim.c`, `entity/matrix_euler.c`, `debug/debug_tune.c`, ... | 4 |
| 0x12FA18-0x13A490 | actor control and update, actor debug menu, debug mode, combat moves, ground enemies (stalker, sentinel) | `entity/actor_*.c`, `model/combat_*.c`, `model/stalker.c`, `model/sentinel*.c`, ... | 0 |
| 0x13A490-0x142A68 | flying enemies and bosses (flyers, patrol boss, part boss, orb stalker, guard) | `enemy/*.c`, some under `collision/`, `map/`, `model/`, `script/` by their legacy neighbours | 4 |
| 0x142A68-0x150350 | hovering and ground enemies (hover guard, colossus, guardian, lurker, swooper, leaper, ambusher, beholder, drake) | `enemy/*.c`, `map/*.c`, `map_object/*.c` | 0 |
| 0x150350-0x1598A8 | orb, strafe and home-return enemies, wyvern, wind zone, enemy debug menu, shockwave, particle spawn and motion | `enemy/*.c`, `effect/particle_spawn.c`, `effect/particle_burst.c`, ... | 5 |
| 0x1598A8-0x161CB8 | particle kind callbacks (init table at 0x330738, update table at 0x330830, both indexed by kind) | `effect/particle_*.c` | 5 |
| 0x161CB8-0x165580 | particle helpers, effect aim, sound: stage banks, BGM, sound-effect voices; ring menu init | `effect/*.c`, `sound/*.c`, `ring/ring_menu.c` | 3 |
| 0x165580-0x168CD8 | ring menu screens, page upload, menu panel, item menu icons and cursor | `ring/ring_menu.c`, `ring/ring_category_list.c`, `ring/ring_equip_labels.c` (proven), `gfx/page_upload.c`, `ui/menu_panel.c`, `item/item_menu_icons.c`, `item/item_menu_cursor.c` (0x167B20-0x168CD8, proven: one shared `.rodata` initialiser) | 8 |
| 0x168CD8-0x1748E0 | status panel and the menu screens (stats, rings, gems, weapons, items, sound, options, ring craft, magic combine) | `ui/status_panel.c`: one retail file, proven (shared `"~%3d"`, `"%s"`, `"_777OK"`, `"r"` literals and copied initialiser blocks) | 12 |
| 0x1748E0-0x175D38 | load and save screens, gem shop | `ui/load_save_shop.c` (no data tie to either neighbour: boundary unproven) | 0 |
| 0x175D38-0x17BBB8 | HUD: frame box, key repeat, sound-effect pan, ring charge gauge, HUD draw, ring select bar, message pool | `ui/frame_box.c`, `ui/menu_key_repeat.c`, `sound/se_pan.c`, `ui/ring_charge.c`, `ui/hud_draw.c`, `ui/hud_status.c`, `ui/ring_select_bar.c`, `ui/hud_messages.c`, legacy font fragments between. At least 0x1776D8-0x17B788 is one retail file (a shared `.sdata` string), not merged | 14 |
| 0x17BBB8-0x17C3D8 | talk/message window state (called from `main`) | `ui/hud_messages.c`, a legacy fragment | 0 |
| 0x17C3D8-0x17DC30 | spell system core: steering, aimed-actor search, hit test, slot allocator, view-cone check, update loop | `item/spell_*.c`, `effect/spell_slot_alloc.c` | 2 |
| 0x17DC30-0x181EF8 | spell kinds 0-9 and the first state of 0xA (init table at 0x34BB30, update table at 0x34BD68) | `ring/*_spell.c` | 5 |
| 0x181EF8-0x1A8F58 | spell kinds 0xA onwards: per-kind states and the sprite/particle spawners | `ring/*.c`, `effect/trail_emitter.c`, `effect/burst_emitter.c`. 0x18C780-0x1962F4 is probably one retail file (a double literal sits inside the block of initialiser vectors that its spell functions copy), not merged | 17 |
| 0x1A8F58-0x1B9C28 | spell kinds (seek, faction, bound, lasting, rank, burst, wheel, prism bolt, pillar, ...) and shared spell colour/spark helpers | one retail file, proven by one `.rodata` run of `Vec4` initialisers and doubles used across the whole range; today ~89 units (`ring/*.c`) that read those initialisers through `extern const` until they are joined | 5 |
| 0x1B9C28-0x1BBC00 | player and actor state: screen status effects (pulse, poison wobble, damage flash), actor culling and range callbacks, the per-frame actor/player update called from `main`, player stat init, ring element bonuses, the two damage calculations | `libdev/actor_culling.c`, `libdev/player_stats.c`, ... (the `libdev` directory is a legacy label, not a subsystem) | 2 |
| 0x1BBC00-0x1BCD68 | element power, overlay queue, level up, ring forging result rolls | `libdev/overlay_queue.c`, `libdev/level_up.c` | 2 |
| 0x1BCD68-0x1BE2C8 | script VM: VM init, operand read, conditions, run loops, assignment | `script/script_vm.c`: one retail file, proven (shared `.sbss` statics) | 2 |
| 0x1BE2C8-0x1C10E0 | script command handlers (opcode tables at 0x34CCA0 for 0x64.. and 0x34CE30 for 0xC8..) | `script/*.c`, legacy `save_*` and `event_ops*` fragments | 0 |
| 0x1C10E0-0x1C20E8 | CD archive reader, memory card screen | `core/cd_archive_read.c`, `save/mc_save_update.c` | 1 |
| 0x1C20E8-0x1C4DEC | memory card: check, slots, format, save and load, icon.sys | `save/mc_save_load.c`: one retail file, proven (shared `"/BISLUS-20015"`, `"ETERNAL.ICO"`); probably starts at 0x1C1928 and runs to 0x1C4F64 | 2 |
| 0x1C4DEC-0x1C8EE0 | movie player: Sony's ezmpeg sample code (`vibuf.c`, `audiodec.c`, `main.c`), memory card unformat | legacy `gfx/movie_*.c`, `save/mc_unformat_*.c` | 2 |
| 0x1C8EE0-0x1C9B18 | debug pages (stage walk, light matrix and fog tune pages) | `debug/debug_pages.c` (one unit by `tools/unit.py funcs`) | 2 |

## What is left

Counts from [NEAR_MISSES.md](NEAR_MISSES.md) (159 functions, 191,648 bytes). Every one of
them has a row with a draft or notes; what has been tried on each is recorded in its row.

| state | functions | bytes |
| --- | ---: | ---: |
| near, within 12 instructions | 32 | 21,204 |
| near, further (including full drafts measured as "N off") | 112 | 157,112 |
| exact, blocked by a rule | 11 | 5,408 |
| exact, waiting on another function | 2 | 1,816 |
| blocked behind another function | 2 | 6,108 |

- **Large functions with full drafts.** The largest functions left all have complete drafts
  at retail's length or within a few instructions of it, and differ in register choice,
  spills and scheduling rather than in structure: the two actor collision movers
  func_0011E488 and func_0011F818 (5 KB each) and the two player collision movers
  func_0011CF80 and func_0011D9E0, the player's per-frame update func_00119FE0 (6.6 KB), the
  title sequence func_00101F20 (4.7 KB), `main` (2.9 KB), the stage load func_00116450, the
  frame draw func_00117FC0 and the stage model setup func_00117630, and the model GIF draws
  func_00104D48, func_00106230, func_00106A38 and func_0010B188. The HUD packet draws
  (func_00177858, func_00178028, func_00178C60, func_00179B30) and the status-panel screens
  are in the same position. Several drafts need header changes that are not in the tree
  yet (their `.headers.diff`).
- **A few instructions off.** 32 functions are within 12 instructions, 8 of them by 2:
  func_00103160, func_001139C8, func_001150C8, func_00155CA8, func_00157E40, func_00166410,
  func_001789C8, func_001808E8. Nearly all are compiler tie-breaks (a register swap, a
  store order, one delay-slot fill) that hand-written spellings and permuter runs did not
  move; the rows say what each run found. Before trying again, check the code-generation
  facts in [MATCHING.md](MATCHING.md) dated after the row's attempt. Some rows come in
  families where one fix should close several: func_00108A18 and func_00109090 (identical
  bodies), and func_00108518 with func_00108798, func_00109398, func_00108B40 and
  func_00108E00 (the same GIF primitive code with other registers or vertex counts;
  inferred, not tested).
- **Order constraints.** func_00104D48 must become C before func_00106230 and func_00106A38:
  it is the first user of the two read-only colour templates they copy, and ee-gcc emits such
  data once per file with its first user.
- **Blocked behind a still-asm owner of shared data.** A string or local initialiser belongs
  to the first function in the file that uses it; C for a later user would emit a second
  copy. The chains:
  - func_0016C2D8 (a local initialiser) -> func_0016DA60 (exact in a draft; owns the label
    that func_00170D18 prints) -> func_00170D18
  - func_001694A0 (element-name initialiser) -> func_0016DFF8 (exact in a draft)
  - func_0016EBF8 (strings, two position initialisers) -> func_0016FD70
  - also func_00162D80 -> func_0015A6E0, which inlines it (an inlined helper, not a data
    owner: the two share the same open point).
- **Shared records.** Several near rows list records or members they need first (their
  headers diffs): the player controller func_00119FE0 (`PlayerRenderWork` fields, ring and
  spell record fields), func_0017A300 (a bit-field view of `GameWork` 0x268), func_001BA038,
  the hit-mesh walk family (func_00121438.headers.diff) and the model draws
  (func_00106230.headers.diff).
- **`pref`.** 15 of the functions left contain `pref` (func_00104D48, func_00106230,
  func_00106A38, func_00109FD8, func_0010A530, func_0010B188, func_0010C090, func_0011CF80,
  func_0011D9E0, func_0011E488, func_0011F818, func_00121438, func_00121720, func_001220A0,
  func_00122580); their drafts use `EE_PREFETCH` (open decision 2).

## Open decisions

For the maintainers. Each needs a yes or no before the affected functions can land.

1. **Exact drafts blocked by a rule.** Eleven functions (5,408 bytes) have drafts in
   `docs/near_misses/` that build byte-identical; none is committed under `src/`, because each
   needs a construct a rule forbids. Grouped by the decision that would release them:
   - *A value-returning function with a path that has no `return`* (rule 28, clang
     `-Wreturn-type`; retail leaves a live value in `$v0`, and as `void` the compiler clobbers
     it in a delay slot): func_00114450, func_0013D088, func_00166BE8, func_001BCF68,
     func_001C2FC8; 1,256 bytes. Options: a lint exemption with a kept one-line reason (like
     rule 21's kept spellings), a marker macro in `include/common.h` that documents the
     fall-through, or leave them as asm. func_001141D0 (9 off) and func_0017A300 have the
     same shape.
   - *A raw data-pointer cast* (rules 14 and 18), each with a fix-the-record alternative;
     1,948 bytes: `Memory_ResetArenas` (one store through `u8 **`; or settle
     `MemoryArena.primary_base` as `u8 *`, which today breaks two other units),
     func_001C4B40 (the 5-byte icon.sys head copied as a word and a byte; or a 5-byte head
     record, not tried), func_001C9680 (decision 5).
   - *A function-pointer cast at a callback call* (rule 15, lint `fn_casts`): func_0017C738,
     724 bytes. Alternatives: unprototyped member types (two clang warnings over the floor), or
     one signature for the about 16 callbacks stored in `ActorCtrl.on_alert` and
     `on_check_guard`, which first needs `Actor_SelectBestSlot`'s parameter settled (two of
     those callbacks pass it the spell).
   - *Spellings with no retail evidence*: func_001689C0 (the space test through a one-line
     inline helper that returns `*str`) and func_0016D7A8 (a pointer to a parameter kept for
     one read); 1,480 bytes. Both came from permuter runs; rule 21 allows odd spellings with a
     comment, rule 25 wants an inline to reproduce a retail inline. Accept them, or keep them
     as asm.
2. **`pref` instructions.** The `EE_PREFETCH(hint, addr)` macro in `include/ee_cache.h` is the
   one non-VU0 asm macro, accepted by the lint check by name; it is provisional under rule 23
   and awaits confirmation. func_0010E690, func_001152D8, func_00115408 and the legacy
   `gfx_w29_h_project_vertices` use it; 15 unmatched functions contain `pref` (see "What is
   left"). The Shadow Tower Abyss project's policy, which this one follows, allows VU0 header
   macros plus three named exceptions (quadword copy, `ei`, DMA wait); this would be a fourth.
   Related and also open: `Vector_Copy` and `Vector_CopyQuadword` keep inline asm in a `.c`
   file (register copy helpers with no VU0 instruction).
3. **Calls retail made without a prototype in scope.** AGENTS.md rule 15: the caller keeps a
   commented file-local declaration when the true prototype's header is not otherwise needed,
   else writes `CALL_UNPROTOTYPED(ret, fn, (params))(args)` (`include/common.h`). It is in use
   throughout (198 calls in 45 files) and still can be overruled, for example in favour of
   always the kept declaration, or a per-callee wrapper macro.
4. **How units are formed from fragments.** So far fragments are merged only on retail-file
   evidence (a shared literal, `static`, local initialiser, jump table or float-constant run;
   a merge that shifts bytes marks a boundary), and gaps without evidence become one new unit
   per gap. The alternative, used elsewhere, is to merge link-order neighbours of one theme and
   accept a merge when the build stays byte-identical. Evidence-only is the current practice;
   confirm or change it before the legacy files are merged in bulk.
5. **The fog debug page, func_001C9680, and the `StageFog` layout.** It matches exactly only as
   `((u8 *)fog)[0xA2]`. In the tree `StageFog` is 0xA0 bytes at `StageControl` + 0x80, so
   `fog + 0xA2` is `StageControl` + 0x122, which is `pad_122[0]`: two bytes past the end of
   `StageFog`, still not a member reachable from the fog pointer. Spelled through
   `stage_control` it is 20 off (retail addresses it from the fog pointer); the func_00117630
   draft reads 0x121 and 0x122 through the fog pointer as well. Options: let `StageFog` run
   past 0xA3 (moving `time_of_day_light`, `unk_121` and the byte into it); a separate record
   for the block from `StageControl` + 0x80 to + 0x124; or leave it as asm.
6. **The permuter.** It has been run on the closest rows: 51 rows record a run (minutes,
   threads and outcome), and about twenty functions were matched with its help. A winner is
   reduced to the smallest ordinary source change that keeps the match before it is committed
   (lint `match_artifacts` rejects its leftovers), and the build's SHA-1 check, not the
   permuter's score, decides. Forms that only work through a construct the rules forbid (an
   empty statement, a cast, a stand-in helper) are recorded in the row and not committed. How
   to set it up for this tree: "Using the permuter" in [MATCHING.md](MATCHING.md).
7. **Committing functions that wait on a still-asm owner of shared data.** A function blocked
   behind an owner (the chains under "What is left") could land earlier if its unit defined
   the shared string or initialiser once as a named object that both use, as
   `map/stage_effect_hooks.c` does for the constants of its still-asm func_00127868. The cost
   is a stand-in named object where the original source had a literal. Not done; open.
8. **An unread `static const` for `.rodata` padding.** In func_001C2448
   (`save/mc_save_load.c`) a never-read `static const s32 unused[4]` with a comment reproduces
   sixteen zero bytes of `.rodata` that retail has between the strings and a jump table. A
   convention awaiting confirmation (or the bytes may be data some other function owns).

Naming and layout conflicts recorded in the notes, each waiting for evidence or a choice:

- `GameWork` byte 0x219 is named `alt_tex_table_active` (a texture-table flag), while
  func_001BA038 and func_001C8EE0 compare it with bit 0 of `ActorInfo` 0x34 like a world
  phase (func_001BA038.md, "A naming conflict").
- `ActorCtrl` +0xD0 keeps the name `on_default_mode`, but func_00120EF0 calls it as a guard
  check with a hit record and the wyvern init stores a hit-range check in it.
- `Actor_SelectBestSlot` takes a `ModelInstance *` but two callbacks pass it a spell
  (func_0017C738.md).
- `MemoryArena.primary_base` (`void *` against `u8 *`) and `ModelInstance.omd_packet_end`
  (Memory_ResetArenas.md).
- The `StageFog` block (decision 5).

## Structural work beyond matching

Matching is not the end. In order:

1. **Merge the legacy fragment files into retail files**, by the evidence above (`tools/unit.py
   merge`), renaming each merged file for what it holds and moving it to the right directory.
   The lint counts that measure this (floors in `config/lint_floors.txt`):
   - `legacy_include` 815: `#include`s of a per-file header under `src/game` (a merged unit
     includes only `include/` headers);
   - `label_files` 661: game `.c` file names with a work-batch label, fragment letter or number;
   - `label_funcs` 950: game function names in `config/symbol_addrs.txt` with a work-batch or
     file label (each needs a real name with evidence, or `func_<ADDR>`);
   - `d_refs` 1,187: references to `D_<ADDR>` data placeholders.
2. **Name the data**: 348 of 1,633 game globals have names (`make progress`, readability).
3. **Remove the per-file headers** under `src/game` (267 left, `game_headers_in_src`) by moving
   each record and prototype to its subsystem header.
4. **Data ownership**: define every data object in the C file that owns it, in retail order
   (rule 10), and the four VU1 microprograms in the ELF's `.DVP.overlay` sections, so that the
   build no longer needs the disc and checks only the SHA-1.

Two tool gaps slow this down: `tools/rename.py` renames functions only, so there is no
supported way to rename a `D_<ADDR>` global (and the `d_refs` floor blocks new `D_`
references in legacy files); and the certainty count table at the top of
[FUNCTION_NAMES.md](FUNCTION_NAMES.md), which `tools/rename.py` rewrites, conflicts on every
rebase (check it against the Functions table after resolving one).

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
   Some drafts share one `.headers.diff`, named after one member of the family:
   func_00121438.headers.diff for the hit-mesh walk family (the collision movers, the floor
   queries and drops, the weapon swing), func_00106230.headers.diff for the model GIF draws,
   func_00109FD8.headers.diff for the strip draws; the row's attempt column links the ones it
   needs.
5. Re-measure before you start: a row's instruction count was measured against the headers of
   its date, so the draft may now be closer or further. Iterate with `make` and
   `tools/match.py diff <unit>`. `match.py diff` reports OK for functions that are still
   `INCLUDE_ASM` and masks `$gp` offsets, so two swapped gp-relative stores look identical
   there: only the build's SHA-1 check decides.
6. When it matches, make it meet [AGENTS.md](../AGENTS.md) (names with evidence through
   `tools/rename.py`, prototypes in the subsystem header, no new casts or `extern`s), run
   `FORMAT_UNCRUSTIFY=1 tools/format.py <files>` on the touched sources (lint's `format`
   check runs the formatter with uncrustify; plain `tools/format.py` drops the blank lines
   uncrustify adds, and lint then reports `format=N`), and run `tools/lint.py`.
7. `make progress` again and compare the matched function list with the copy from step 2:
   nothing may have dropped out. Delete the draft from `near_misses/` and the row from
   [NEAR_MISSES.md](NEAR_MISSES.md) in the same commit.
8. Every commit: the build's SHA-1 check and `tools/lint.py` both pass.
