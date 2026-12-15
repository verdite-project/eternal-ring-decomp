# Compiler notes

What the period toolchain does with this code, as far as it explains how the tree is written.
The build checks every change: the ROM must stay byte-identical, so a spelling that looks odd
may be there because the plain one compiles differently. Each fact in the first two sections
was found by building, and names a function where it shows. Add a fact here only when a build
has shown it (AGENTS.md, rule 31).

## The toolchain

| code | compiler | flags | assembler |
| --- | --- | --- | --- |
| the game (`src/game/`) | ee-gcc 2.9-ee-991111-01 | `-O2 -G 8 -fno-edge-lcm` (`text_log.c`, `pad.c`, `sound.c`: `-O2 -G 8`) | ee-as 2.9 patched to fill delay slots |
| `src/sce/libc`, `libm`, `libgcc` | ee-gcc 2.9-ee-991111-01 | `-O2 -G 0 -fno-builtin` | stock ee-as 2.9 |
| `src/sce/libvu0`, `src/sce/libkernl/sifrpc_ops.c` | ee-gcc 2.9-ee-991111-01 | `-O2 -G 0` | SCE ee-as 2.10 (from ee-gcc 2.96) |
| the rest of `src/sce/` (Sony SDK 1.6.x) | ee-gcc 2.9-ee-990721 | `-O2 -G 0` | ee-as 2.9 patched to fill delay slots |

`tools/compile_c.sh` picks the compiler by path, and links with GNU ld 2.10. The matching build
is the evidence for this table; `tools/compile_c.sh` records why each choice was made.

- **The game's assembler fills branch delay slots.** The bundled ee-as 2.9 never does
  (`tools/compile_c.sh` explains why). Retail game code has 265 `mtc1; b|jal; cvt.s.w`
  sequences (266 with one `jr`), a conversion moved into a delay slot, and no
  `mtc1; cvt.s.w; <branch or jump>; nop`, so the game is assembled with a copy of
  ee-as 2.9 whose last fill test always passes (a one-byte patch, made per checkout in
  `build/ee-as-2.9-fill`), and the ROM matches with it.
- **The game's gcse is the classic partial-redundancy pass: `-fno-edge-lcm`.** This cc1 has
  Cygnus options of its own (`-fedge-lcm`, on by default; `-fedge-lm`, `-fedge-sm`,
  `-flive-range`, `-fsched-interblock`, `-fsched-spec`, `-foptimize-comparisons`; 990721's cc1
  has no `-fedge-lcm`). Retail game code keeps loads and address arithmetic that the default
  edge-based LCM removes: `Actor_FindRoot` (`actor_root.c`) reloads `ctrl->parent` after the
  loop test, `Shockwave_Spawn` (`shockwave_spawn.c`) keeps its free-slot loop exit,
  `func_00150350` (`beam_step.c`) reloads the step timer for the call after the `if`; with the
  default they differ in 4, 44 and 18 instructions. Compiling every matched game function with
  `-fno-edge-lcm` changes only the last three game units before the SDK (`text_log.c`, `pad.c`,
  `sound.c`: 44 of their 76 functions change, `Pad_Update`, `SoundDriver_AddReverb`, ...), which
  keep the default (`config/game_cflags.txt`), and one function whose old spelling only matched
  with edge-based LCM (`gfx_enable_stage_model_groups`, `gfx_ops.c`, now plain `for` loops that
  match either way). gcse itself is on (`-fno-gcse` changes 52 units), strict aliasing is on
  (`-fno-strict-aliasing` changes 92), and so are cse-follow-jumps, rerun-cse-after-loop,
  expensive-optimizations and force-mem (each changes 87 to 170 units). Every function earlier
  matched with a per-unit `-fno-gcse` (`beam_step.c`, `shockwave_spawn.c` and seven more on
  other branches) gives the same code with `-fno-edge-lcm`, and with that default none of them
  needs a line of its own; the same holds for the eight units of the 0x143000-0x150200
  stretch first matched with `-fno-gcse` (`SentinelBeacon_Init`, `Flyer_Update`,
  `Guardian_TurnToTarget`, ...).
- **Include resolution.** `compile_c.sh` passes `-I include`, then every `src/sce/<lib>` in
  alphabetical order, then `src/game`. A quoted include not found next to the including file
  is searched in that order. Before `include/sdk/` existed, a game file's `#include "eeregs.h"`
  found `src/sce/libkernl/eeregs.h`, not the game's own copy in `src/game/` (only
  `vu0_matrix.c` and `model_matrix.c` reached that one, through `"../eeregs.h"`). Include
  everything by its path under `include/` (`"sdk/eeregs.h"`, `"common.h"`).
- **No game unit puts a line number in its object.** No game code uses `__LINE__` or
  `assert`, and reformatting the whole tree (`tools/format.py`) left the ROM unchanged.

## Code generation facts

- **The model loaders share their error formats.** The six load wrappers from
  `Model_LoadTp2File` to `Model_LoadHmdFile` all use the same format for the
  filename. The two OMD paths also use one message at 0x3540E0. Compiling
  the loaders together in `gfx/model_load.c` places the single format at
  0x35B918 and 142 bytes of read-only data at 0x3540B0, including the colour
  initialiser in `Model_AllocPartNodes`. Both animation wrappers and
  `Stage_CheckArrayFile` have their own error strings.
- **Use a byte cursor in the two header-only OMD paths.** In
  `Model_BindSubOmd` and `Model_BindOmdHeaderOnly`, advancing a union cursor
  changes the first slot pointer calculation. Keeping the byte cursor and
  assigning its value to the typed pointers through a storage pointer
  preserves the original code in both functions.

- **Two destinations for the same GIF cursor change allocation.** In
  `GifPrim_DrawTexturedSprite` and `GifPrim_DrawTexturedSpriteContext2`, give the texture and
  palette packets separate `GsAdPair *` locals. That removes 40 of the original 45 differing
  words. Reading the final XYZ word before storing the cursor and writing the unused ST
  component as `0.0f` account for the rest. The triangle and nearest-filter draws use the
  same layout. The quad needs the cursor read after T, which a plain pointer loses.
- **Order the scratchpad read before the vertex read.** Both users of
  `GifPrim_SendVertexPairInline` need the cursor and vertex loads to keep their order.
  In the scheduler dump, the two unqualified reads have equal priority and the vertex
  load wins. With the qualifiers on both pointers the cursor load comes first. To see the
  scheduling decisions on this toolchain, use `-da -fsched-verbose-6` and read the
  `.sched` and `.sched2` files.
- **Graphics calls with an implicit integer result affect the next operation.**
  In `func_0010E690` and `Particle_DrawAll`, the context 2 sprite call needs
  `CALL_UNPROTOTYPED(s32, ...)`. Its void prototype changes two words in each caller.
  `Hud_DrawTexturedSprite` needs the same treatment for `GifDma_SendSprChain` or three words
  differ when toggling the packet index. In `MessageWindow_DrawText` only the final
  `GsState_SetAlpha` call needs it. Using its ordinary prototype changes six words near the
  blink counter.
- **A command slot has a quadword-aligned command buffer.** `scePadPortOpen` clears the
  first quadword and `func_001D6280` increments the first word before submitting a 20-byte
  command. Copying that word to and from a local with `memcpy` lowers to one load and one
  store. The same slot and DMA report records now give the two frame reads and request
  byte in `scePadGetReqState`.
- **The colour conversion interrupt advances one shared counter.** `_doCSC2` queues a final
  1,023 blocks. Keeping that block count in a local sets the order of the address and
  quadword count stores. Only the completion counter in the transfer record needs
  `volatile`. Qualifying all four words changes 21 instructions. The interrupt handler
  `_ch3dmaCSC` gives the same bytes with the typed record.
- **Independent debug fields can matter to delay-slot filling.** Each of the four edit
  entries used by `EnemyDebugMenu_EditBody` points to a separate halfword. With a single
  aggregate the last store is above the call. With those four symbols the store fills
  the call's delay slot.
- **Check the literal pool even after the text agrees.** `Wyvern_Init` needs
  `9.99998e11f` for the sight range and `Hud_DrawStatusGauges` needs `3.9269905f` for
  the gauge angle. `CameraFieldSpell_Update` uses `PI / 18.0f` and a negative zero.
  Using the degree conversion macro or a positive zero changes the linked bytes.
- **Local lifetimes in particle setup affect register choice.** `FanBolt_Update` reads and
  updates the ring flags through a pointer to the union's word member. In
  `MarkSpell_Fly`, setting life, fade and control before the colour chain and reading the
  zero back afterwards keeps the last colour store in place. In `WaveSpell_Gather` both
  arms use the same local for the initial alpha of 32.

- **Match the types of the two primary arena pointers.** In `Memory_ResetArenas`, declaring
  both `primary_base` and `primary_cursor` as `void *` keeps the base store first with no
  lvalue cast. The byte arithmetic belongs to the local `u8 *cursor`. The two pool stores
  refer to distinct small-data symbols, so reversing them can pass an object diff but fail
  the ROM comparison.
- **A comparison constant can also supply a fallback result.** `Script_FindFreeCommandSlot`
  sets the result to 16 before checking the loop index. On exhaustion it sets the error
  flag and returns slot zero. In `func_00166BE8` an unrecognised ID returns the last comparison
  value, 0x64. Assigning 13 to the same local on equality preserves the branch-likely
  instruction. Returning 13 directly changes three words. Both functions have explicit
  returns on every path.
- **The final category test survives as a constant load.** `RingMenu_GetCategory` returns
  category 6 both for 0x7F and for an unknown ID. Returning directly for 0x7F and assigning
  the fallback to the result local retains the 0x7F load. Removing the test changes the
  final sequence from a branch to a conditional move and costs two instructions.
  `RingCharge_Update` and `ring_load_ring_desc` also distinguish that ID.
- **Both spell callbacks take the incoming spell and the hit report.** `Spell_CheckHits`
  passes the controller, spell and scratchpad report to both callbacks. Its guard calls
  fill the report with the spell position, previous position and spell ID. The two guards
  calling `Spell_FindStrongestElement` pass their second argument straight through. Its load
  at 0x70 reaches the attack pointer set by `effect_w29_b_spawn_spell`. The comparisons
  read the first seven powers. The damage helpers pass that same pointer to the target
  initialisers, and the healing spells pass all eight powers to `Spell_CalcHealPower`.
  The attack occupies exactly the space between the ring definition's header and its name.
  All sixteen callback implementations compile with the full signatures. No function cast
  or second declaration is needed.
- **The timing of screen coordinate calculations affects the saved registers.** In
  `MenuText_DrawString`, compute X before the texture coordinates and Y after
  `Texture_SendTexFlush`. The space test can then read `*str` directly. The two GS calls
  use `CALL_UNPROTOTYPED(s32, ...)`. With just `GsState_SetAlpha` prototyped five words
  differ, with just `Texture_SendTexFlush` prototyped four differ, and with both prototyped
  nine differ. The glyph frame table shares its initialiser with `MenuCursor_Draw`.
- **Splitting coordinate calculations can fix the operand order.** In
  `MessageWindow_DrawFrame`, adding the screen origin to the height before adding the
  Y position fixes two instructions. In `PillarSpell_SpawnBeam`, loading the spell position
  into Y, Z and X locals before copying the rotation, then computing X, Y and Z, fixes the
  seven differing instructions in the previous draft.

- **The callee's declared return type moves registers in the caller,** even where the caller
  ignores the result. `model_w46_i_sentinel_beam` (`model_w46_i.c`) matches only while
  `Actor_PlaySfx` is declared to return `s32`; declared `void`, 3 of its 116 instructions
  differ (2 of 123 in `entity_caster_attack_a`, `entity_ai4.c`). `sentry_scout_idle`
  (`collision_ops.c`) calls the same function declared `void` and matches.
  The effect is per call site, so check every caller: `Actor_PlaySfx` returns the value of its
  last call, `sound_ops_a_play_se_3d`; with its one prototype (`s32`, `ActorCtrl *`, in
  `include/game/entity.h`) every caller matches, `map_w37_d_colossus_beam_attack`
  (`map_w37_d.c`) included, which once seemed to need `void`; `void` everywhere changes
  18 units. Many functions change no caller at all: `void` against `s32` for
  `entity_w31_d_queue_step_handler` (137 declarations, no unit changes) and
  `sceDevVu0Reset`/`sceSifInitIopHeap` (`Boot_InitHardware`, `hw_init.c`); `void` against
  `f32` for `entity_w31_d_turn_toward_target` (63 declarations); `s32` against a pointer for
  `entity_w41_b_set_band_step_handler` (44 callers).
- **A caller that needs `s32` from a function that returns nothing called it without a
  prototype** (implicit `int`). `Memory_ZeroWords` (`memory.c`) returns nothing, but
  `core_w28_a_bind_anim_pack_static` and `core_w32_d_reset_stage_and_spells` differ when it is
  declared `void`; `Boot_InitSubsystems` and `Boot_LoadCommonArchive` (`boot_data.c`) likewise
  for `Sound_LoadEffectVoiceBank` and `item_act_h_init_font_data`; `ShopMenu_Run`
  (`load_save_shop.c`) for `Hud_DrawSolidRectangle` (4 of 786 off through its `void` prototype, exact
  through `CALL_UNPROTOTYPED(s32, ...)`, found by trying each `void` callee in turn). Those callers keep a
  file-local `s32` declaration with that reason (AGENTS.md rule 15); where the callee's header
  must be in scope too, the call goes through `CALL_UNPROTOTYPED` (below).
- **Some retail callers call a function with fewer arguments than it takes,** which only works
  without a prototype: `item_act_h_draw_text_fmt_a` takes four `s32`, `save_ops2.c` calls it
  with three, `item_act_d.c` calls `item_act_h_draw_text_fmt_b` with three or four. An
  unprototyped call and a prototyped one also differ in code for
  `entity_ctrl_add_strafe_xz_vel` (float parameters; `map_w48_e_flyer_evade_check`) and
  `entity_set_step_state` (an `s16` parameter; `enemy_act_c_init`), so retail called these
  without a prototype too. They keep an unprototyped file-local declaration with that reason.
- **`CALL_UNPROTOTYPED` loses a tail call; a variadic kept declaration keeps it.** The cast
  through a function pointer turns retail's closing `j` into `jalr` plus an epilogue
  (`item_act_d_draw_page_tabs`, `McSave_DrawPromptBox`). A file-local
  `extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text, ...);` with its
  reason comment on the line above gives the unprototyped call's argument code, keeps the `j`
  and is clang-clean (`status_panel.c`). One reason comment per kept declaration: lint counts
  a declaration whose previous line is not its comment as `extern_in_c`/`proto_conflict`.
- **A `jal` plus epilogue where gcc gives a tail `j`, with no stack frame to spare: take a
  local's address.** gcc drops its sibling calls when the RTL holds an `ADDRESSOF`, which a
  scalar whose address is taken and then only dereferenced leaves until it is resolved back
  into a register. `Particle_UpdateFlyDrop` (`particle_fly_drop.c`) keeps retail's two `jal`
  and 0x10 frame with `Particle **self = &particle;` and one call through `*self`; an unused
  local array also stops the tail calls but gives a 0x20 frame.
- **An explicit `return;` after a call in the last arm of an `if`/`else if` chain can cost
  the tail call.** `Sound_StepBgmSlot` (`sound_bgm_cycle.c`) ends each of its three mode arms
  with `SoundDriver_PlaySequence`; with a `return;` after each call the last arm kept `jal`
  plus the shared epilogue (13 of 91 off), without them all three are `j`.
- **`return result;` inside a `switch` case lets gcc propagate the case value.** In
  `ListMenu_Update` (`status_panel.c`) a case that ends with `return state;` had
  gcc load the case constant into the return register; `break` to one shared `return`
  keeps retail's reload of the variable (6 of 338 off from 40). The rest came from calling
  `item_act_g_play_cancel_sfx` and `Hud_DrawText` through `CALL_UNPROTOTYPED(s32, ...)`, as
  every other caller in that unit does (the `int` return of the unprototyped call moved two
  saved registers, 6 to 4 off), and from storing `cur_x` before `cur_y` in the second arm (4
  to 0).
- **A `u8` local keeps retail's `andi 0xFF` in range tests on a byte field.**
  `StatusPanel_DrawClock` (`status_panel.c`) copies the clock's hour byte into `u8 hour` and
  picks its icon with six independent range tests on it, which gives retail's `andi` ahead of
  the compares.
- **One local reused for several roles can be what puts a value in retail's saved register.**
  `StatusPanel_DrawClock` keeps its time-of-day icon, the pulse level and the day number in one
  local `level`; with a separate `day` local the day count went to an argument register and
  the tail was 121 instructions off, with the shared local 108.
- **One call per `switch` case, not a format pointer and one call after the `switch`.** In
  `StatusPanel_DrawClock` retail's four ordinal cases each load their own string and the day
  into the argument registers and jump to a shared `jal sprintf`: that is gcc cross-jumping
  four identical-tailed calls. A `fmt` local set per case and one call after the `switch`
  compiled 5 instructions shorter; four `sprintf` calls gave retail's length (108 to 55 off).
- **The sense of an `if`/`else` decides which arm falls through.** The clock's second bar
  pulse is `if (phase >= 32) { 64 - phase } else { phase }` while the first is written the
  other way round; written like the first, the second pulse inverted its branch and moved its
  two arms (gcc lays out the then-arm as the fall-through).
- **`(state != k) ? hi : lo` gives `movn`, `(state == k) ? lo : hi` gives `movz`.** The sense
  of the written test decides which conditional move gcc emits for a two-constant select
  (RingMenu_UpdateTrioForge colour picks; `(id != 0x7F) ? id : 0` likewise).
- **A float parameter takes no integer argument slot.** Under this EABI floats go in `$f12`
  upwards whatever their position among the integer parameters, so a wrapper forwards one
  without a single instruction. `entity_motion_op_b890` (`entity_ops3.c`) takes a trailing
  `f32 blend_speed` and passes it on to `entity_act_c_blend_or_play`, where it sits between
  `s16 blend` and `s32 loop`; the wrapper's code is the same with and without that parameter
  (retail never touches `$f12` in it). The same holds for `entity_motion_op_b6b0`, `_b930`
  and `_bae0`. The callers that load a float into `$f12` before calling these wrappers (for
  example `sentry_scout_idle`, `collision_ops.c`: without it 38 of its 40 instructions
  differ) pass the blend speed the wrappers forward; the wrappers take it.
- **An `andi 0xFF` before a call is a `(u8)` cast at the call, not a `u8` parameter of the
  calling function.** `entity_motion_op_b890` zero-extends its `anim_id` before calling
  `entity_act_c_blend_or_play` (which takes `s32`): writing `(u8)anim_id` in the call
  reproduces it; declaring the wrapper's own `anim_id` `u8` instead changes its code.
- **Pointer parameter types do not change the call.** Declaring
  `entity_w31_d_pick_step_handler`'s handler parameters as a function-pointer typedef instead
  of `void *` leaves `collision_ops.c` identical. The 52 `match:` comments that give a missing
  typedef as the reason for a `void *` or `s32` declaration do not describe a matching
  constraint (this one checked); such declarations can take the real types.
- **An unused local array still takes its stack space.** `System_GuardCheckStubA` and
  `System_GuardCheckStubB` (`guard_stubs.c`) only return 1, but retail reserves a 0x80-byte
  frame; the unused `u8 reserved[0x80]` local reproduces it (without it, 1 of 2 instructions
  differs). Its `volatile` is not needed: the plain array matches too.

- **A local declared through a typedef can compile differently from one declared with the
  keyword type.** `TextLog_Flush` (`text_log.c`) matches with `int remaining` (or `signed`) and
  differs in 51 of 113 instructions (register choice and the shape of the `remaining-- != 0`
  loop test) with `s32 remaining`, although `s32` is `typedef int`. Renaming the local, moving
  its declaration or `sptr` do not help. The other locals of the unit took `s32` without a
  change. So a mechanical `int` -> `s32` retype must be checked per unit like any other edit; a
  local that needs the keyword keeps it with a one-line reason.
  The script VM's word fill `Script_FillWords` (`script_vm.c`) is the same loop and matches
  with `signed remaining` (lint counts `int`, not `signed`); as `s32` 5 of 11 differ, as `u32`
  the -1 of the test becomes `lui`/`ori`.
- **A call in tail position of a `void` function becomes a jump after the epilogue; a
  returned call keeps `jal` and the epilogue after it.** `Stalker_MeleeAttack` (`stalker.c`)
  ends in retail with `jal entity_w31_d_pick_step_handler` and then the epilogue: written as
  `if (set_band(...) != NULL) { return; } pick(...);` it matches, as a nested
  `if (set_band(...) == NULL) { pick(...); }` the call becomes `j` (17 of 75 instructions
  differ). `Stalker_Idle` (same unit) keeps `jal` + epilogue only as
  `return entity_w41_b_set_band_step_handler(...)` from a function returning `ActorStepFn`; it
  is passed as a step through `ACTOR_VALUE_STEP` (see the step-handler fact below).
  `DebugMode_Update` (`debug_mode.c`) is the same case and matches as `ActorStepFn` returning
  `entity_w31_d_get_step_handler(ctrl)` (it is only stored in the `void *` field `on_update`);
  as `void` the frame disappears and the call becomes a jump (5 instructions shorter).
  An early `return` at the top does the same for a call inside the last `if`:
  `ModelCombat_TriggerArenaEffects` (`combat_push.c`) matches as `if (anim != 1) { return; }`
  followed by two `if (...) push(...);`; with the body nested in `if (anim == 1) { ... }`, or
  with the last test turned into `if (... != 40) { return; }`, the last call becomes `j` and the
  epilogue is duplicated (12 of 37 differ).
- **Retail inlines some calls into a later function of the same unit,** which places the two
  functions in one unit. `func_0012FC38` (`entity_ops5.c`) carries the body of
  `entity_try_apply`, the function before it, with its two separate `return 0` paths: a call to
  `entity_try_apply` or the body written out (with or without a result variable) leaves 8 of 24
  instructions different; a `static inline entity_try_applyInline` that both use matches both.
- **An argument expression read into a local first can change the register choice.**
  `Actor_PlaySfxRange` (`actor_sfx.c`) matches only with the packed sound parameter computed
  into `param` before the call; written inline as the argument, two pseudos swap registers
  (4 of 20 instructions differ).
- **A float literal needs only its shortest exact decimal.** gcc writes the constant into a
  `li.s` and the assembler parses that decimal back without loss: for each of the 50 distinct
  `.lit4` values game C uses, the shortest decimal that rounds to the retail word gives that
  word (`model_w46_i_sentinel_beam`, `model_w46_i.c`, adds `0.016666668f`). A constant
  expression is folded in single precision first: `1.0f / 3.0f` and `0.33333334f` both give
  0x3EAAAAAB, but `180.0f / PI` gives 0x42652EE0, one bit below the 0x42652EE1 of the typed-out
  `57.29578f` that retail uses (`RAD_TO_DEG` in `common.h`). When a quotient does not
  reproduce the word, write the decimal.
- **A literal used several times in one function is loaded once.** gcc keeps the constant in
  a register, so there is one load site and one `.lit4` word, as for a read of an extern
  `f32`. `model_behav_sentinel_idle` (`model_behav4.c`) uses `TWO_PI` three times and
  `HALF_PI` and `-HALF_PI` twice each; its `.lit4` piece is five words, as in retail.

- **A caller loads its arguments in the prototype's parameter order.** With float and integer
  parameters mixed, the order of the parameters does not change the callee (floats go to `$f12`
  upwards, integers to `$4` upwards wherever they stand) but it changes every caller: the
  argument loads come out in declaration order. `entity_lerp_actor_yaw` is
  `(ctrl, f32 base_yaw, f32 delta_yaw, s32 elapsed, s32 duration)`: `Guardian_TurnToTarget`
  matches only with it (with `elapsed, duration` first, the `lh` of the timer moves ahead of
  the `lwc1` of the base yaw: 2 instructions differ), and the definition and the five other
  callers stay identical with the arguments reordered.
- **No anonymous unions or structs in C.** ee-gcc 2.9 rejects them ("unnamed struct/union that
  defines no instances"); every union member needs a name.
- **An access through a union schedules differently from the same access through a struct.**
  With the per-kind work areas of `ActorCtrl` modelled as a union inside the record
  (`ctrl->work.aim.x`), 11 units differ, e.g. `sentry_scout_update` (`collision_ops2.c`): the
  union is treated as aliasing everything. Reaching a record placed at the area,
  `((T *)&ctrl->work)->x`, still changes `map_w46_f_patrol_swoop` (`map_w46_f.c`, two registers
  swap), as does `((T *)((u8 *)ctrl + 8))->x`. A cast of the record pointer itself to a record
  whose members sit at the same offsets, `((T *)ctrl)->x` (`ACTOR_WORK` in `actor.h`),
  compiles exactly like the per-file views did.
  The same holds for a union inside an overlay record: `Orb_Init` (`orb_init.c`) stores NULL to
  the word at 0x2C of its controller; through `ActorWorkSpawn`'s old `union { s32 spawn_slot;
  BoneFxHandle *linked; } sub` the store moves ahead of the handler stores (18 of 35 differ),
  through a plain `BoneFxHandle *linked` member of its own record (`ActorWorkLinkedFx`) it
  matches. Give each kind its own record instead of a union member.
  Script operands too: `Script_SetFogColor` (`script_fog_color.c`) reads its three float
  operands through `ScriptValue.as_f32` with 37 of 97 differing (each reload waits for the u64
  clear-colour store before it); read as plain `f32` through `ScriptCmdFloats` it matches.
- **An int member and a float member are not interchangeable, even for `= 0`.**
  `map_w49_e_winged_init` (`map_w49_e.c`) stores 0 to the word at 0x84 of its controller; with
  that member typed `f32` the store moves. In `map_w31_j_sentry_init` the same change (`vel_x`,
  `vel_z`) gives the same code, so check each unit.
- **Signedness follows the load:** `collision_w47_h_all_parts_clear` loads the halfword at 0x6A
  of `ActorCtrl` with `lh`, so it is `s16`.
- **Only declared sizes of 8 bytes or less change addressing under `-G 8`.** `extern ActorCtrl
  active_actor_slots[0x40]` (0x6000 bytes) assembles to the same code as the incomplete
  `extern u8 active_actor_slots[]` it replaced; the ROM
  matches.
- **Removing a cast that C would apply anyway changes nothing:** a `void *` member read as the
  initialiser of a typed pointer, the right side of `=`, an operand of `==`, or a prototyped
  argument compiles the same with and without `(ActorCtrl *)` (`enemy_act_c3.c`).

- **Record alignment decides how a whole record is copied.** `*spell = *preset` on the 0xA0-byte
  `Spell` is a run of `ld`/`sd` pairs in retail (`InvisibleSpell_Init`,
  `player_w31_e.c`): the record is 8-byte aligned. With 4-byte alignment ee-gcc tests the
  addresses and copies with `ldl`/`ldr`.
- **Take the spell table into a local before indexing it.** Direct
  `&spell_def_table[index]` with a typed pointer swaps the address operands
  in `core_w32_d_reset_stage_and_spells`. The previous macro used a byte
  pointer and shifted by six. `Spell_GetParamsInline` instead takes the
  typed base into a local before returning `&table[index]`. The 110 words
  of the reset routine and the other five caller units retain retail order.
- **A pointer to an embedded record keeps its own base.** `script_op_set_fog_range`
  (`save_menu.c`) takes `&stage_control->settings` (0x80) and stores at 0x48/0x4C from it; storing
  through the outer record (0xC8/0xCC) drops retail's `addu ...,128`. So `StageSettings` is a record
  of its own inside `StageControl`.
- **A byte load means a byte member (or a byte view of a wider one).**
  `ui_menu_effect_check_target_flag80` (`ui_menu3.c`) loads 0x1E4 of the actor data with `lbu`
  where others read the halfword; reading the `u16` member gives `lhu`
  (`ACTOR_STATUS_RESIST_LOW` in `actor.h` reads the low byte).
  The reverse does not hold: when only the low byte of a word member is used, gcc narrows the
  load itself. `func_001597D0` (`particle_flags.c`) does `flags &= fade_start | ~1` with a `u8`
  `flags` and an `s32` `fade_start`; it compiles to retail's `lbu` of the word, `or` with -2 and
  `and`. A `(u8)` cast on the word instead folds the mask to `ori 0xFE` (8 of 10 differ).
- **A narrower parameter type in a prototype changes nothing when every argument already fits.**
  `map_w35_i_set_track_mode` takes an `s8`; its caller in `effect_ops6.c` had it as `s32` and
  compiles the same with the `s8` prototype (eleven such functions, e.g.
  `entity_w30_e_spawn_aimed_spell_at_offset` with `u16`). Where an argument is a computed
  value it does change: `effect_w29_b_spawn_spell` with an `s16` id moves code in
  `script_op_spawn_effect` (`save_menu7.c`). Build each caller before choosing.
- **A second counter in a loop is its own variable when retail keeps it in its own register.**
  `Wyvern_AimBodyChain` (`wyvern_chain_aim.c`) walks seven points with `i` and bones
  12-18; retail holds the bone index in a register of its own (`addiu $21,$0,0xC`, `+1` per
  pass). Writing `12 + i` folds it away (22 of 88 differ); `for (i = 0, bone = 12; ...;
  i++, bone++)` matches, while `bone++` at the end of the body instead of in the `for` moves
  the register allocation (20 differ).
- **The order of independent stores in a block decides their schedule, not only their slots.**
  After the take-off in `GuardianLeaper_SpinJump` (`map_w35_j.c`) only one of 24 orders of
  `step_state++`, the spin speed, `step_timer = 0` and the byte hit flag matches (6 others
  are 2 off); `Leaper_HopAside` (`leaper_jump.c`) stores the phase back before the timer.
  When the diff is a handful of swapped stores, generate the orders and build them all.
  A run of stores of one value (a constant, or one computed shade) before a call comes out
  with the last source store first and the rest in source order: retail's `[3], [2], [1], [0]`
  is written `[2], [1], [0], [3]` (`McSave_DrawAccessIcon`, `status_panel.c`, where the
  colour, depth and texture coordinate runs all follow this; the coordinate arrays matched
  only with the texture coordinates written before them).
- **A float literal one bit off shows only in the literal pool.** The code of
  `McSave_DrawAccessIcon` was OK while the build failed with `.lit4 ... bytes NO`: retail's
  pi multiples (2 pi, 5/4 pi, pi/4) are one bit below the nearest float of the usual
  decimals. Write the shortest decimal that gives retail's bits (`6.283185f`, `3.9269905f`,
  `0.7853981f`), checked by packing it back to a float.
- **An unwrapped angle needs its own local.** `Leaper_HopAside` wraps the target yaw with
  `yaw - (f32)(s32)(yaw / TWO_PI) * TWO_PI - PI`; reusing one variable for the raw and the
  wrapped value moves the temporaries into `$f20` (14 differ), a separate `angle` local
  matches.
- **A `u16` local compared with constants gives `sltiu`, an `s32` local `slti`.**
  `Drake_BreathAttack` (`drake_breath.c`) reads the bone frame timer (`lhu` either way) into an
  `s32`; the `u16` local was 3 of 135 off.
- **Branch sense and `beq` operand order follow the source.** `Ambusher_OrbitTarget`
  (`ambusher_orbit.c`) matches with `if (rand >= 51) { +1 } else { -1 }` (the `< 51` form
  flips `bnez`/`beqz` and swaps the blocks) and with `(s32)tuning == ctrl->step_timer` (the
  timer on the left swaps the `beq` registers).
- **A float argument a function only forwards stays in `$f12` and still belongs in the
  prototype.** `entity_alloc_voice` (`entity_ops4.c`) takes a fifth `f32 range` it passes on to
  `sound_ops_a_play_se_3d_loop`; the body never touches `$f12`, so from the callee it looks
  like four parameters. The five-parameter prototype settles the conflict for all callers.
- **A constant argument read from a local can be loaded ahead of the arguments before it.**
  `Texture_UploadStagePage` (`page_upload.c`) calls `sceGsSetDefLoadImage` twice; in the
  second call retail loads the VRAM address (`$5`) before the packet pointer (`$4`). With the
  literal `0x3C40` in the call the two swap (2 of 70 differ); with `s32 clut_vram = 0x3C40;`
  declared at the top and passed, it matches. The first call's order is the same either way
  (its address may be a literal or a local too).
- **A clamp written as `MIN`/`MAX` (the macro, expression repeated) is what retail compiled.**
  `Stalker_KeepDistance` (`stalker_spacing.c`) ends both arms of an `if` with a clamp, and
  retail merges their tails (one `bc1fl` + `mov.s`, one store). `speed = MAX(speed - 0.02f,
  -3.0f)` on the member matches; the same through a local with a ternary differs in 26 of 49
  instructions, and through a local with `if (!(x > -3.0f)) x = -3.0f;` in 9 (registers).
  `MIN` and `MAX` are in `common.h`.
- **A temporary used in only one basic block is allocated by local-alloc, which ties it to the
  first operand of the expression that sets it; a temporary shared across blocks is not tied.**
  The particle colour fade (`Particle_UpdateToss`, `particle_toss.c`) adds the colour step to
  each channel and clamps it at 255 (`if (!(sum < 255.0f)) clamped = 255.0f; else clamped =
  sum;`). With one `value` variable for every channel of both branches, each `add.s` loads the
  colour into `$f1` and the step into `$f0` (retail: colour `$f0`, step `$f1`) and the clamp
  result moves to `$f2`; with a variable of its own per channel (`sum_r`, `sum_g`, `sum_b`,
  `dif_r`, ...) it matches. Only the last channel, whose clamp tail is shared by both
  branches, keeps a common variable (`value`); 19 of 149 instructions differ otherwise.
- **Step handlers are `void`; the few that return their last call's value only look that way.**
  The two callers of `ActorCtrl.step_fn` (`entity_set_step_handler`, passing the controller and
  its model instance, and `entity_w43_j_run_step_and_check_changed`, passing the controller)
  never read `$v0` after the `jalr`. A `void` function ends with a jump to its last callee;
  `map_w39_g_idle_step` and `Stalker_Idle` keep the `jal`, the move of `$v0` and the epilogue,
  so they are written returning that call's value (`s32` and `ActorStepFn`) and passed through
  `ACTOR_VALUE_STEP` (`actor.h`). Written `void`, `map_w39_g_idle_step` differs in 41 of 63.
- **The spell step table returns a value.** Called through `void (*)(Spell *)`,
  `effect_spell_state_funcs[0](spell)` in `BoltStormSpell_Update` (`bolt_storm_spell.c`) loads
  the pointer into `$3` and jumps through it; retail uses `$2` (3 differ). Declared as
  `SpellMoveFn` (`s32 (*)(Spell *)`, the move steps' result) it matches, and no other unit
  moved (gate). It is a different kind of table from the per-kind state tables: those
  (`SpellStateFunc`, `void (*)(Spell *)`, the 21 legacy per-file copies now one type) are called
  as `table[spell->state](spell)` and their functions match as `void`, while the four entries of
  the move table (`menu_spell_move_3d`, `_ground`, `_gravity` and a no-op) return the move's
  outcome. `ui_w32_h_spell_fly` (`ui_w32_h2.c`), which drops that result, matches through either
  type.
- **A prototype order every caller agrees with is the real one.** `entity_act_c_try_play_anim`
  and `entity_act_c_step_blend_and_play` take the `f32` blend speed before the `s32` loop flag:
  with that order all callers match, while with the old int-first order four units
  (`entity_w37_e.c`, `entity_w46_b5.c`, `entity_w46_b6.c`, `model_ops2.c`) were two
  instructions off. Callers that seemed to need the other order were calling with the
  arguments swapped. Likewise `entity_turn_toward_pos` returns the `f32` of
  `entity_act_h_ease_angle_toward` (its callers read `$f0`), and `entity_set_step_state` takes an
  `s32` wait limit (no caller changes).
- **The callee cannot show the order of its mixed int and float parameters; the callers' argument
  scheduling can.** Ints go to `$4`-`$11` and floats to `$f12`-`$f19` each in their own order,
  so `debug_adjust_f32` compiles the same with the `s32 wrap` before or after the `f32 step`.
  `ActorDebug_PlaceAtCamera` (`actor_debug_place.c`) loads `$f12` before `$8` only with the
  step first (otherwise 4 of 169 differ, a swapped delay slot in two calls); the other caller
  matches either way. The callee's own register allocation can show it too:
  `Actor_AimBoneAtTarget` (`actor_aim_bone.c`) gives `bone_idx` and `rates` retail's saved
  registers only with `f32 height` declared before `f32 *rates` (4 of 33 differ otherwise; the
  parameter order decides the tie between two equally used pseudos). It also moves the entry
  copies of the parameters: `Actor_AdvanceAnim` (`anim_play.c`) spills its `frame_step` to the
  stack after the anim bank only with `f32 blend` declared before `s32 frame_step` (4 of 191
  differ otherwise); its two callers in `entity_act_c.c` compile the same either way.
  `func_00115408` takes its `f32 amplitude` before the `s32 period` (unlike `func_001152D8`):
  `func_00126CA0` (`stage_motion_hooks.c`) loads `$f12` ahead of the packet and leaves the limit
  for the delay slot only in that order (2 of 104 differ otherwise, in one of its two identical
  calls); the four other calls in three units match either way.
- **A float argument of a call made without a prototype goes over as a double, and
  `CALL_UNPROTOTYPED` with an `f64` parameter gives the same code.** `Actor_AdvanceAnim` passes
  the blend factor to `ModelAnim_BlendHermite` through the float-to-double conversion;
  `CALL_UNPROTOTYPED(void, ModelAnim_BlendHermite, (f32 *, f32 *, f32 *, f32 *, f32 *, f64))`
  matches and is clang-clean, where an empty `()` parameter list gets two clang warnings.

- **Identical stores at the end of both arms of an `if` are merged by cross-jumping, so retail
  shows them once after the join.** `Particle_UpdateFlyDir` (`particle_fly_fade.c`) subtracts
  the motion from the three position members in each arm and retail stores them once, after the
  arms meet; written that way it matches, while x/y/z locals set in the arms and stored after the
  join allocate other registers (34 of 134 differ). `Particle_CycleModelParts`
  (`particle_part_cycle.c`) is the same: `if (last != part) { last = part; } else { ...; last =
  part; }` matches, `if (last == part) { ... } last = part;` does not (9 of 55 differ).
- **A `do { ... } while (0)` macro wrapper is not free.** `StatusPanel_DrawStatBadge`
  (`status_panel.c`) ends with the GS transfer wait; written through `GS_WAIT_TRANSFER_IDLE()`
  (`gfx.h`, the same `while` inside `do { } while (0)`) three stores of the texture coordinates
  before the draw call move (3 of 84 instructions differ), written out as the bare `while` it
  matches. `UiBorder_DrawVLine` and the other sprite draws of the unit match with the macro.
- **A missing return can hide a delay-slot difference.** A historical
  value-returning version of the patrol boss charge step reproduced the
  code but fell off the end. Its caller ignores the result. The
  [compiler trace](near_misses/func_0013D088.md#linked-comparison)
  showed that the integer result register was live at the exit.
  The simple void version puts the load of four into the branch
  delay slot, leaving the function one word short. Sharing the restart
  test between the band-zero and animation-complete paths restores the
  full length and every jump table entry. Only the branch destination
  and the instruction in its delay slot differ.
- **A clamp written as one nested conditional gives `bc1tl` into a shared store; the
  `if`/`else if` form gives `bc1f` and a `b`.** `Flyer_Circle` (`flyer_circle.c`)
  matches with a file-local `CLAMP(x, lo, hi)` (`x < lo ? lo : hi < x ? hi : x`) and with
  `rate = (limit <= v) ? v : (v <= -limit) ? v : (v < 0.0f) ? -limit : limit;` for the
  keep-a-minimum-turn case. `PartSpin_Step` (`part_spin.c`) matches only as
  `v = MAX(v + inc, cap);` with no local (a local, or `if`, inverts the branch).
- **`cur = m; m = c ? cur + a : cur - a;` loads the member once into the branch delay slot
  and stores once after the join.** `Flyer_Circle`: `+=`/`-=` in each arm loads in each
  arm (50 of 248 differ).
- **The same expression passed as two arguments is computed once into the first argument
  register and copied with `mov.s`.** `Stalker_ChaseTarget` (`stalker_chase.c`) passes
  `D_0035BBEC * PI / 180.0f` twice to `entity_act_h_rand_signed_range_f32`; a local
  computes into a temporary first.
- **A loop bound written as `sizeof` compares unsigned (`sltiu`).** `Actor_ResetAnimPose`
  (`anim_reset.c`) clears the eight channel anims with the counter of the bone loop; retail
  tests it with `sltiu` while the bone loop uses `slt`. `(u32)i < sizeof(actor->channel_anims)`
  matches; `i < 8` gives `slti`, and a separate `u32` counter takes other registers (19 of 43
  differ).
- **A quadword copy of an `f32[4]` is a 128-bit integer assignment.** The same function copies
  a keyframe's position, rotation and scale into the bone with `lq`/`sq`: `VEC4_COPY`
  (`common.h`, through `Uint128`) gives that; the same assignment through `Vec4` gives `ld`/`sd`
  pairs.
- **A function of another unit can be inlined in retail.** `Actor_WorldToLocalPos`
  (`actor_local_point.c`) carries the body of `entity_actor_world_to_local_delta`
  (`entity_ctrl2.c`): with the call, or the body written out, the matrix address stays in a
  saved register (35 of 36 differ); with the body as a `static inline` it matches.
  An inlined body also keeps its constants apart: `Actor_CalcTargetBand` (`target_range.c`)
  takes the absolute height difference through `entity_ctrl_abs_height_diff_ref`
  (`entity_ctrl3.c`) inlined, and its `fabs` then compares with the literal double zero while
  the later `fabs` of the yaw difference materialises its own zero; with both `fabs` written in
  the function, gcse shares one zero register for the two (3 instructions differ).
- **`ldl`/`ldr` + `sdl`/`sdr` row copies are a struct assignment of a 4-aligned record.**
  `Light_SetBrightnessMode` (`light_brightness.c`) copies three 16-byte rows into
  `entity_color_matrix` that way: `ColorRow` (`f32 v[4]`) rows assigned one by one through a
  `ColorMatrix` union member match; one 0x30-byte struct assigned at once keeps one address
  register where retail rematerialises it after the first row, and `memcpy` of the arrays gives
  `ld`/`sd`. In the same function a `u64 *` local set from a global before the
  `__fixunssfdi` calls is what keeps the global's `%hi` and address in two saved registers
  (frame 0x90); written as direct stores the frame is 0x70. Cases that share a tail are laid out
  as written when the shared statements sit under a label in the last case and the earlier cases
  `goto` it.
- **The colour-step statements of an init callback are part of the store-order search.**
  `Particle_InitGrowTumble` (`particle_tumble.c`) matches only with its three colour-step
  divides between the growth store and the scale stores (all 5,040 orders of the other stores
  with the steps last stay 9 of 46 off); `Particle_InitFlyGrowFlipPitch` (`particle_fly_grow.c`)
  only with `rot[0] = -rot[0]` written right after the pitch index is taken from it.

- **A loop that retail runs again from the top with its constants rebuilt is a `goto`.**
  `Particle_UpdateArcBolt` (`particle_arc_bolt.c`) draws one more segment chain when a random
  roll passes; as `do { ... } while (...)` gcc hoists the loop's float constants into saved
  registers (a bigger frame, every use off), as a label at the top and `goto again;` it matches.
- **A loop over the slots that retail runs as a plain `for` can look like a hand-built label
  loop.** The memory card slot-list reader func_001C2448 (`mc_save_load.c`) matches as
  `for (slot = 0; slot < 8; slot++)` with `continue` for the skipped slots; written as a label
  and `if (++slot < 8) goto top;` gcc hands the title and the offset of the read block the
  other two saved registers (13 instructions off). The permuter found it by wrapping the loop in
  a block; the `for` gives the same code. One poll block that retail reaches
  from three step cases is three identical source copies merged by cross-jumping; written once
  and jumped to, cse loses the base address and the -1 constant along each path.
- **An RGBAQ built from `u32` colour words through `cvt.s.w` reads them as `s32`.** The fog
  debug page DebugPage_TuneFog (`debug_pages.c`) converts each word with `cvt.s.w` and
  `__fixunssfdi`: `(u64)(f32)(s32)fog->fog_red`; without the `(s32)` gcc adds the unsigned
  fix-up branch. Retail reads the cull step count relative to the fog pointer. Moving the
  last four bytes before `StageSettings.bgm_mode` into `StageSettings` gives that access as
  `fog->cull_distance_steps`. The stage draw draft uses the same base for this byte and the
  preceding flag. The time-of-day light read and stage update keep their original code.
- **`match.py diff` cannot see the operand order of two `$gp` loads.** `EnemyDebugMenu_RunMainPage`
  (`debug_menu_main.c`) showed OK in the diff with `pad_debug_buttons_pressed & held`; the gate
  failed on the two `lw` offsets, `held & pressed` passes. Gate every function that reads two
  small-data globals before calling it matched.
- **A call that retail made with no prototype in scope compiles as returning `int` even when
  its value is dropped.** Giving `Memory_ZeroWords` one `void` prototype left three units
  (`core_w28_a.c`, `core_w32_d.c`, `shockwave_spawn.c`) unplaced; their calls go through
  `CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))` and the other callers use the
  prototype.
- **Two `switch` cases that end in the same call and `return` are cross-jumped.**
  `Wyvern_FlyToGoalAndLand` (`wyvern_return.c`) queues the combo step from case 5 and case 6;
  retail jumps from case 5 into case 6's copy. Written out in full in both cases it matches.
  A store that retail makes after an `if` whose branch only sets a flag is outside the `if`
  (`work->track_target = 0;` there).
- **The free-slot search of a pool is a `for` with the busy test inside.** `Particle_Spawn`
  (`particle_spawn.c`): `for (i = 0; i < 0x200; i++) { if (p->active == 0) break; p++; wrap; }`
  then `if (i >= 0x200) return NULL;` gives retail's rotated loop with the `bnel` re-test;
  `while (p->active != 0)` with the counter test inside is 81 of 87 off, and the same loop
  with the spawn inside `if (i < 0x200) { ... } return NULL;` is further off than the early
  return. The three stores of kind, index and model then go in the order active, type, model.
- **A float constant that retail keeps in the unit's `.lit4` is a literal, not a named
  extern.** `SkySpell_Init` (`sky_spell_init.c`) pitches the spell down by -PI/2; with the value
  read from a declared `f32 D_0035A9C0`, reorg filled the `beqz` delay slot with that load and
  the timer constant moved (2 of 47 differ); written `-PI / 2` it matches. `unit.py funcs` lists
  the `.lit4` pieces a function owns.
- **A store-order search settles most spawn-parameter blocks; the source order is often the
  reverse of retail's.** `BurstSpell_Update` (`burst_spell.c`) stores life, fade, ctrl and the
  three scale components; one order of 720 matches (`life; fade; ctrl; scale[2]; scale[1];
  scale[0];` against retail's life, ctrl, scale[0], fade, scale[2], scale[1]). The same held for
  `HealOrbSpell_Sparkle`, `TargetBoltSpell_Fly`, `TargetSpell_SpawnBolts` and
  `BurstSpell_SpawnSprites`.
- **One byte of `ParticleParams.ctrl` goes through `PARTICLE_CTRL_BYTE` (`particle.h`).** The
  spawners that set a flag in byte 2 (`lbu 2($n)` / `ori` / `sb 2($n)` with `$n` = params +
  0x1C) match with `PARTICLE_CTRL_BYTE(&effect_particle_params, 2) |= 0x10;`, a member of a
  byte record reached through `&params.ctrl`; a plain `u8 *` cast folds the offset to 0x1E,
  and a `volatile` view keeps the base but schedules the read-modify-write in place
  (`SkySpell_Fall`, 7 of 119 differ). `player_w40_d_emit_beam_hit` clears byte 3 the same way.
- **`(void)&local;` silences clang's sometimes-uninitialized warning without changing the code.**
  `BurstSpell_Update` leaves its alpha unset when the timer is past 32, as retail does; the
  one-field struct wrapper (`struct { f32 value; } alpha;`) moved it through `mfc1`/`mtc1`
  (69 of 120 differ), taking its address in a void expression compiles to nothing.
- **A counting-up `for` whose counter the body never reads is reversed by gcc.**
  `BurstSpell_SpawnSprites` and `HealSpell_SpawnSprites` run `for (i = 0; i < 16; i++)` as a
  down-counter with `bgez`; the reversed counter is allocated after the hoisted `% 640`
  divisor, which a hand-written `do { } while (--i >= 0)` does not reproduce (10 differ).
- **A void wrapper retail called as an int function moves a later temporary off `$2`.**
  `SkySpell_Dissipate` (`sky_spell.c`) tests `spell->timer & 3` in `$3` after
  `menu_spell_clear_extra(spell)`; with the void prototype gcc picks `$2` (3 of 174 differ).
  The call is written `CALL_UNPROTOTYPED(s32, menu_spell_clear_extra, (Spell *))(spell)`; the
  wrapper stays void (it also matches as `s32` with no `return`, which lint refuses).
- **A dropped `rand() % N` is assigned to a local that is never read.** `WaveSpell_Strike`
  (`wave_spell.c`) starts with `addiu $3, 0xA; beql $3, $0; break 7` and no `div`: gcc deletes
  the dead division but keeps its divide-by-zero trap. As an expression statement (even with a
  `(void)` cast) both go. The local takes a `(void)unused;` so clang does not warn.
- **A double constant that is not a float value may still come from a float.**
  `0x4002D97C88000000` in `WaveSpell_Strike` is `(f64)3.1415927f * 0.75`, not 3pi/4: write the
  exact widened value (`2.356194555759429931640625`); the gate compares the unit's `.rodata`.
- **A chained assignment of one constant to fields of different widths shares one register.**
  `WaveSpell_Init` (`wave_spell_init.c`) stores the same `$2 = 1` with `sb` to `active_flag`
  and `sw` to `timer` and `max_timer`: `spell->active_flag = spell->max_timer = spell->timer =
  1;`. Separate statements (or a chain without the byte) load the 1 twice.
- **The same chain store written in both branches beats one conditional value.**
  `VortexSpell_Shrink` (`vortex_spell.c`) sets the orb colour from the timer; with a local
  `level = cond ? a : b` and one chain store, the three stores interleave with the next call's
  argument moves (4 differ); `if (cond) { c[0] = c[1] = c[2] = a; } else { c[0] = ... = b; }`
  matches.
- **A call nested inside an expression lets gcc compute the left operand first.**
  `func_00198F08` (`scale = grow * 4.0f * (sinf(rot[2]) * 0.4f + 1.0f)`) computes `grow * 4`
  before `jal sinf` into a saved FP register (retail saves `$f29`); taking `sinf` into a local
  first saves one FP register less and shifts the whole frame.
- **Loads above a store need different types (strict aliasing).** `effect_w29_b_spawn_spell`'s
  4th argument, read from `Spell` +0x70 while `effect_particle_params.life` is stored, loads
  before the store as `spell->attack` (an `ActorAttack *`, as in `MissileSpell_Launch`). The
  former integer field left the load after the store.
- **A store into a record member is not taken to alias a global scalar.** After
  `gif_packet_bufs[gif_packet_index]->words[0] = n;` gcc keeps the index and the buffer pointer
  it already loaded (alias.c treats a varying-address store into a struct as unable to hit a
  fixed-address scalar); retail `MenuParticle_DrawAll` (`ui/menu_particle_draw.c`) reads
  `gif_packet_index` again after the store. The same store made through a plain `u32 *` local
  (`tag_word = buf->words; *tag_word = n;`) reloads it, and with that the register allocation
  and loop hoisting of the whole function fall into place.
- **Two `== 0` tests of neighbouring record fields can become one wide load.** In
  `RingSelectBar_Draw` (`ui/ring_select_bar.c`) retail loads the 64-bit word at `game_work_state`
  +0x268 and masks it with `0xFFFF00000000` to test the bytes at +0x26C and +0x26D. That needs no
  64-bit view: `game_work_state.ring_menu_open_timer == 0 && game_work_state.menu_request == 0` gives the
  same load and mask (fold merges the two field comparisons into one masked load in the widest
  mode the record's alignment allows). A masked `ld`/`lw` test over several fields is the first
  sign of this.
- **A bit-field can keep a byte self-store.** `HoverOrbSpell_EmitSpirals` re-stores the top
  byte of a particle's `ctrl` (`lbu` + `sb` of the same value); `p[3] = p[3]`, `|= 0` and
  `&= 0xFF` on a `u8` are all folded away. Through `PARTICLE_CTRL_BITS(params)->top` (an 8-bit
  bit-field over `ctrl`, `include/particle.h`) the load and store stay. Clearing that byte
  through the bit-field also schedules differently from a plain byte store; the bit-field form
  matched `Spell_EmitScaledBeam` (`beam_hit.c`).
- **Reusing the timing locals across two spawns changes allocation.** In
  `HoverOrbSpell_EmitSpirals` the second spawn clears the control word, reads its
  mode byte, writes the lifetime and then writes the mode. With the accesses in
  that order and literal timing arguments, the lifetime and mode occupy opposite
  registers in four instructions. Sharing `lifetime` and `scale_delay` between
  the two spawns reproduces all 188 instructions. The type 0x2A initializer
  converts the target scale into a step over the remaining frames.
- **A union member can change how other stores are scheduled.** The general,
  sprite and spiral particle parameters occupy the same 32 bytes. Using the
  sprite member directly changed all eight sprite units that used the old
  parameter cast. Access through the member's address in `PARTICLE_SPAWN_PARAMS`
  preserved their code and allowed the casts to be removed.
- **A unit's local-initialiser rodata can break the link order.** `TrackSpell_EmitOrbitSparks` builds an
  `s32[4]` local from a table in `.rodata` that retail places before an earlier unit's strings;
  as an initialiser in `target_hit.c` the carve fails with "units are in different orders in
  different sections". An `extern` of a 4-aligned record (`EffectIntQuad kinds = D_00355D60;`)
  gives the same `ldl`/`ldr` copy without owning the rodata; otherwise leave the function in the
  asm gap.
- **A quotient computed into a local after other stores keeps retail's order.**
  `Spell_EmitWaveSpark` (`ring_wave_burst.c`) divides the elapsed time by 6 for `life`; written
  inline in the store it is scheduled before the position updates, as `life = elapsed / 6;`
  after them it matches.
- **A double operation passes a short constant in an integer register.** Doubles go through
  the soft-float helpers (`fptodp`, `dpsub`, `dptofp`); `TargetSnareSpell_SpawnSpark`
  (`target_snare_spell_strike_fx.c`) builds 768.0 as `ori 0x8110` + `dsll32 15` with no
  `.rodata` entry. Written `spell->pos[1] - 768.0` it matches; the value must be exact (784.0
  gives a different `ori`), and a float literal drops the helper calls.
- **A vector built from a runtime value and copied into place is an initialised
  `sceVu0FVECTOR`, not a `Vec4`.** The ring spell spawners build their rotation
  `{0, spell->rot[1], 0, 1}` in the next local's stack slot and copy it into place with two
  `ld`/`sd` pairs. `sceVu0FVECTOR rot = { 0.0f, spell->rot[1], 0.0f, 1.0f };` (a 16-byte aligned
  `f32[4]`, which gcc gives a TImode register and builds in a temporary) matches
  `func_001A3608` (`pillar_spell_fx.c`) and `func_001A3FC8` (`vortex_spell_charge_fx.c`); the same
  initialiser on a `Vec4` builds and copies the same way but swaps `$f0`/`$f1` and five integer
  registers (17 of 54 differ), as do element assignments to a `Vec4` temporary (13), a `Vec4`
  compound literal (17) or a plain `f32[4]` (60). When retail builds the vector after a
  `memset` of an earlier local, the declaration sits in an inner block after the `memset`
  (`func_001A3DD8`, `drop_spell_emerge_fx.c`; as a top-level declaration 52 of 56 differ).
- **A `memset` of 8 bytes through the prototype is expanded inline** (one `sd $0`, no call).
  Retail calls it in `Stage_PushOverlayQueue` (`overlay_queue.c`, `s8 old[8]`), so that call is
  written `CALL_UNPROTOTYPED`; a larger array or a short count still expands inline.
- **`MemoryArena.primary_base` is a `void *`, which gcc keeps in a different alias set from `u8 *`.**
  After `memory_arena->primary_base = Model_CopyDrawPacket(...)` retail loads the next call's
  `model->omd_packet_end` or `alt_packet_end` (`u8 *`) ahead of the store, which the scheduler
  may do only when the two lvalue types cannot alias. With the field as `u8 *`,
  `func_00125A38` (`stage_model_color.c`) and `func_00125EA0` (`stage_init_particles.c`) keep
  the store first (4-5 instructions off); as `void *` (or `u32`) both match and every other
  user of the field builds the same.
- **A three-store chain `a = b = c = x;` stores a, then c, then b.** In the orb timeline steps
  (`stage_orb_hooks.c`) retail stores `effect_particle_extra` 0x04, 0x0C, 0x08, written
  `unk_04 = unk_08 = unk_0C = 0.0f` (every other order of the chain, and separate statements,
  differ), and a scale vector 0x20, 0x28, 0x24, written `scale[0] = scale[1] = scale[2] = ...`.
  Three separate stores of one value come out rotated the other way: written `[2]`, `[1]`, `[0]`
  they store `[0]`, `[2]`, `[1]` (`func_00128478`).
- **A chained float zero stays in an FPU register.** `rot[0] = rot[1] = 0.0f;` stores
  `swc1 $fN` of an `mtc1 $0` register; separate statements store `sw $0`.
- **A value read back from a member just stored gives retail's store-then-reload.** In the trap
  spell's armed state (`TrapSpell_AwaitTrigger` in `trap_spell.c`), at timer 0x4B0 retail
  stores 0 to `effect_particle_extra.unk_08` and then loads it with `lwc1` into the alpha
  register used for the palette call and the angle stores. `alpha = extra.unk_08 = 0.0f;`
  gives `mtc1 $0` (155 of 327 differ); `extra.unk_08 = 0.0f; alpha = extra.unk_08;` gives the
  reload (39, then 4 after a store-order search; the last 4 closed by writing the control byte
  as a bit-field, see below).
- **`rand() % 32` feeding two parameters is one local with the larger offset folded in.** The
  six sparks of the trap's sprung state (`TrapSpell_Spring`) and the ground rush burst
  (`GroundRushSpell_Burst`) write life `r + 0x30` and fade `r + 0x2C`; retail's register order comes
  from `r = rand() % 32 + 0x30; life = r; fade = r - 4;` (20 -> 12 and 22 -> 6 of the
  remaining differences), not from `r = rand() % 32` with two additions.
- **A discarded `rand()` call is a statement of its own.** `GroundRushSpell_Run`
  (`ground_rush_spell.c`) calls `rand` once between the position jitter and the spawn and
  ignores the result; `rand();` there matches.
- **A table index taken from an angle is its own statement before the copy that follows.**
  `GroundRushSpell_Run` sets `rot[1]` from a random angle, then
  `idx = (s32)(rot[1] * 4096.0f / TWO_PI) & 0xFFF;` before `Vector_Copy(pos, spell->pos)`,
  and only then subtracts `sin_cos_table[idx]` / `[idx + 0x400]`; converting inside the
  subscripts puts the `cvt.w.s` after the copy. The zero store `rot[2] = 0.0f` that retail
  makes after the `rand` call is written after the `rot[1]` statement (7 -> 0).
- **A hit test whose 0x100 case shares the move-step failure path.** In
  `GroundRushSpell_Run` both `effect_spell_state_funcs[1](spell) == 1` and hit 0x100 set
  `timer = 1`, stop the sound slot and return; written twice (an `if` before the hit test and a
  `case 0x100:` with `return`) gcc cross-jumps them to one block, as retail. The cases are
  `if (hit != 0) { switch (hit) { case 1: case 0x200: ...; break; case 0x100: ...; return; } }`
  (case order decides the block order: 292 -> 66).

- **A dying float variable updated in place keeps its register for the result.**
  `zero -= SPELL_WORK(spell, SpellWorkSpin)->spin_b; rot[0] = zero;` gives retail's
  `sub.s $f20, $f20, $f1` (the reloaded zero in `$f20` overwritten by its last use);
  `rot[0] = zero - ...spin_b;` allocates a fresh scratch register for the difference
  (`HoverOrbSpell_Hover` in `hover_orb_spell.c`, 7 -> 0).
- **In a chained assignment the rightmost target is stored first.**
  `effect_particle_extra.unk_04 = effect_particle_extra.unk_08 = effect_particle_extra.unk_0C =
  0.0f;` stores 0xC, 0x8, 0x4 (`TargetOrbSpell_Burst` in `target_orb_spell.c`); a chain of a
  local and a global (`color.vec[1] = effect_particle_extra.color[1] = 53.0f;`) loads the
  constant once and orders the two stores the same way (LobSpell_Impact, 46 -> 18).
- **A test of the result before the switch is its own `if`.** Retail's `beqz` ahead of the
  compare tree for the cases 1, 0x100 and 0x200 of the result from `Spell_CheckHits` comes from
  `if (hit != 0) { switch (hit) { ... } }`; with one case it is `if (hit != 0) { if (hit ==
  0x100) {...} }` (`TargetOrbSpell_Burst`). Case bodies are laid out in source order, so the
  body retail places right after the tree is the first case written (MarkSpell_Fly, 49 -> 28).
- **Where `rot[3] = 1.0f` sits among the record copies moves their `ld`/`sd` pairs.** The
  copies of `effect_scale_one_vec4` and `effect_color_128_vec4` were 16 off until
  `rot[3] = 1.0f;` came between the two copies (`BlastSpell_Update` in `blast_spell.c`) or
  before both (`MarkSpell_Hold` in `mark_spell.c`); try all orders of the opening block.
- **A byte store through PARTICLE_CTRL_BYTE does not order the other ParticleParams stores.**
  gcc sees the byte at 0x1F and `fade` at 0x4 of the same base as independent, so moving the
  statements does not move the stores (func_0018B010, 2 off: retail `sb` before `fade`).
  What does order them is one chained assignment through the bit-field:
  `PARTICLE_CTRL_BITS(&effect_particle_params)->top = effect_particle_params.ctrl =
  effect_particle_params.fade = 0;` gives retail's `sw` ctrl early, `sb` top, `sw` fade last
  (func_0018B010 in `beam_spell.c`, 2 -> 0); the same three stores as separate statements, as
  any other chain order or with `PARTICLE_CTRL_BYTE` stay 2-3 off under every statement order.
  func_0012A1A0 (`power_beam.c`, 2 -> 0) needed the chain on the neighbouring zero stores
  instead: `unk_18 = fade = 0; ctrl = 0; PARTICLE_CTRL_BITS(...)->top = 0;` puts the `sb` right
  after `unk_10` and `fade`, `unk_18` last, as retail; through `PARTICLE_CTRL_BYTE` the same
  source is 25 off. Generate every chain of the zero-stored members (both forms) and diff each.
- **Search the tree for the same body before writing a large function.** func_00187640
  (`ArcBurstSpell_Strike`, 1,428 bytes) is `WaveSpell_Strike` with other palettes and sound
  parameters and matched at once from a copy; similar.json did not list it.
- **A particle control byte written through a bit-field schedules differently.**
  `PARTICLE_CTRL_BITS(&effect_particle_params)->top = 1` and `->byte2 |= 4` give the same `sb`
  or `lbu`/`ori`/`sb` as `PARTICLE_CTRL_BYTE(...)`, but the stores around them land in another
  order. `TrapSpell_AwaitTrigger` (`trap_spell.c`, 4 off), `func_001A81B0`
  (`target_snare_spell_strike_fx.c`, 3) and `StormSpell_Strike` (`storm_spell.c`, 9) matched
  on that change alone; `func_001A53E8` went from 88 to 9 off. When a control-byte store is part
  of a store-order difference, try both forms before searching orders. The same change closed three
  more this way after exhaustive order searches had failed: `func_001B6738`
  (`bright_bolt_spell.c`, 3 off), `func_001B5010` (`halo_bolt_spell_burst.c`, 12) and
  `func_001B4570` (`pillar_spell_drop.c`, 13). In `func_0018B1E8` (`target_orb_spell.c`, 74 off:
  2.5f hoisted into a third saved FP register) the bit-field form plus a climb over the particle
  stores went to 5, and the order of the three opening `Vec4` copies (`pos`, `scale`, `color`)
  closed it; with `PARTICLE_CTRL_BYTE` no order found the 2.5f reload.
- **A random value used only inside a loop is declared in the loop body.**
  `GroundRushSpell_Burst` (`ground_rush_spell.c`) matched with `s32 n = rand() % 32 + 0x30;` at
  the top of its puff loop; the same statement with `n` declared at function level left the
  control store and the fade computation 6 instructions off.
- **A temporary used in only one arm of an `if` is declared in that arm.** `func_0018C1F8`
  (`glow_pillar_fade_out.c`) computes a brightness in each arm of `if (spell->timer > 0x3C)`;
  with one function-level `f32 bright` the first arm's conversion and divisor swap `$f0`/`$f1`
  (10 of 101 off), with `f32 bright = ...;` declared at the top of each arm it matches. The
  block-local pseudo is allocated by local-alloc (see the colour fade facts above), the shared one
  by global-alloc.
- **A clear loop whose counter retail loads late counts up.**
  `ItemDrop_Spawn` (`item_drop.c`) clears `drop->state[4]` and `drop->fall[4]`; written
  `for (i = 3; i >= 0; i--)` the `li 3` of the counter comes before the drop's base and the
  model pos/rot pointers swap saved registers (9 of 129 off); `for (i = 0; i < 4; i++)` matches
  (gcc reverses it itself). It also needs `ModelInstance.view_mat`/`world_mat` as
  `sceVu0FMATRIX` (the 0x180-byte model copy is `ld`/`sd` with no alignment test).
- **A loop whose counter is not used in the body is still written counting up.**
  `func_001A4270` (`vortex_spell_burst_fx.c`) and `func_001A81B0` run 24 and 12 passes with
  `for (i = 0; i < 24; i++)`; gcc turns that into a down-counter and allocates it after the
  hoisted constants, as retail does. A hand-written down-counter keeps it ahead of them.
  Retail also has one-pass loops: `func_001B3E80` (`spark_burst_spell.c`) needs
  `for (i = 0; i < 1; i++)` around a spawn to get its counter and `bgez`.
- **A chained assignment stores its first target, then the rest from the last.**
  `a[0] = a[1] = a[2] = x;` stores `[0]`, `[2]`, `[1]`; `a[2] = a[1] = a[0] = x;` stores `[2]`,
  `[0]`, `[1]` (`TrapSpell_Spring`, `func_0019E038` in `spell_bank.c`). Pick the order of the
  targets from retail's store order.
- **A neighbouring function retail inlined is a `static inline` copy of it.** `func_0019E590`
  (`ring_cast_f2.c`) contains `ring_cast_f_calc_rear_offset`'s body; the unit keeps the
  out-of-line function and a `static inline` copy for the caller. Declared plain `inline`
  (not static), gcc emits the out-of-line body at the end of the unit, after the caller.
- **A double constant subtracted in retail is added negated.** `func_0019D808`
  (`spell_bank.c`) computes `x * PI + (f64)-HALF_PI`; written `- (f64)HALF_PI` the code is
  the same but `.rodata` holds the positive constant. `match.py diff` does not compare
  `.rodata`; only the gate shows it.
- **Where a call sits next to an inline helper decides what gcse hoists.** `LatchSpell_Fly`
  (`latch_spell.c`) bobs the spell with `sinf((f32)(spell->timer & 0x3F) ...)` right after
  `size = LatchSpell_CalcPulseSize(spell->timer);`, before the particle stores; retail computes
  `timer & 0x3F` again at the join. With the bob after the stores, gcse hoists one mask above
  the size test (117 of 270 off).
- **A call nested in another call's arguments makes gcc precompute every argument.**
  `ArcBurstSpell_Fly` (`arc_burst_spell.c`) computes its orbit radius into a local
  (`radius = (sinf(...) * 0.5f + 1.0f) * 24.0f;`) before `Spell_OrbitPointPair(spell, pos_a,
  pos_b, radius);`. Written inside the call, the `sinf` call makes gcc copy `pos_a` and
  `pos_b`'s addresses into fresh pseudos: two more saved registers, frame 0xE0 against 0xC0,
  197 of 207 off. Look for this whenever a caller keeps an extra copy of an address.
- **Of two loop-invariant float constants, the one the earlier statement uses is hoisted.**
  In `RadialShockwave_Update`'s smoke loop retail keeps the divisor 30.0 in a saved register
  and re-creates 25.0 (`lui`/`mtc1`) at its store, although the 25.0 store is scheduled
  first: the source has `unk_04 = -size / 30.0f;` before `unk_10 = 25.0f;`. In the other
  order gcc hoists 25.0 and re-creates 30.0. Move statements, not constants, when retail
  re-creates a constant that our build keeps in a register.
- **A second test of the same equality compares against the first value.** In
  `ForwardShockwave_Update` and `RadialShockwave_Update` two separate `if (spell->timer ==
  0x28)` blocks give retail's timer load spilled to the stack (every saved register taken) and
  reloaded against a fresh read of the timer; inside, `life = 0x28` is stored from the same
  register.
- **A `Vec4` assigned inside a loop body from a global is copied from a stack copy made before
  the loop.** `ArcBolt_Update` (`arc_bolt.c`) declares `Vec4 scale; Vec4 color;` in the loop
  body and assigns them there; retail's per-iteration `ld`/`sd` pairs come from copies of the
  globals at sp+0x20/0x30 set up before the loop.
- **The function before can change a function's code: evidence that both are one unit.**
  `Actor_ApplyHitDamage` (`libdev/actor_culling.c`, health minus the smaller of hit_damage and
  health) matches only with `Ui_DrawGreyPulse` compiled in front of it in the same file; alone
  (same source, same includes) it reloads `health` with `lhu` where retail reuses the value
  already loaded (1 of 11 off). When a short function is one instruction off in a
  one-function unit, try it together with its address neighbour.
- **A frame with 16 unused bytes is a never-read local array.** `Actor_UpdateRangeCallbacks`
  (`libdev/actor_range_pass.c`) needs `f32 unused[4]; (void)unused;` for retail's 0x40 frame,
  like `ui_w29_g_sync_actor_model_flag`; its loop matched with the count read into a local
  first and an up-counting `for` (gcc reverses it into retail's down-counter).
- **Script operands are read as plain `s32`/`f32`, not through the `ScriptValue` union.** A
  union member access has an alias set that conflicts with every member type, so gcc keeps each
  operand load after every earlier store; retail moves them up. Reading the operands through
  `ScriptCmdInts`/`ScriptCmdFloats` (or a per-opcode record) with `SCRIPT_CMD_WORK` gives
  retail's order: `ScriptOp_SetParticleParams` (`script/particle_ops.c`) went from 27 off to
  identical, `ScriptOp_SetLookAtTarget` from 7, `ScriptOp_SetSavedCameraAnchor` from 2.
- **The packed RGBAQ word keeps the colour terms first.** `ScriptOp_RestoreStageColors`
  (`script/stage_color_op.c`) matches with `r | g << 8 | b << 16 | 0x80000000 | 0x100000000`;
  grouping the two constants first lets gcc reassociate them (83 of 93 off).
- **Two early exits can share one `done:` label placed inside the later `if` arm.**
  `ScriptCameraAim_Start` (`script/camera_look_ops.c`) writes the distance test as
  `if (dist <= TWO_PI / 1024.0f) { done: cmd->opcode = 0; return 1; }` and jumps there from the
  earlier exit; two separate exits put the blocks in the wrong order (25 off).
- **A switch's decision tree shows its case set, including cases that only `break`.** gcc
  splits the sorted case list at the middle node; `McSave_UpdateScreen` (`save/mc_save_update.c`)
  pivots on 300, not 1000, because the source also has `case -1: break;` (18 cases, not 17).
  Count the nodes on each side of retail's first compare before guessing a missing case.
- **The case whose body follows the dispatch comes first in the source.** gcc moves the
  dispatch in front of the bodies and drops the jump into the body that follows it:
  `McSave_WatchPorts`'s `beql -2 / bnel 0 / fall into case 0` needs `case 0:` before
  `case -2:` and `default:` (129 off with `case -2` first, 8 after; still `INCLUDE_ASM`).
- **A counter decremented through a local keeps retail's register.**
  `ScriptOp_AdvanceEntityAnim` (`script/look_at_ops.c`) reads the operand into `frames` for the
  `-1` test and decrements in the loop as
  `frames = ints->args[2].value; frames--; ints->args[2].value = frames;`;
  `ints->args[2].value--`, `--x` loop forms and do/while all left the loop in `$2` (4 off).
- **Field differences written from the fields keep retail's load order.**
  `ScriptOp_WalkEntityToPoint` (`script/camera_aim_ops.c`) needs
  `dx = tx - entity->pos[0]; dz = tz - entity->pos[2];`; caching `pos[0]`/`pos[2]` in locals
  first loads `pos[2]` before `tz` (2 off). Its `if (timer < n) { if (n <= 0) goto done; ... }`
  ramp guards are retail's.
- **An unused 0x80-byte frame in a small function is an unused local array again.**
  `McSave_CheckDirectory` (`save/mc_save_update.c`) needs `u8 unused[0x80]; (void)unused;` for
  retail's 0xC0 frame.

- **A chain whose first store retail makes early names that target leftmost.** Retail's
  order "one target early, the others later right to left" is a chain with the early target on
  the left: `effect_particle_extra.color[0] = effect_particle_extra.color[1] =
  effect_particle_extra.color[2] = 255.0f;` stores 0x14, then 0x1C and 0x18
  (`FanBoltStrike_Update` in `fan_bolt_strike.c`, three blocks), and
  `scale.vec[0] = scale.vec[1] = scale.vec[2] = scale.vec[3] = rot[3] = 1.0f;` stores
  `scale.vec[0]`, then `rot[3]`, `scale.vec[3]`, `[2]`, `[1]` (`GreenOrbSpell_Launch` in
  `green_orb_spell.c`, 18 -> 0 with the 0.0f chain `extra.unk_04 = rot[0] = rot[1] = 0.0f;`).
  Separate statements, or the targets in another order, leave the three stores of one constant
  in the wrong order.
- **A random index used only as an argument is computed into a local, the constant added at the
  call.** `kind = rand() % 2; ... Particle_Spawn(kind + 0x11, ...)` gives retail's `subu $3`
  and `addiu $4, $3, 0x11` (`FanBoltStrike_Update`); `kind = rand() % 2 + 0x11;` or
  `0x11 + rand() % 2` swap the two registers (2 off), and the call in the argument list puts
  the `rand` after the stores.
- **A bit set into a word array is written `1 << (id % 32)`.** In `func_0016FB60` and
  `func_00170AC0` (`status_panel.c`) the seen-bit store `... |= 1 << (slot_idx % 32)` matches
  retail; `1 << slot_idx` (the hardware masks the shift anyway) schedules differently.
- **A value kept in a saved register across a call was a local set before the call.** In
  `func_0016E180` retail keeps `page + 16` in `` across the draw calls; `entry_id = page +
  16;` before the first call gives it, the expression written at each use does not.
- **Two `s16` halves compared as one word are a union.** `func_0016BC38` tests
  `ring_menu_work`'s explain state and timer together (`lw` and `== 0x80001`, state 1 with
  timer 8); `RingMenuExplain` (`ring.h`) is a union of the two halves and the word.
- **A switch can hold an early-return case between the other tests.** `func_0016E910` tests
  the result for 0 first but places the zero body after the 9 body; `switch (result) { case 9:
  ... break; case 0: ... return; default: if (result & 0x100) ... }` gives that layout,
  `if`/`else if` chains in any order do not (23 -> 11 differences; the function is still 4 off).
- **A parameter that is dead in a switch arm can be the arm's scratch variable.** In
  `StatusPanel_DrawEntryDetails` retail keeps the magic level and the MP remainder in the first parameter's
  saved register; reusing `kind` for them closes 4 instructions, separate locals do not (the
  function is still 28 off).

- **A flag cleared with `addiu -0x11` (not `lui`/`ori` 0xFFFFFFEF) is a signed member.**
  `ItemsMenu_Update` (`ui/status_panel.c`) clears bit 0x10 of the list window flags; with
  `RingMenuList.flags` as `u32` the mask is built with `lui`/`ori` whatever the spelling (`~0x10`,
  `~0x10U`, `0xFFFFFFEF`), as `s32` it is retail's `addiu` (34 of 240 off -> 4). No other unit moved.
- **One local reused for unrelated values gives retail's single saved register.**
  `RingMenu_UpdateEquipList` keeps the menu choice and, in the other arm, the panel x in one
  register (`$16`): a `value` variable for both matches, separate `choice`/`pos_x` locals are 5 off.
  `ItemsMenu_Update` reads the quick-use item, the list result and the sub-menu choice through one
  variable (separate locals 46 off; with one, the rest closed by the case order and a store order).
- **A triangle blink is `a = count % N; t = a < N/2 ? a : N - a; a = t * k + b;`.**
  `SoundMenu_Update` (`ui/status_panel.c`): with the `if (a >= 16) a = 32 - a;` form gcc keeps
  the menu work address in a saved register from the first load (100 off); the ternary into a
  second variable and the result back into the first matches. The gem shop screen in
  `ui/load_save_shop.c` has the same head. `ControllerMenu_Update` (same file) branches instead
  (`beqz`/`b`) and keeps the remainder apart from the loaded count and the quotient: it matches
  with `ring_menu_work.frame_count % 32` written out in the test and in both arms; the remainder
  in a local first is 7 of 136 off (the quotient takes the remainder's register).
- **Two lines drawn in every case of a help-text `switch` are two direct calls per case.**
  `OptionsMenu_Update` and `SoundMenu_Update`: retail has one shared tail call for the second
  line; that is gcc cross-jumping identical tails, not a shared `text` variable (which moves the
  code). The `if` sense follows the retail branch: `beqz` on the flag means `if (flag != 0)` first.
- **Indexing a byte option by a cursor row needs a real array member.**
  `SoundMenu_Update` adds the row to the `game_work_state` base and then `0x1B`;
  `(&game_work_state.bgm_volume)[row - 1]` folds `0x1B` into the symbol (`lui`/`addiu sym+0x1B`).
  `u8 volume[2]` in `GameWork` gives retail's code.

- **A word split into two halves is loaded whole only when neither half is narrowed.**
  `MessageWindow_Update` (`ui/hud_messages.c`) reads a command word of `message_window.entries`
  and splits it into kind (top half) and value; with an `s16 value = cmd & 0xFFFF;` gcc replaces
  the word load by two halfword loads (122 of 257 off), with `s32 value` it keeps retail's `lw`,
  `andi`, `srl` (55), and with `kind = cmd >> 16;` written before `value = ...` the two land in
  retail's order (12).
- **A value read into a local and scaled in a second statement keeps its own register.**
  `RingCharge_Update` (`ui/ring_charge.c`) computes the ring's charge frames as
  `frames = def->charge_time; frames = frames * scale / 8;`; in one expression the `lh` and the
  `mult` take other registers and the stores before them move (4 of 66 off).
- **A store chain of zeros to one record goes leftmost first, then from the right.**
  `Hud_ClearOverlays` (`ui/hud_messages.c`) zeroes six message window members;
  `fade_state = alpha = open_size = wait = frames = entry_count = 0;` gives retail's
  0x1A, 0x4, 0xE, 0x10, 0x12, 0x18; no order of separate statements does (13-14 off).
- **A call retail made with no prototype in scope changes the registers of the code after it,
  even when its value is unused.** `Movie_InitPlayback` (`save/save_ops7.c`) needs
  `CALL_UNPROTOTYPED(s32, MovieOut_Init, (...))(...)` (2 off with the void prototype: the loop
  bound after it lands in `$2`), and `Movie_PlayStream` (`save/save_ops6.c`) needs the
  per-frame pad poll `GamePad_Update` called the same way (3 off: the `pad_report.held` load swaps
  its address and value registers).
- **Taking the address of the linker symbol `_gp`.** The game and SDK thread
  setup calls share `extern unsigned char _gp;` in `sdk/eekernel.h` and
  pass `&_gp`. Only the address is used. An incomplete array makes CSE
  keep the address across both movie thread initialisations and changes
  the instruction at 0x1C55B4. The object form preserves all 197 instructions
  in `Movie_InitPlayback`, all 53 in `sceCdInitEeCB` and all 53 in
  `sceSdRemoteCallbackInit`.
- **Address sums: the operand order is retail's register order.** `MovieStream_RestartDma`
  (`gfx/movie_stream_stop.c`) needs `index * sizeof(MovieDmaTag) + (u32)stream->tags`
  (`(u32)(stream->tags + index)` 25 off) and `(u32)stream->data + x % size` (`x % size + data`
  1 off, `addu` operands swapped).
- **A ring position kept in a second local.** `MovieStream_AddDma` (`gfx/movie_stream.c`)
  computes `read_start = (start + count) % n;` and copies it with `pos = read_start;` before the
  loop, the previous tag index written from the fields again (`(start + count - 1 + n) % n`,
  which CSE shares with the first sum): one `pos` local gives an extra copy and shifts every
  register (58 off); the ternary tag id as a loop-body local
  (`s32 tag_id = (i == read_count - 1) ? 0 : 3;`) orders the `xor`/`movn` first (8 -> 0).
- **Byte flags.** `Movie_PlayStream` keeps its two skip flags as `s8`; as `s32` the allocator
  swaps them with the remaining-bytes counter (13 off). It also needs a 32-byte unused frame
  array for retail's 0xD0 frame.
- **A pool walk that tests the array element and takes the entry pointer inside the `if` keeps
  two induction pointers.** `HudMessage_Update` (`ui/hud_messages.c`) finds the first active
  `hud_messages` entry; retail steps one pointer for `active`/`fade` and another for the text
  (the other members are read at negative offsets from it). Written
  `if (hud_messages[i].active != 0) { msg = &hud_messages[i]; ... }` it matches (2 off, a store
  order); with `msg = &hud_messages[i];` before the test gcc keeps one pointer (214 of 231 off),
  and with every access through `hud_messages[i]` it is further off (254).

- **A byte packet walked through several record types is a union of record pointers.**
  The model packet edits (`model_packet_edit.c`) read a strip head's DMA tag as `s32` and
  the vertices behind it as `f32` records, stepping one cursor over both.
  `ModelPacketCursor` (`u8 *`, `ModelStripHead *`, `ModelVertex *` in a union,
  `game/gfx.h`) needs no pointer cast and compiles as retail; a union of the data itself
  (`s32 word[4]` / `f32 vec[4]`) aliases every store, so `func_00115AC8` reloaded the
  model's mesh count and OMD slot pointer in each pass (40 of 41 differ) where retail keeps them
  in registers. Where retail keeps the vertex pointer in its own register a `ModelVertex *vert`
  local is copied from the cursor (`ModelPacket_SetColor`); where it steps the cursor itself
  there is none (`ModelPacket_MirrorAxes`, 22 of 87 differ with the local).
- **`n--; while (n != -1)` and `while (n--)` differ.** Retail's vertex and group loops
  subtract one first and compare with -1 both before the loop and at its end
  (`ModelPacket_SetColor`, `func_00115C08`); `while (n--)` tests the old value with
  `beqz` and a copy, and `for (j = 0; j < n; j++)` becomes a `blez`/`bnez`
  down-counter. In `func_00115C08` the entry pointer is taken from the group
  (`entry = p.group->entries;`) before the count is read, or two instructions swap.
- **An address summed as integers keeps the offset first; spell it through a `u32`/`u8 *`
  union.** `Texture_UploadTableAll` (`texture_upload.c`) and `Texture_CaptureTableToSlot`
  (`tex_ops_a.c`) add a table entry's offset to the table start with `addu offset, base`.
  `base + offset`, `offset + base`, `&base[offset]` and a `u8 *` temporary all give
  `addu base, offset` (1 of 127 differ); `chunk.addr = entry[i].offset + (u32)base;` then
  `chunk.ptr` (`TextureChunkAddr`, `game/gfx.h`) matches without a pointer cast. The entry
  pointer is a local taken before the loop (`entry = table->entries;`, indexed `entry[i]`);
  a stepped `entry++` gives 33 differ.
- **The entry and completion counts of a pose blend have different uses.**
  In `ModelAnim_BlendToClip` compare the initial settled count to the unsigned
  remaining count, then take the bone pointer inside that guard. Separate
  skipped-bone and missing-track tests share the cursor increments.
  The final comparison reads the model's halfword count through a pointer
  to volatile data. An ordinary read retains the initial count, replaces
  the alignment word before the loop with a copy and omits the final load.
  An ordinary pointer has the same result. The script caller passes its
  `ModelInstance *` directly and `ModelAnim_SelectClip` takes that same model.
- **A conditional value stored once is a ternary; `if`/`else` stores in each arm.**
  `LightMatrix_Build` (`light_matrix.c`) squares each light offset keeping its sign:
  `dir[0] = dir[0] < D ? -dir[0] * dir[0] : dir[0] * dir[0];` gives retail's one `swc1` after
  the merge (in the next compare's delay slot); the `if`/`else` form stores in both arms
  (272 of 326 differ before, 0 after).
- **A `.sdata` word read through `lui`/`%lo` is an incomplete-array extern.** The -0.0f that
  `LightMatrix_Build` compares against sits in `.sdata` but retail loads it with `lui` and
  `%lo`: `extern f32 D_0035B948[];` read as `D_0035B948[0]` gives that; a scalar extern or a
  definition is `$gp`-relative (confirms the carried-over `-G 8` rule below).
- **`list[count++] = item` stores the item first; retail's count-first order is
  `count++; list[count - 1] = item;`.** `Particle_DrawAll` (`particle_draw.c`) with a global
  count: the post-increment form stores the pointer, then the count (6 differ);
  `(count += 1) - 1` also matches. A local copy of the index gives 29-53 differ.
- **A reused `u32` for a packet base keeps retail's register.** The bone binders of
  `model_packet_bones.c` compute `base = model->mesh_count * 0x60 + 0x10;` then
  `base = (u32)model->alt_packet_end - base;` in the same variable; a second local or one
  expression allocates the sum elsewhere.
- **Bounds tested as separate `if (...) return 1;` statements stay separate compares;
  `a < lo || a > hi` in one condition becomes an unsigned range test (`addiu`, `sltiu`).**
  `ModelCull_Test` (`model_cull.c`); the reverse holds where retail has the `sltiu` form
  (the screen tests of `ModelCull_AllVmdPointsOutside`, `Model_DrawSkyStrips`).
- **A flag ORed into a scratchpad word "only if" is stored either way when written as a
  ternary.** In `Model_DrawSkyStrips` (near miss, `gfx/sky_draw.c` attempt) retail loads the word
  before the clip test and stores it on both paths:
  `spr[0][3] = (cond) ? spr[0][3] | 0x8000 : spr[0][3];` (289 -> 172 differ with the other
  steps); its one-point remainder loop keeps `if (cond) spr[0][3] |= 0x8000;`.

- **Fields read through a second base register belong to an embedded record.** Retail
  `Stage_LoadLightAndFog` (`core/stage_scene.c`) forms `addiu $30, $18, 0x80` once and reads
  `0x63($30)`, `0x64($30)` and `0x70($30)` from it: those fields are members of `StageSettings`, read
  through `fog = &header->settings`. As `StageControl` members (`header->...`) the function was 76 of
  199 off; moved into `StageSettings` it was 3 off.
- **With three stores in the branch-likely target, the last one in the source fills the
  delay slot.** In `Stage_LoadLightAndFog`, `m[3][0] = 0; m[3][1] = 0; m[3][2] = 0;` matches
  retail's `beql ..., sw $0, 0x38` followed by stores to 0x30 and 0x34. The order
  `[2], [0], [1]` puts the `[1]` store in the slot.
- **A float argument converted by `fptodp` before a `jal` means the callee had no prototype
  in scope.** The float is promoted to double. `Stage_DrawActorShadows` calls
  `Model_IsBeyondRangeXZ` and `ModelShadow_ProjectOntoSurface` this way, and
  `CALL_UNPROTOTYPED(s32, Model_IsBeyondRangeXZ, ())(...)` produces the `fptodp` call.
- **Reusing a pad word can preserve the real return type.** In
  `McSave_RunUnformatLoop`, directly switching `TextLog_Flush` to its
  shared void declaration changes six instructions after the call.
  Reusing the local that held the pad report for the subsequent read
  of `pad_buttons_held` restores all 69 instructions. Both title draft
  calls also accept the shared declaration.
- **Repeat the floor comparisons after each movement call.** Both
  [player movement drafts](near_misses/func_0011CF80.md#landing-register-comparison)
  reproduce their landing blocks when the fall and climb calls use
  `CALL_UNPROTOTYPED` with the implicit integer convention. The
  movement functions remain declared void. The generated code shares
  the checks after register allocation. Merging them earlier in C
  changed seven words in each function.
- **A struct member read in a loop through its address keeps the offset in the symbol.**
  The frame loops of `title_sequence.c` read `pad_report.held` every pass; retail hoists only
  `lui %hi(pad_report+2)` and loads `lhu %lo(pad_report+2)`. Written `pad_report.held`, loop.c
  hoists `&pad_report` (`lui` + `addiu`) and loads `2($reg)` (`McSave_RunUnformatLoop`, 6 of 69
  differ); written `*&pad_report.held` (`PAD_REPORT_HELD`, `game/input.h`) it matches. Outside a
  loop both spellings give the same code (`Movie_PlayStream`).

- A `long long` GS register word read for its low bits (`game_dbuff.disp[0].dispfb & 0x1FF` into an
  `s32`) is `lw` in retail only when the source narrows first: `(s32)game_dbuff.disp[0].dispfb & 0x1FF`.
  Without the cast it is `ld`, then `dsll32`/`dsra32` copies and one more saved register
  (core/ring_menu_loop.c). The same loop wanted `GamePad_Update` called unprototyped: with the
  prototype the following `lhu` of `pad_report.held` took `$2`, retail has `$3`.
- **A float built in several statements keeps its own register.** `Player_FallToFloor` and
  `Player_ClimbToFloor` (`player/player_motion.c`) clamp a speed between two constants: written
  `step = (f32)(n * n) * 0.125f + 1.0f;` the product takes `$f0` and the constants `$f1`/`$f2`
  (17 of 45 differ); written `step = (f32)(n * n); step *= 0.125f; step += 1.0f;` the product
  stays in `$f2` as in retail. Storing the landing difference back into the same local
  (`step = floor - eye; if (step < 0.0002f)`) gives retail's compare registers too.
- **`abs()` is the builtin and gives retail's `bltzl`/`negu`.** `Player_StepWalkCycle`
  (`player/player_control.c`) matches with `abs(phase % 40 - 20)` (declared in `sdk/stdlib.h`);
  `if (x < 0) x = -x;` gives `slt`/`movz`, `ABS()` (`common.h`) a different block layout.
- **A result variable copied from another local before an `if` chain takes that local's uses
  away.** `Player_YawStepToward` (`player/player_control.c`) returns `diff` when it is small and
  a clamped value otherwise. Written `step = diff; if (!(abs_diff < max_step)) {...}`, the copy
  outlives `diff`, cse (and again cse after loop, following the jump into the last two arms)
  makes `step` the canonical register, and those arms read `step` where retail reads `diff`
  (3 of 55 differ). As one chain, `if (abs_diff < max_step) step = diff; else if ...`, the copy
  exists only on its own path and the function matches; dbr still puts the copy into the
  delay slot of the first branch, as retail has it.
- **A store at the join followed by a register copy is a cross-jumped arm tail.**
  `Player_StepDeathCamera` (`player/player_motion.c`) stores the pitch speed once after its
  `if`/`else` and copies the stored value into another register for the next sum. Each arm is
  written `fog_scroll_delta[0] -= 0.002f; speed = fog_scroll_delta[0];`: the two identical tails
  (store, copy) are merged by cross-jumping. Reading `speed` after the join reloads the member
  (11 of 192 differ); one store after the join from a value set in the arms delays the store and
  shifts every register after it.

- **Assembling with a listing can change short-loop padding.** In an
  [alternate title exit](near_misses/func_00101F20.md#assembler-listing-comparison),
  `ee-as` inserted four nops immediately before the branch back to the intro.
  With the same assembly and `-al` it omitted them, giving the retail ROM
  in a scratch link. Reassembling all 1,157 game C units of the normal
  2026-12-15 build with that option left every object byte-identical.
  Check the object produced by the normal command when using a listing to
  investigate padding.
- **The R5900 short-loop padding counts each `asm` statement as one instruction.** ee-gcc
  pads a loop it thinks too short with `nop`s (the R5900 short-loop erratum), and an inline
  `asm` statement counts as one instruction however many it holds. `Bone_TransformChildren`
  (`gfx/model_gif_draw.c`) multiplies each sibling matrix with VU0 in a loop: with the multiply
  as one `asm` statement the loop gets 2 padding `nop`s; as 3 statements it is not padded, but
  dbr does not steal the loop-head load into a `bnel`; as 6 statements
  (`VU0_MATRIX_MULTIPLY_IN_PLACE`, `game/math.h`) it matches.

- **Identical local initialisers share one `.rodata` constant within a unit.**
  `sceVu0FVECTOR color = {128.0f, 128.0f, 128.0f, 128.0f};` is copied from an anonymous
  read-only constant with `ld` and `sd`. In `gfx/model_gif_draw.c`,
  `Model_DrawLitTexturedStrips` and `Model_DrawProjectedStrips` share the
  template at 0x354150. The latter adds the integer template at 0x354160.
  When only the projected draw was in C it emitted both templates.
  `Model_DrawEnvironmentMappedStrips` also uses the float template.
- **The environment draw prepares the same three addresses in both passes.**
  In `Model_CopyEnvironmentVertexInline` the vertex index selects the
  projected position and the normal index selects both the colour and UV.
  At 0x107754 the first pass adds the scaled normal index to the UV
  base. Only position and colour are loaded at 0x107760 and 0x107764.
  The UV address is overwritten before use. The overlay repeats the
  calculation at 0x10795C and loads the UV at 0x107970.

  `VU0_COPY_ENV_BASE_VERTEX` lists the computed address as
  `unused_uv` so the compiler preserves the calculation. The template
  never dereferences it. The overlay macro uses that address for the
  third quadword. Removing just the base pass address input in a
  scratch compile of the unit gives 1,032 words instead of 1,034 and
  changes the buffer setup. With the shared inputs all 1,034 words
  and the complete image agree. The retail instructions show the
  calculation and the loads. The original macro interface is inferred.
- **Share the vertex index and colour pointer between the two lit paths.**
  In `Model_DrawLitTexturedStrips`, sharing only the colour pointer changed
  both index loads in the main memory loop. Sharing the vertex index as
  well preserves the order of both loops and keeps the ST load and store
  on the same temporary as retail. All 1,337 instructions match.
  The call to `LightMatrix_Build` discards its result. The plain void
  call produced 1,335 words. Using the implicit integer convention at
  this site with `CALL_UNPROTOTYPED` retains the shared void prototype
  for the other callers.
- **Keep the ST copy in C between the VU0 stores and the clip read.** In
  `Model_DrawFoggedStrips`, a single block ending after the ST store
  swaps the two masks. Ending it immediately before the store gives
  the order in the executable. A regular outer loop then adds a padding
  word at 0x10A49C. The back edge to the start of the transfer inside
  `MODEL_WRITE_FOG_STRIP` keeps the exit unpadded. The same macro works in
  `Model_DrawOpaqueFoggedStrips` and `Model_DrawProjectedStrips`. All
  1,203 words and the full image agree with the executable.
- **A count-down loop has two spellings.** `for (n = count - 1; n != -1; n--)` decrements at
  the bottom and compares with -1; `for (n = count; --n != -1;)` decrements before the test at
  the top. Retail uses both, in the same function. In Model_DrawProjectedStrips choosing the
  right one per loop took the draft from 234 to 130 differing instructions.
- **A packet loop that sends only when full is `for (;;)` with `continue`.** Retail's strip
  loop jumps straight back after `strip_count--` on the "still fits" path and decrements again
  after the send with the test at the bottom. `for (;;) { ...; if (fits) { strip_count--;
  continue; } send; if (--strip_count == 0) break; }` gives it; a `do`/`while` sends the "fits"
  path through the shared test and hoists the constant 1. The original Model_DrawProjectedStrips draft went from 85 to 48 differences.
- **A pointer local that gets no register is put back as its constant.** A local set to a
  constant address (`SprGifArea *area = SPR_GIF_AREA;`) is a global pseudo with a known value.
  If global allocation gives it no register (priority floor(log2(refs)) x refs / live length,
  refs weighted by loop depth), reload replaces each use with the constant and the accesses
  become `lui $1` constant-address forms, so the local seems to have no effect. Loop
  optimisation decides which constants are hoisted and compete with it. In
  `Model_DrawTexturedStrips` and `Model_DrawOpaqueTexturedStrips` the fixed-address part store and packet
  table refresh below let the scratchpad base keep its register.
- **The stack slots of hoisted values follow gcse's hash table, whose size follows the
  function's instruction count.** gcse (PRE) copies each loop-invariant expression it hoists into
  a new pseudo, walking its expression hash table bucket by bucket; the table has about
  (instructions after cse) / 2 buckets, and the bucket of an expression is its hash modulo
  that size. When several such pseudos are spilled, they get stack slots in that pseudo order. So
  two sources that compile to the same instructions can still spill in another slot order, and
  a few instructions more or fewer before gcse (even ones that vanish later) reorder the slots.
  `StatusPanel_DrawElementPowers` (`ui/status_panel.c`) had every instruction right but four
  spill slots rotated (8 of 222 differ); writing the four sprite coordinates first in pixels and
  then scaling each with `*= 16` adds instructions that cse keeps and later passes fold away,
  which moved the table from 99 to 101 buckets and gave retail's slots. `StatusPanel_DrawClock`
  had two slots swapped (4 of 528 off); the same pixels-then-`*= 16` form on its first sprite
  (exactly its eight coordinates; splitting the first two or three left it as it was, other
  counts gave 15 to 17 off) fixed it. The `-da` `.gcse` dump
  prints the table size ("Expression hash table (N buckets") and the PRE order; the hash of an
  expression includes the characters of any symbol name in it, so renaming a global can move
  it too.
- **Case blocks that share a tail after their loads are full copies, merged by cross-jumping.**
  When each arm of an `if`/`else` chain loads its own operands, computes the first product
  and branches into one shared run of products, the source repeats the whole computation in
  every arm with the operands read straight from the arrays (no per-arm operand locals). Each
  arm is one block, so local allocation gives every copy the same registers and the final jump
  pass merges the identical tails, leaving only the loads and the first product per arm. A
  case reached from two places in retail (`if (x > y) { if (x > z) A else C } else if (y > z)
  B else C`) is written twice. Work that follows the shared tail in retail's same block (here
  the divisions, scheduled around the next compare's constant load) is written once after the
  join. Example: `Collision_TestSphereTriangle` (`collision/sphere_triangle.c`, the barycentric
  weights on the dominant-axis plane): one product per arm with operand locals stayed 31 off,
  the full copies with the divisions inside the arms 4 off, the divisions after the join 0.
- **`*&p->field` on a constant record pointer is a constant address per access.** With
  `#define COLLISION_RESULT ((CollisionResult *)0x70000000)`, `COLLISION_RESULT->hit = 1;`
  loads the record address into a register, and a block with several stores (hit, distance,
  three point words) keeps that one base (`lui $3` once). `*&COLLISION_RESULT->hit` folds the
  address to a constant first, so each store is its own `lui $1` form as in retail, and
  identical store runs can then cross-jump. The macros are `COLLISION_HIT`,
  `COLLISION_DISTANCE` and `COLLISION_POINT(i)` (`game/collision.h`). Example:
  `Collision_TestSegmentCylinder` (`collision/segment_cylinder.c`).
- **Constant-address stores and record-pointer loads can be mixed on one scratchpad word.**
  Where retail stores a scratchpad word with its own `lui $1` and reads it back as `lui` plus an
  offset, write the store `*&REC->field = x;` and the read `REC->field` (the record pointer
  macro without `*&`). With a plain constant-address macro for both, cse makes one register for
  the address and the loop optimiser hoists it out of the part loop; the mixed spelling gives
  retail's two forms and drops the hoisted register. Both model strip draws
  use this for `SprGifArea.current_part`.
- **Refresh the packet table after the send.** In `Model_DrawTexturedStrips` and
  `Model_DrawOpaqueTexturedStrips`, set `buffers = gif_packet_bufs` before the part loop,
  start a packet through the local and send using the global. Assign
  `buffers = gif_packet_bufs` again after each DMA call. Without the
  second assignment the send-side address reloads at the call instead of
  before the strip loop, leaving both routines one word short. Compare
  the cached TEX0 against the dereferenced address of `strip.head->tex0.word`.
  A local holding the word itself exchanges the two loads' registers.
  A shared inline body taking the PRIM mask displaces the scratchpad base.
- **The particle timer test depends on the strip draw prototype.** Both
  strip draws return void. The two calls to `Model_DrawTexturedStrips` in
  `func_0010E690` use the implicit integer return form. The void prototype
  changes two words of the timer test after each call. The single call to
  `Model_DrawOpaqueTexturedStrips` uses its normal prototype.
- **A second copy of a hoisted global base comes from a local set inside the loop.** Retail's
  `daddu` copy of the `gif_packet_bufs` address before a strip loop (one copy for the packet
  start, the other for the send) came from `bufs = gif_packet_bufs;` written after the strip
  count is read, with only the packet start reading `bufs[gif_packet_index]` and the send left
  on the global. Example: early drafts of the two fog draws (59 to 57, 69 to 67).
- **Test a table entry before reading it into a local.** `if (tracks[slot][i].part_index ==
  0xFFFF) continue; index = tracks[slot][i].part_index;` (the entry read twice in the source)
  gives retail's register for the test and the copy after it; reading into `index` first and
  testing the local moves both. Example: early drafts of Model_DrawLitTexturedStrips and Model_DrawProjectedStrips (300 from
  340, 43 from 45).
- **Long VU0 blocks in a loop: the number of asm statements changes the schedule.** The light
  loop of Model_DrawLitTexturedStrips came closest written as four or
  more asm statements (353 as one block, 343 as two, 340 as four). Join them with `;` in the
  macro: a `do { } while (0)` around the statements changes the code.
- **A counter that crosses calls takes a saved register for every use.** Model_DrawSkyStrips reused
  its projection counter for the strip vertex count; the inner loop then ran on a saved register
  where retail uses a temporary. A separate variable for the inner count gave retail's
  registers (33 to 17).
- **Stepping a union cursor keeps the load and the pointer step apart.** Walking a data block
  with a union of record pointers (`ModelOmdCursor`: `cursor.parts++` to skip a record, then
  `cursor.parts->part_count`) gives retail's separate load and `addiu`; a `u8 *` set to
  `data + 8` folds the offset into the load. Example: `Model_ParseOp2` (`gfx/model_load.c`).
- **Copies of one pointer stay apart when the copy outlives the original.** cse names a class
  of equal registers after the member whose last use comes latest, and every read in the block
  goes through that one. `Model_ParseOmd` (`gfx/model_load.c`) keeps the data pointer, the
  union cursor and the header pointer in three saved registers, with the header read through the
  cursor and the cursor stepped in place: that comes from ending with `cursor.byte = data +
  header->total_size; return cursor.byte;`, which makes the cursor the last-used copy. With
  `return data + header->total_size;` the parameter outlives both copies, cse folds them into
  it, and gcse then rewrites the cursor steps from the parameter (37 of 75 off, 70
  instructions). `Model_ParseOmdKeepPartDefs` (same unit) is the same.
- **An unused return value still moves the registers after the call.** The part loops of
  `Model_ParseOmd` and `Model_ParseOmdKeepPartDefs` call `ModelXform_BuildPartMatrix`, which
  returns nothing, as if it returned an `int` (`CALL_UNPROTOTYPED`, as in
  `effect/particle_draw.c`): with the `void` prototype the loop test after the call takes `$2`
  where retail takes `$3`.
- **A loop bound re-read through the array gives the reversed counter and a second read.**
  Writing the inner bound as `model->part_defs[i].strip_count` (not through the `part` local)
  gave retail's countdown and its second read of the count. Index into `model->bones[i]`
  directly for retail's address-sum order; a `Bone *` local swaps the `addu` operands. Example:
  `Model_ParseOp2`, `Model_ParseTp2` (`gfx/model_load.c`).
- **A bit field of a member of an 8-aligned record is accessed as a doubleword.** Setting one
  bit of `sceGsClear.prim` (a bit-field record inside the 8-aligned clear packet) compiles to
  `ld`/`or`/`sd`; through a `sceGsPrim *` local it is `lw`/`ori`/`sw`, as retail. Example:
  `Display_Init` (`core/display_init.c`).
- **Stores of one value: the last source store comes first.** Chains of stores of the same
  register (the context-2 GS register words in `Display_Init`) come out with the last store of
  the source first; a search over source orders found retail's order.
- **A union local merges a halfword into a word.** `union { u32 bits; u16 held; } buttons;`
  assigned through `.held` and read through `.bits` gives retail's `and`/`or` merge of the
  pad halfword. A `u64 fbp = (u32)page;` local gives retail's `lwu` for the following
  `fbp & 0x1FF`. Example: `Debug_ViewFramePages` (`debug/frame_page_view.c`).
- **Two tests of one flags word fold into one mask unless they are split.** `!(flags & 1) &&
  !(flags & 0x20)` in one condition compiles to one `andi 0x21`; retail's two branches come from
  reading the flags into a local and testing bit 0 in its own `if`. Example: Stage_DrawOpaqueModels
  (near miss).
- **A loop guarded by an explicit `if (count > 0)` puts the index init after the guard.**
  `for (i = 0; i < count && !found; i++)` sets `i = 0` before the entry test, so the index
  cannot reuse the register of a value read before the test; retail's
  `if (count > 0) { i = 0; do { ... i++; } while (i < count && !found); }` sets it in the
  preheader, and a field read into a local at the top (`write = stream->stamp_write`) then
  shares the index register. Example: `MovieStream_IsStampAt` (`gfx/movie_stream_stamps.c`).
- **A folded value written as `x = c ? a - y : y;` is not the same as `x = y; if (c) x = a - y;`.**
  The if-assign form gives the copy and the folded value one pseudo, which shifts every later
  register by one and lets cse keep a -1 constant across the join; the conditional expression
  keeps them apart, and retail then rebuilds the constant after the join. Example:
  `Player_PoisonWobble` (`player/player_frame.c`, 16 off as if-assign).

- **A local that first holds the loaded value and then takes the result gives retail's copy.**
  `func_00142788` (`map/stalker_turn_speed.c`) clamps a speed and returns it; retail stores and
  returns a `mov.s` copy of the clamped value. Written `current = *speed; value = current + ...;`
  (clamp `value`) `current = value; *speed = current; return current;` it matches; storing and
  returning `value` directly, or copying it into a fresh `result` local, stays 3 instructions off.
- **One local reused for a second integer value can give retail's register.** `func_00115408`
  (`gfx/model_packet_effects.c`) converts a wave index from a float and adds it to the table
  phase. Assigned to the same local that held the frame angle (`angle = (sq[0] + sq[2]) /
  180000.0f * 2048.0f;`) the conversion lands in retail's register; the conversion inline in
  the index, or in a separate local, stays 2 off.
- **A two-store zero chain fixes the order of a byte and a halfword store.** `func_00144718`
  (`enemy/hover_patrol.c`) clears `step_timer` and `hit_flag` after a call: written
  `ctrl->step_timer = ACTOR_WORK(ctrl, ActorWorkAnchor)->hit_flag = 0;` retail's `sb` comes
  first and the `sh` fills the delay slot; separate statements, or the chain the other way
  round, stay 2 off.
- **Where a store sits among independent statements can decide the store order of the tail.**
  `Particle_InitRingBurst` (`effect/particle_ring_burst.c`) stores `particle->timer` from the
  duration right after reading it; written at the end with the other tail stores, `sw timer` and
  `sb sub_state` come out swapped (all 5040 orders of the tail stores stay 2 off).
- **A buffer read through a `void *` and then viewed as its record keeps two copies of the
  pointer.** `func_001589C0` (`gfx/model_pack.c`) reads the pack header from disc into the
  pack and then walks it: `buf = data; CdArchive_ReadEntry(1, buf, 0, 1); header = buf;`
  matches, together with reading `count = header->count` after the entry list pointer is
  taken (so the load is shared with the first loop test). One `header` pointer for both stays
  13 off.
- **An array argument passed through a pointer local taken before the loop changes the stack
  slots.** `Particle_UpdateRingBurst` (`effect/particle_ring_burst.c`) passes its size vector
  to `Particle_Spawn` in a loop; with `size_vec = scale.vec;` before the loop and `size_vec` in
  the call the spilled addresses take retail's slots; `scale.vec` in the call swaps two slots,
  and the pointer set earlier (before `Vector_Copy`) is 29 off.
- **Reading a field into a local early in a block can move a store ahead of it.**
  `func_00132A08` (`entity/debug_mode.c`) sets up the debug animation viewer: with
  `slot = actor->anim_bank->active_slot;` read before the camera save and the `step_state`
  increment, and `clip = slot` stored later, the whole init block takes retail's order; the
  read written inline in the `clip` store stays 8 off.
- **A compare on a copy of the value can pick the register.** `func_00110C00`
  (`core/time_of_day_light.c`) advances the game clock: `delta = now; if (delta < target)
  delta = target - delta; else delta = 86400 - (delta - target);` matches, the same compare
  on `now` stays 9 off.
- **A shared zero read back late keeps the float constants in retail's registers.**
  `func_0019B270` (`ring/wave_spell.c`) reads the zero it reuses back from the particle record
  just before its first use, after the colour stores; read right after the store that sets it,
  the last block is 10 off.
- **A local that holds an intermediate before its own value can give retail's registers.**
  `func_00159600` (`effect/particle_spray.c`) computes `step_x = speed * cos_pitch; horiz =
  step_x;` before `step_x` takes the x step, and reads `pos_y = particle->pos[1];` before the
  signed step, as it does for x. The first change takes it from 11 to 3 off, the second to 0.
- **The same assignment in both arms of an `if` can give retail's registers where one shared
  assignment after it does not.** `func_00144520` (`enemy/hover_patrol.c`) picks the anchor
  as its target whether or not the beacon test runs the clamp: written `} else if (...) {
  clamp; target = ctrl->anchor_pos; } else { target = ctrl->anchor_pos; }` it matches; one
  `target = ctrl->anchor_pos;` after the inner `if` swaps two saved registers (14 off).
- **A compare bound held in an unsigned local keeps a mask the literal loses.**
  `func_00164198` (`sound/sound_bgm_volume.c`) tests the clock hour for night: with `u32
  last_day_hour = 11;` and `(hour - 6 & 0xFF) > last_day_hour ? 2 : 0` retail's `andi`, `sltu`
  and `sll` come out; against the literal 11 the compare folds to `sltiu`/`movn` (5 off), a
  `u8` copy of the hour drops the mask entirely (24 off), an `s32` bound is 1 off.
- **A field read into a local before an unrelated store moves a constant's setup.**
  `func_001608F0` (`effect/particle_bolt.c`) reads the bolt's palette mode into `mode` before
  storing the angle constant and passes `mode >> 4` to the first palette call; read inline in
  the call, the constant's `lui` is scheduled before the first call instead of after (16 off).
- **A global read in every test, not copied to a local, can be what retail did.**
  `func_001765B0` (`ui/menu_key_repeat.c`) tests `pad_buttons_held` against six masks; with
  the held buttons copied into a local first the copy takes a register that shifts everything
  after it (33 off, whatever the declaration order); reading the global in each test matches.
- **A one-element array cleared by a loop over its size can be what retail compiled.**
  `Actor_InitCtrl` (`entity/actor_ctrl.c`) sets the controller's voice id with `for (i = 0;
  (u32)i < sizeof(ctrl->voice_id); i++) ctrl->voice_id[i] = 0x50;` on a `u8 voice_id[1]`
  member, next to the same loop over `channel_anims`; a plain store of the byte schedules the
  block differently. The other users read `voice_id[0]` and build the same.
- **An `int` scaled by a `double` literal converts before the widening.**
  `Particle_BurstVortex` (`effect/particle_vortex_burst.c`) writes `(f32)value * 0.5 + 1.0`
  into a float: retail converts the byte to single, widens it, and does the arithmetic in
  double, which is what this form compiles to.
- **A flag's type can fix the saved-register order.** `WingFlyer_FlyStep`
  (`entity/wing_flyer.c`) keeps a `u8 toward_target` flag; as an `s32` the same code takes its
  saved registers in another order.
- **Two constant-1 flag stores come out in reverse source order.** `Sound_StartSeVoice`
  (`sound/se_voice_start.c`) writes `slot->active = 1; slot->playing = 1;` in each started
  case; the two stores come out in the reverse order, as retail has them. This confirms the
  reverse-order rule for independent constant stores (last section) under this toolchain.
- **One local for a choice, then a single call, where retail has one call site.**
  `Sentinel_TurnAndHop` (`model/sentinel_turn.c`) picks the turn animation into `anim` in
  each branch and calls `entity_motion_op_b540` once after them; a call in each branch is a
  different layout.
- **A block of independent setup stores can need a search over orders.**
  `Player_StepFreeFlyCamera` (`player/player_control.c`) clears the move bits and sets four
  speed fields at its start; of the 720 orders of its six opening statements, the one that
  gives retail's schedule is `held = pad_buttons_held;`, `unk_C4 = 0;`, then `cam_vec_a[0]`,
  `cam_vec_a[2]`, `cam_vec_b[0]`, `cam_vec_b[1]`. A short script that writes every order and
  builds each finds it in minutes.
- **A flag or-ed after an `if` block can fill the branch delay slot.**
  `Spell_CheckHits` (`item/spell_hit_test.c`) writes `if (menu_spell_apply_actor_damage(...))
  { ... } result |= 0x200;`; retail's `ori` sits in the delay slot of the branch around the
  block.

- **Reads of a local whose address escaped are not moved past stores through a pointer.** A
  local array handed to an asm block (or to any call) may alias every `f32 *` store, so
  `uv[0][0] = refl[0][0] * r + 0.5f; uv[0][1] = refl[0][1] * r + 0.5f; ...` reloads and computes
  each value between the stores. Where retail loads all the inputs first and then stores, the
  source computed every value into locals before the first store (early Model_DrawEnvironmentMappedStrips draft, 386 to
  379).
- **A `static inline` function's pointer parameter becomes a register of its own; an array read
  straight off the stack pointer was written in the caller.** Inlining copies every argument into
  a new pseudo, so a caller's local array passed to an inline helper is read through
  `daddu $n, $29, $0` and `0($n)`. The Hud_DrawSolidRectangle draft (message window fill) had that copy
  for its colour array while retail reads `0($29)`..`0xC($29)` in the vertex loop; with the packet
  code written in the function, an `area = SPR_GIF_AREA` local used for the tag stores and for
  the cursor read and store inside the loop (retail's in-loop `lui` load and `lui $1` store;
  through `SPR_GIF_AREA->` loop.c hoists both addresses) and `vert = verts;` before the loop (one
  stepped vertex pointer; `verts[i].x` makes one per member), every register came out as retail's
  (68 to 30 of 143, the rest schedule).

- **The order of a prototype's pointer and float parameters changes only the callers.** With
  the EABI, float arguments and pointer arguments take separate register sequences, so
  `f(f32 *a, f32 *b, f32 r, f32 h, ...)` and `f(f32 *a, f32 r, f32 h, f32 *b, ...)` give the
  callee the same registers and the same code; the caller evaluates its arguments in the new
  order, which moves its loads. `core_w45_d_cylinder_cylinder` declared as `(base, radius,
  height, other_base, other_radius, other_height)` builds the same callee and the same
  `core_w33_i.c`, and makes the call sites of the func_00121720, func_0011CF80 and
  func_0011D9E0 drafts schedule as in retail (func_0011CF80: 137 to 124 aligned); the same holds for `Collision_TestCylinderTriangle` declared `(a, b, c, pos,
  radius, height)`. When a call site's argument loads are the only difference, try the
  parameter orders that keep every type in place.
- **A plain transfer wait affects earlier instructions.** The first wait in
  `Texture_LoadTm2` and `Texture_UploadUiPage` uses the condition from
  `GS_WAIT_TRANSFER_IDLE` directly. The wrapper changes the order of the image argument
  loads in the former and exchanges two instructions in the prologue of the latter.
  `Texture_LoadTm2` also reads the two dimension shifts into locals before setting up the
  transfer. Passing the shifts directly exchanges the TBW and PSM extracts.
- **Cursor advances can belong in both arms.** `Model_ApplyPointLight` advances both the
  source and destination vertices in the copy arm and in the light-addition arm. Sharing
  both increments below the conditional puts the third argument move into the delay slot
  of `Vector_Add`. The duplicated advances put the source increment there.
- **A guarded post-tested loop can change just two instructions.**
  `Model_CopyDrawPacket` clears the mesh index before saving the start pointer, tests the
  mesh count and walks the packet with a `do` loop. A `for` loop instead puts the index
  initialisation in the delay slot of the count test, exchanging it with the pointer copy.
  The size in words uses signed division. Unsigned division loses four instructions.
- **Indexing parallel arrays keeps the floor probe inside the loop.** In
  `Collision_FindPropFloors`, access the floor, landed and skip arrays with the same
  forward index. Set the prop cursor from the saved base after the transform loop.
  `Collision_SetActorFloorHeights` also needs the indexed accesses in its last loop. The
  usual prototype for `Memory_ZeroWords` changes three words in that function, and in
  `core_w32_d_reset_stage_and_spells` the ordinary prototype of
  `Collision_SetActorFloorHeights` changes two. Both use the implicit integer return form.
- **The order of projection arithmetic matters.** `Collision_TestCylinderTriangle`
  takes the horizontal component and its negative after the small-direction test. Computing
  the projection as a running sum followed by a multiply keeps the same register through
  all three steps. The vector macro stores the unit normal both locally and in the shared
  collision result.
- **Two HUD primitives share the scratchpad read constraint.** In `Hud_DrawShadedTriangle`
  and `Hud_DrawGrayRectangle` the plain cursor and vertex loads change six instructions.
  Using the void prototype for `GifDma_SendSprChain` changes three around the packet index
  toggle. `Hud_DrawGrayRectangle` also needs the implicit integer return form for
  `GsState_SetAlpha` before building the two corners.
- **The stage draw calls have separate prototype requirements.** In
  `Stage_DrawRippleOverlay`, the ordinary prototypes of the matrix builder and light
  packet sender each change two words. In `Stage_UpdateOrbDisplay` the packet sender
  changes three. The latter also needs fresh fog colour reads for each clear buffer.
- **A pointer local set inside a loop carries a second copy of a global's address.** In the
  Collision_CheckWeaponHits draft (`PlayerRenderWork *prw = &player_render_work;` right before the per-actor
  bit test, then `&prw->swing_hit_bits[i / 8]` and every `prw->model_data` read in the loop),
  retail's `lui`/`addiu` inside the loop and its own register come out (112 to 72 aligned),
  while the prologue keeps its reads through the global. Using the local for only some of the
  reads is worse: the address then merges with the global's.
- **An inline helper that returns `bool` materialises the result.** In the Model_NumberParts
  drafts a `static inline` test returning the comparison is computed into a register with
  `movz` before the caller branches on it; retail branches directly, so the test is written in
  place.
- **Constant addresses used inside a `static inline` are not hoisted out of the caller's
  loop.** In the Model_DrawLitStrips draft the loop optimiser hoists a scratchpad address per loop
  into a register (a movable: threshold x savings x lifetime reaches the loop's size), where
  retail rebuilds it at each access. With the vertex copy and the GIF tag copy written as
  `static inline` helpers that use `*&SPR_LIT->...` inside, the addresses are built at each use
  as in retail (80 to 35 on the aligned diff, same length). It did not keep a float constant
  inside the Collision_FindPropFloors drop loop.

- **The stage allocator has four calls to the same clear routine.** In
  `Stage_AllocateModelSlots` the usual `Memory_ZeroWords` prototype changes four
  instructions at each of the first three calls. The final call agrees with the
  normal declaration. Keep the implicit integer result only at those first three.
- **Shadow scales are passed as doubles at this call site.** In
  `Stage_DrawActorShadows`, declaring either `Model_IsBeyondRangeXZ` or the
  shadow draw with its float parameter changes the generated call sequence.
  The calls here use default float promotion. The scale test uses negative zero
  from small data. The two descending scans are post-tested.
- **The weapon trail is indexed in two orders.** `Player_StepWeaponModel` stores
  the two points through an indexed frame. When filling the particle parameters
  it adds the byte displacement to the base address in the opposite order.
  Indexing the frames directly in that block reverses one addition. The ordinary
  prototype for `ModelPacket_BindBoneMatrices` changes four words.
- **The two forge rolls have different selection loops.** `RingForge_RollFromTrios`
  walks the second set as three entries indexed from the fourth slot. A pick in
  each set has a positive total weight as a precondition, with all weights
  nonnegative. Its six intervals then cover all possible rolls. Initialising
  the two choices ahead of time changes the register spills. In
  `RingForge_RollFromPool` both choices start at zero and share a weight array.

- **Alternating the cursor and the pair pointer affects the GIF stores.**
  In `GsState_SetStageDefaults` and `GsState_SetBlackFogDefaults`, use a pair pointer
  for the first ALPHA block, write the second through the cursor and return to the
  pair pointer for TEST and FOGCOL. Keeping a single pair pointer folds the advances
  into offsets. For the stage colour, load the components into signed words and
  widen them before shifting. Unsigned loads directly into 64-bit expressions give
  `lwu` where retail has `lw`.
- **Reuse the colour index for the ring slots in `StatusPanel_DrawAttributes`.**
  Keeping the row offsets for the empty slot, element columns and icon separate
  reproduces the stack layout. This function and `StatusPanel_DrawElementRow`
  share the element label initialiser. The second function still copies the labels
  when the badges are drawn without text.
- **The entry card and the ring detail screen share their digit strings.**
  In `StatusPanel_DrawEntryDetails` the formatted MP draw belongs inside both
  branches. The compiler merges the calls. Giving the spell description call
  the ordinary prototype of `Hud_DrawSmallTextWithColor` changes two words.
  In `RingMenu_DrawRingDetails` the ordinary prototype of `Hud_DrawText`
  changes four words around the ring type label. The alpha setup in both uses
  the normal prototype.
- **Two enemy updates depend on scalar reuse.** In `HoverFlyer_TrackTarget`
  the forward speed local is reassigned from the random step call. This keeps
  the two loads of 0.2 separate. In `Stalker_ScaleTurnSpeed`, assigning the
  clamped value back to the initial speed local before storing and returning
  it reproduces the final store.

- **Both VRAM copies need explicit pointer addition.** In `GsVram_CopyRect`
  and `GsVram_CopyRectReverse`, write the GIF tag and the register pairs
  through the same `GsAdCursor`. Advance its pair member with explicit
  addition after BITBLTBUF and TRXDIR. Replacing those additions with
  a postincrement and a compound assignment shortens each function by four
  instructions. The transfers and the three neighbouring scroll routines
  reproduce 450 instructions together.

- **The volume slider has two coordinate scales.** In `SoundMenu_DrawVolumeBar`,
  compute all four pixel coordinates of each rectangle before multiplying each
  by 16. This keeps the saved colour and texture pointers in the expected order
  without taking the address of a parameter.
- **The collection screen uses an implicit integer return at three sites.**
  In `RingMenu_UpdateCollection` the ordinary prototype of `item_act_g_play_cancel_sfx`
  changes six words leaving the detail view and five opening it. The normal
  prototype of `item_act_h_draw_text_fmt_b` changes three at the Back label.

- **A two-branch TEX0 selection retains the frame test.** In `Screen_DrawAfterimage`,
  both branches start from the second frame buffer's TEX0 value. The even frame
  clears the texture base field. Moving the common value before the test replaces
  the branch with a conditional move and changes 50 of the 58 instructions. The
  normal prototype of `GifPrim_DrawNearestSprite` works here.
- **The spell ID read by the player is unsigned.** `Player_UpdateControls` reads
  `SpellParams.spell_id` with a zero-extending halfword load. The two calls to
  `effect_w29_b_spawn_spell` pass that promoted value without a signed conversion.
  Changing the callee's signed parameter to unsigned changes its code and four
  other callers. Only the two player calls need the promoted form. Calling
  `ModelAnim_SelectClip` with its ordinary void prototype changes two words
  around the bone index load.
- **Pressure reads affect the controller switch.** In `Player_UpdateControls`
  the source order is forward, back, turn right, turn left, left, look up, right,
  look down. Each layout divides the readings by the same sensitivity value.
  A separate loop index for model setup and the second cast keeps the slot
  index available for the early ring scans.

- **Use a fresh position pointer for each axis in the two orb phases.**
  `Particle_GatherOrbGroups` and `Particle_MergeOrbGroups` update three
  coordinates using separate scoped position pointers. A shared pointer
  collapses the independent base reads. The first phase also needs its
  slot array base inside each scope.
- **The icon signature is four characters and a terminator.** In
  `McSave_BuildIconSys` the aligned four-byte copy expands to a word
  load and store when the source of `memcpy` is the literal. Read the
  terminator through a local pointing at that same literal and write it
  into the first byte of `Reserv1`. A five-byte copy uses a signed byte
  load. The VU0 vector members give `sceMcIconSys` the quadword alignment
  needed for both the 244-word clear and the 976-byte write.
- **Reduce the yaw inside each steering case.** In `OrbStalker_StepTowardGoal`
  the inline wrap keeps the raw angle local to that arm. A shared function
  variable lengthens the reductions. Computing the two thresholds as
  degrees times PI divided by 180.0f preserves the widened values. Multiplying
  by a precomputed radians-per-degree constant rounds one float step lower.

- **The port toggle stays inside each directory result arm.** In
  `McSave_WatchPorts` put the operation reset and port change in each arm and
  leave the sequence increment after the join. Hoisting the first two statements
  into that common tail changes eight instructions, including the address used
  to update the sequence.
- **Both stage passes receive a stage ID from `main`.** They read the global stage
  state internally. In `Stage_DrawOpaqueModels` one forward counter shared across
  the outer scans and a second across the part loops let the compiler reverse only
  the unobserved counters. The ordinary light matrix builder prototypes change
  three words at each of four sites. The other two calls retain their prototypes.
  The stage hook at 0x128EB8 needs the implicit integer result for the model draw
  before reloading the part count. Both model draw routines receive a mode and
  the textured variant a TEX0 value. The functions overwrite the extra arguments.
- **The second stage pass reuses the same two loop indices in opposite roles.**
  In `Stage_DrawTranslucentModelsAndOverlays` the outer model index becomes
  the inner fade index. The part index becomes the outer fade index. Of the 31
  candidate calls, 15 need the implicit integer result. For both untextured
  fades the UV arrays and TEX0 words have no preceding write in the retail
  frame. The packet builder still copies the two register values. Initialising
  the two texture words changes 63 instructions.
- **The model part search narrows the index in different places.** In
  `Model_FindActivePart` return the matching index as a halfword from inside
  the loop. The version inlined by `Particle_InitPartCycleFlipPitch` needs a
  halfword result type. Sharing the narrower wrapper adds a branch in the
  standalone function. `Model_NumberPartsInline` tests the marker through
  its byte pointer before the direct range checks.
- **The two flight updates use a partial horizontal step.** In
  `Particle_UpdateFlyFade` and `Particle_UpdateFlyGrow`, form the horizontal
  speed in the X step, derive the Z step, then multiply X by the yaw sine.
  This orders the cosine address calculation ahead of the two shifts.
- **The list renderer needs the row displacement just after the bounds check.**
  `RingMenu_UpdateItemList` computes the number displacement as 14 times the row
  plus two, then advances the row before the item index. The ordinary prototype
  for `item_act_g_play_cancel_sfx` changes the confirmation and cancellation
  paths, both vertical moves and the two quantity decrements. The increment
  paths retain the prototype.
- **Read the timestamp count before the write index.** `MovieStream_GetStamp`
  reads both before the guard. Reversing them changes nine words and delaying
  the write index until inside the guard changes six. The index expression
  and final removal count still read the live queue count.

- **The static clip loop reads the bank from the model.** In
  `ModelAnim_BindStaticClip` using the saved bank pointer for the entire loop
  loses the second track base after the keyframe block. Read both the tracks
  and the active slot through the model. The prologue needs the volatile clip
  count read before the volatile store of the fixed bone pointer. With ordinary
  accesses the store moves ahead of the count load.
- **Colour chains inside both branches keep the ember's fade arithmetic separate.**
  In `Particle_UpdateFloatEmber` assign all three colour components in each
  branch. A common assignment at the join changes the multiply and divide
  placement. The rise increment is a double literal.
- **Keep the float conversion in the selected branch.** In `Script_EvalAssignment`
  converting only the floating result with `Script_FloatBitsInline` eliminates
  a copy before the conditional move.
- **The stage walk shares one forward index across its inner loops.**
  In `DebugPage_RunMode` each block reads its own part count before entering
  the loop. The table dispatch is also checked against the linked read-only
  data. Comparing the function's text alone missed an incorrect case label.

- **Frame-loop entry affects the two work structure addresses.** In `main`,
  the card check, title, menu and load retry paths branch back to labels.
  The frame loop starts at the delay decrement and the buffer swap. Entering
  a post-tested loop by a jump gives it a second entry, and ee-gcc skips the
  loop optimisation that hoists the address calculations. The stage passes
  receive the current stage ID. The ordinary void prototype of
  `Stage_BeginPlay` changes two instructions in the next voice stream check.
- **Untextured shadow strips need the vertex cursor between the tag stores.**
  In `ModelShadow_Draw`, write the count, advance to the strip vertex, then
  write the primitive word and initialise the packet pointer. The two matrix
  builders and the scratchpad DMA sender use the implicit integer result at
  the marked calls. The default prototypes change the register used for
  the count or the packet buffer index reload.
- **The projection batch keeps the first X test above the loop.**
  In `ModelCull_AllVmdPointsOutside`, both loops share the projected points
  base. The three-point VU0 macro omits a global memory clobber, and the
  compiler hoists the first X test as it does in the executable. The indexed
  bounds helper keeps the other scratchpad accesses inside the loop.
- **The shadow texture coordinates reuse menu storage.**
  `ModelShadow_ProjectOntoSurface` uses the same base for projected texture
  vectors that `RingMenu_Run` passes to the menu initialiser. Computing the
  shadow and bone matrix product before setting up the screen and texture
  pointers gives the retail stack size. The colour initializer emits the
  sixteen bytes at 0x354180.
- **Seek wrappers preserve the call and epilogue.** In `CdArchive_SeekSector`
  and `CdArchive_SeekEntry`, calling `sceCdSeek` directly produces a tail
  jump. The implicit form retains the call. `Sound_PlayStreamedChunk` supplies
  the sector to the first wrapper using the file's first sector plus the
  stream offset. The wrapper passes that argument through unchanged. The
  direct call to `sceCdInit` in `save_card_b_cd_init` also becomes a tail jump.

### Inline asm

Game code holds asm only as header macros (AGENTS.md rule 23): the VU0 macros of
`game/math.h`, and one named non-VU0 exception, `EE_PREFETCH(hint, addr)` in `ee_cache.h`,
which emits the R5900 cache prefetch `pref hint, offset(base)` that C cannot produce
(provisional, pending the maintainers' decision: [PLAN.md](PLAN.md), open decision 2).
`tools/lint.py` (`asm_in_h`) accepts it by name and nothing else that is not VU0. The address
is an `"m"` operand, so gcc folds the offset into the instruction; retail always uses hint 0:

    do {
        EE_PREFETCH(0, src + 3); /* pref 0, 0x30(src) */
        Vu0_ProjectToScreen3(dst, dst + 1, dst + 2, src, src + 1, src + 2);

`Model_ProjectVertices` (`gfx/model_strip_draw.c`) matches with it exactly as with its old
`__asm__ volatile("pref 0x0, 0x30(%0)" : : "r"(src))` statement in the `.c`. The macro is not
`volatile` and clobbers nothing, like the VU0 macros in a `static inline`; like any `asm`
statement it counts as one instruction for the short-loop padding above.

### SDK units (ee-gcc 2.9-ee-990721, `-O2 -G 0`)

- **INCLUDE_ASM works in `src/sce` units** as in game units (the assembler searches `asm/`
  for every unit). `libmpeg/mpc_mc0.c` keeps `_motionComp0` and `_getAllRefs` as asm around
  the C `_getRef0`, and the ROM matches.
- **Global allocation order follows reference counts.** Among pseudos that live across calls,
  the one with the higher `floor_log2(refs) * refs / live_length` (the `.lreg` dump prints
  "used N times across M insns") gets the lower callee-saved register. Two ways it showed:
  `sceCdReadChain` (`libcdvd/cdvd_readchain.c`) matches only with a `default:` arm that sets
  `size = 2048` itself instead of sharing case 0, which swaps `$18`/`$19`; in `_printf`
  (`libkernl/kprintf_printf.c`) the `%s` arm walks the string with the same pointer the
  number arms print from, and that pointer then outranks the 64-bit value.
- **Reorg fills a conditional branch delay slot from the fall-through path only with an
  instruction that cannot trap.** A load in the delay slot of a branch was before the branch
  in the source: `_printf` reads the second width character before testing the first.
- **`x = a; if (c) x = b;` becomes `movz`/`movn`; an `if`/`else` of two stores stays a
  branch,** with the first value moved into the delay slot (`_printf`, hex digit).
- **A `for` loop sets its pointer before the entry test.** To get the pointer set after the
  test (retail: test, then the copy), write `if (n > 0) { q = pad; do ... while (--n > 0); }`
  (`_printf`, zero padding).
- **`&buf[31] - n` folds to `sp - (n - 31)`.** Going through a pointer variable
  (`fill = &buf[31]; pad = fill - n;`) keeps `addiu $2, $29, 31; subu` (`_printf`).
- **A value read into a local in an earlier statement is loaded first.** `_decMB0`
  (`libmpeg/mpc_decmb0.c`) reads the picture type into `ptype` before reading `IPU_CTRL`.
- **A loop label ends the stretch cse works on; an `asm` block does not.** `sceSifInitRpc`
  (`libkernl/sifrpc_init.c`) disables interrupts with the C-loop form
  `do { di; sync.p; mfc0 } while (status & 0x10000)`. Written as one `asm` block (loop inside
  the asm), cse shares the constant 1 of three stores across the call that follows, and 28 of
  100 instructions differ.
- **`-fstrict-aliasing` is on at `-O2`,** so stores through one type and loads through another
  can be reordered (`sceSifCallRpc`, `libkernl/sifrpc_callrpc.c`).
- **A bitfield in an `aligned(64)` extern is written as its whole doubleword** (`ld`, `and`,
  `sd`), not as a word (`sceSifResetIop`, `libkernl/iopreset_reset.c`).
- **This cc1 rejects `-fsched-verbose=N`;** `-da` works and writes the `.lreg`, `.greg`,
  `.sched`, `.sched2` and `.dbr` dumps.
- **A `switch` over a few small values compiles to a compare tree; a chain of `bne` tests is
  an `if`/`else if` chain.** `Sound_UpdateBgm` (`sound_bgm_cycle.c`) tests mode 1, 2, 0 with
  `bne`, `bne`, `bnez` and matches only as `if (mode == 1) ... else if (mode == 2) ... else if
  (mode == 0)`; written as a `switch` the same cases become `beq 1`, `slti 2`, `beqz`. The
  blocks of a `switch` are laid out in source case order, not in the order of the tests.
- **A byte read through `lui`/`%lo` is not a scalar extern.** Under `-G 8` an `extern u8` is
  read `$gp`-relative; retail's `lui` + `lbu` of the hour at 0x1F65EB means a member of a larger
  object. Declared as `GameClock.hour` (`game_clock_state`), `Sound_UpdateBgm` matches.
- **A loop over an array that copies the base into a local first recomputes the base each
  pass before the index shift.** `Sound_UpdateSeVoices` (`sound_se_update.c`) matches with
  `slots = se_voice_slots; slot = &slots[i];` in the loop body; `&se_voice_slots[i]`,
  `se_voice_slots + i` and `i + se_voice_slots` all shift the index first.
- **A `void` callee that the caller saw returning a value is the implicit-`int` case again,
  and the callee's own body decides; the call goes through `CALL_UNPROTOTYPED`.**
  `Ui_InitImageTable` (`ring_menu.c`) matches only as a `void` function with no `return` (any
  `return` statement moves its registers, 10 of 17 differ), while `Boot_LoadCommonArchive`
  (`boot_data.c`) differs in 4 of 57 when it calls the `void` prototype; it keeps a file-local
  `s32` declaration (it needs nothing else from `ui.h`), and `CALL_UNPROTOTYPED(s32,
  Ui_InitImageTable, (u8 *))(...)` gives the same code. `Sound_ClearSeVoiceSlots` returns
  nothing, but `Sound_InitAudioNoReverb` (`sound_reinit.c`) and `Sound_FreeStageBanks`
  (`sound_stage_banks.c`) match only calling it as `s32`; both need `game/item.h`, which holds
  its `void` prototype, so they write `CALL_UNPROTOTYPED(s32, Sound_ClearSeVoiceSlots,
  (void))()`. The macro casts the function
  to `ret (*)params` through `void (*)(void)`: ee-gcc still emits a direct `jal` and the same
  code as the implicit-`int` call, and clang `-Wall -Wextra` (`-Wcast-function-type-mismatch`)
  accepts it, which a direct cast from `void (*)(void *)` to `u8 *(*)(void *)` is not.
  An unprototyped `ret (*)()` would also work for the period compiler, but clang warns about
  passing arguments through it.
- **A constant stored in a loop can be loaded before the loop counter only through a local.**
  `Sound_FreeStageBanks` (`sound_stage_banks.c`) and `Sound_FreeStageBgm`
  (`sound_bgm_release.c`) clear `seq_ids[i] = -1` in a `for (i = 3; ...)` loop; retail loads
  the -1 before `i = 3`. Written with the literal, the two swap (2 instructions differ; `for`,
  `do`/`while` and counting up all do the same); with `none = -1;` assigned right before the
  loop and stored, they match. Declaring the local with its initialiser at the top instead
  changes the whole allocation (97 of 110 differ).

- **A store that retail makes after a call comes after the call's statement.** Two stores to
  different fields after the same call can swap in scheduling, but neither crosses the call: in
  `BoundSpell_Hold` (`bound_spell.c`) retail sets the extra colours and `unk_10` after the
  `rand()` of `extra.unk_00`, so `unk_00 = rand...;` is written first and the colours after it
  (300 -> 5 instructions differ; the last 5 were the param store order, closed by perm25.py).
- **An angle turned into a `sin_cos_table` index in place keeps it in its own register.**
  `pitch = -pitch * 4096.0f / TWO_PI; idx = (s32)pitch & 0xFFF;` makes gcc negate, scale and
  divide in pitch's register; `idx = (s32)(-pitch * 4096.0f / TWO_PI) & 0xFFF` uses a temporary
  and changes the number of saved FP registers (BoundSpell_Fly in `bound_spell.c`: frame 0x120 vs
  retail's 0x130 until written in place).
- **`addiu -lo; sltiu (hi - lo)` on a signed int is a closed range written out.**
  `RingSeal_EmitRestrikeGlows` (`seal_effects.c`) matched with `else if (timer >= 0x20 && timer
  < 0x60)` and `else if (timer >= 8 && timer < 0x20)` after a `timer >= 0x60` test, though the
  upper bounds are already implied (the shorter form was not tried).
- **Sibling emitters share their store order.** `RingBind_EmitStarBurst`,
  `RingBind_EmitFinalStarBurst` and `RingSeal_EmitStarBurst` were each 2 off in the same two
  stores; one 120-order search on one of them (particle parameters in field order: life, fade,
  unk_0C, unk_08, ctrl, then the float extras) closed all three.
- **A literal `-0.0f` is its own constant.** gcc does not fold it into `0.0f`/`$0`: it emits
  the word 0x80000000 as a data constant and loads it with `lui`/`lwc1 %lo` (the
  `effect_particle_extra.color[0] = -0.0f;` stores of the RankSpell_EncircleTarget and GroundSpiral_Update drafts
  give retail's `lwc1 %lo(D_0035C374)` / `%lo(D_0035C378)` form; both functions are still asm,
  so the constant's placement is not gate-proven yet). A `-0.0` word among a unit's constants
  is a `-0.0f` literal, not a named extern.
- **A literal zero next to a reloaded zero gets its own register.** `func_001B30D8`
  (`faction_bolt_spell.c`) stores `effect_particle_extra.unk_04 = 0.0f;`, reads it back into
  `zero` for two stores and a palette scale, and writes the angle wrap with a literal:
  `rot[2] -= (rot[2] > PI) ? TWO_PI : ((rot[2] < -PI) ? -TWO_PI : 0.0f);`. gcc reuses `zero`'s
  register for the literal and copies it (`mov.s`) into a separate saved register before the
  loop; writing `zero` in the wrap drops that copy and one saved FP register (199 of 215 off).
- **`if (hit != 0) { switch (hit) { case 1: case 0x100: case 0x200: ... } } else { ... }`**
  gives retail's `beqz` first, the `0x100` / `< 0x101` tree after it and the switch body placed
  before the else body (`func_001B1248`, `scatter_spell.c`); one `switch` with a `case 0:`
  puts the zero test inside the tree (70 off).

- **A union member store has alias set 0.** One store in a loop made through a union member
  (`u.f = x` with `u` of a union type) makes gcc reload a `u16` member it read before the loop
  as in the earlier `ModelAnim_BlendToClip` experiments with `model->part_count`.
  The current implementation preserves the final count read without an
  overlay on the bone vectors.
- **Scratchpad words: one constant address per access, not a struct through a constant pointer.**
  `*(s32 *)0x70000098 = 0x41; *(s32 *)0x7000009C = 0;` (each in a header `#define`) gives
  retail's `lui $1, 0x7000; sw $2, 0x98($1); lui $1, 0x7000; sw $0, 0x9C($1)`;
  `((T *)0x70000000)->a = ...; ->b = ...` makes one `lui` base register that both stores use,
  and a global symbol at 0x70000000 is worse (`la` held in a register). Inside a `for` loop
  the per-address form is hoisted again (`lui`/`ori` of the full address before the loop),
  so retail, which recomputes them, probably had no loop.c loop there (`ModelShadow_Draw`).
- **Separate the animation and identity results.** In
  `Model_FindPartBone`, only the animated branch needs the local
  initialised to the requested part. The unsuccessful search returns
  the false result of the loop comparison. A distinct successful exit
  returns the bone index. Moving the initialisation outside the animated
  branch gives five differences. In `Model_CountMarkerStrips`, assigning
  the slot's byte offset before the missing-part test and the actual
  count after the scan keeps both outcomes defined. Returning the offset
  directly from the test changes 55 instruction positions.
- **A register copy of a pointer (`daddu $8, $7, $0`) that retail then uses in later blocks is a
  global or member read again in the source, not a local.** gcse replaces the second read with a
  copy of the first. `func_00127198` (`stage_actor_hooks.c`) writes every access as
  `stage_model_slots[n]...` (through a `slots` local, 247 of 261 differ; as global reads, 127)
  and `model->bones[n]...` in each arm (a `bones` local drops the copy in each arm).
- **A pointer global that each block reads again into its own local gives retail's
  allocation where one reused local does not.** `func_00128EB8` (`stage_draw_hooks.c`) walks
  `stage_model_slots` in five blocks; with `slots1 = stage_model_slots;` ... `slots5 = ...` read
  at the top of each block 9 of 655 differ (the rest was the loop counter); with one `slots`
  local assigned five times 85 differ (the live ranges join into one pseudo across all five
  blocks).
- **A wrap written in both arms of an `if` is cross-jumped and keeps the arms' constants.**
  The same `func_00127198` turns a prop's angle up in one arm and down in the other, then wraps it
  against PI. Retail stores the angle once at the join and compares with the PI and -PI the arms
  loaded: the wrap is written at the end of each arm. Written once after the `if`, loop.c hoists
  PI before the loop and reuses an earlier -PI through a copy (from 145 of 264 to 0).

- **A counter incremented in each arm of an `if` outranks one incremented once after it.**
  `Script_RunVmCommands` (`script/script_vm.c`) counts the active commands; retail keeps the
  count in the second saved register, ahead of the opcode pointer and the loop counter. With one
  `count++` after the dispatch it gets the last one (11 of 64 differ); written `if (opcode &
  0x8000) { count++; } else { dispatch; count++; }` it matches (with a `count++` in each of the
  three dispatch arms it outranks the command pointer instead). The references in the source
  set the allocation priority, before reorg duplicates the increment into the delay slots.
- **An operand loop indexed through the record keeps retail's address sums.**
  `Script_IssueCommand` (`script/script_vm.c`) reads the operands with
  `for (i = 0; i < count; i++) Script_ReadOperand(vm, code, &vm->cmds[slot].args[i]);`; with an
  `ScriptArg *arg` stepped through the loop the command address is formed once and the operand
  base from it (10 off), with the index gcc forms `vm + (slot * size + offset)` as retail.

- **`(void)&local` stops jump.c's conditional moves for that local.** `Damage_CalcAgainstActor`
  (`libdev/player_stats.c`) picks the element of the hour with six independent
  `if (hour >= a && hour < b) elem = k;`, six `movz` in retail. With `(void)&elem;` (added
  against a clang warning) every `if` became a branch (262 of 283 off): the address-taken local
  is not a plain register when jump.c turns `if (c) x = k;` into a conditional move. Without it
  the chain matches (clang does not warn here). The same function needed `abs()` for retail's
  `bgez`/`negu` and `bltzl`/`negu`, the attack read through the global in the loop
  (`spell_damage_attacker_buf.attack->power[i]`, hoisted by loop.c with its own `lui`), and one
  local reused for the stat, the scaled stat, the resistance root and the damage total.
- **`rand() % 256 <= chance - 1` is retail's `addiu -1; slt; bnel` status roll.** Written
  `rand() % 256 < chance` the compare is `slt r, chance` and a `beqz` (`Damage_CalcAgainstActor`,
  `Damage_CalcAgainstPlayer`).

- **A test retail repeats is a test of a narrowed copy.** `Player_UpdateElemPower`
  (`libdev/player_stats.c`) tests the accessory id (`lbu`) twice: `beqz` to the epilogue, then
  the copy in the delay slot and `beqz` around the bonus call. Written
  `if (id != 0) { s16 accessory = id; if (accessory != 0) ... }` cse cannot prove the second test
  equal to the first and keeps both; any spelling on the same `u8` (nested `if`, early `return`,
  a `u8` helper) folds them. The ring loop of the same function needs `s16 ring = rings[i];` in
  the loop body to load the id straight into the argument register.

- **Independent stores keep their source order in a set pattern.** The scheduler does not sort
  plain stores to one record by offset: when retail's byte or float stores come out in another
  order, reorder the source statements and test all orders of the run. Moving one statement
  can also swap the load order of a neighbouring copy. Example: `ScriptOp_TurnViewToPoint`.
- **A loop whose exit test comes first in retail, with the first test peeled, is a `while`.**
  Retail tests the first pass with constants folded (`bltz roll` with `lo = 0`) and then runs the
  body with the test at the bottom. That is the loop rotation of `while (!found) { ... }`. A
  `for (;;) { if (found) { ...; break; } ... }` is not rotated. If one exit must skip the store
  after the loop, use a `goto` past that store. Example: the pick loops of `RingForge_RollFromPool`
  (near miss).
- **A pointer local to a global keeps one base register across joins.** With
  `McSaveWork *work = &mc_save_work;` every access after a join goes through one register;
  written as direct `mc_save_work.x` accesses, the address is rebuilt with `lui`/`addiu %lo`
  after each join (gcse does not carry the `lo_sum` address over). Retail can mix both: the
  save state machine func_001C3118 (`mc_save_load.c`) reads most fields through `work` and clears
  `pad_0C` in every poll block, tests one slot and reads one sync result directly; the
  func_001C4118 draft needs the local.
- **A screen x written as `col * 32 + 0x50` is a giv of the counter; a position variable is
  not.** The strength-reduced giv gets its start value after the hoisted loop constants and can
  share a register with a value that is dead inside the loop; a `pos_x = 0x50; ... pos_x += 0x20`
  variable is set first and keeps its own register. The RingMenu_UpdateCollection draft went from 80 to 44
  of 676 off by dropping its position variable in four icon loops; the StatusPanel_DrawElementRow draft
  (exact) computes `x = pos_x + i * 56 + 48` in the loop body and places its text at `x - 28`.
- **Independent range `if`s become a `movz` chain; a `switch` with grouped cases a jump
  table.** Retail's `sltu`/`movz` run picking an icon per column (`col - 3` against 2 unsigned,
  and so on, then `col == 12`, `col == 13`) is `if (col >= 3 && col <= 5) icon = col + ...;`
  written six times without `else` (RingMenu_UpdateCollection draft).
- **A `?:` compared with a call result is computed into a local before the call.** In
  `if (poll() == (id == 127 ? 0 : id) + 300)` the call is evaluated first and the `?:` becomes a
  branch after it; every coordinate gcse hoists to the function entry is then set on three
  paths. `disc_id = id == 127 ? 0 : id;` before the `if` gives retail's `xori`/`movz` ahead of the
  call. The RingMenu_DrawRingDetails draft went from 455 to 355 instructions (retail 357) with it; the
  pixels-then-`*= 16` form of its sprite corners (see the gcse hash table fact) then gave retail's
  two y givs, and `CALL_UNPROTOTYPED` on two calls made it exact.

- **A callee that retail calls without a prototype changes the registers after the call, even
  when nothing reads its result.** Check every callee of a near miss with the implicit `int`
  form (`CALL_UNPROTOTYPED(s32, ...)`) before anything else. The collision pass func_00121720
  (`collision_queries.c`) went from 49 to 8 of 607 with `Player_FallToFloor` called that way; a
  local for the eye height read up front with the other stage reads, and the second vertex count
  as `n = hmd->vert_count; n /= 3u;` (one variable, so the load lands in the count's register;
  `3u` keeps retail's `divu`) gave the rest.

## Using the permuter

[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) rewrites a draft at random
(statement order, temporaries, operand order, declaration order) and keeps every variant that
compiles closer to retail. It finds register and scheduling ties that hand-written spellings
miss; it does not find missing code, a different callee or a different control flow. A setup
for this tree needs four files per function:

- **`base.c`**: the draft, with its header diff applied to a throwaway copy of `include/` and
  the headers under `src/` (never to the checkout), the function's `INCLUDE_ASM` lines removed
  (a draft that is only the function goes into its unit in place of its `INCLUDE_ASM` line).
  Preprocess with the period compiler itself, `ee-gcc -E -P -mips3 -EL -nostdinc` with the
  include order of `tools/compile_c.sh`, so that `__R5900` and the 64-bit `long` come out as in
  the build. Fix callee names the tree has renamed since the draft: a call without a prototype
  still compiles (`-Wimplicit-function-declaration` shows it) but is not the call the unit makes.
- **`target.o`**: `asm/funcs/<name>.s` assembled on its own with the game assembler (`-G 8`),
  reduced to the function's code with every relocated field zeroed (the low 26 bits for
  `R_MIPS_26`; the low 16 for `HI16`, `LO16`, `GPREL16` and `LITERAL`) and checked word for word
  against the retail `.text`.
- **`compile.sh`**: the game pipeline of `tools/compile_c.sh` for one file (the 991111 `cc1`,
  `-O2 -mips3 -EL -nostdinc -G 8 -fno-edge-lcm` or the unit's line in
  `config/game_cflags.txt`, the delay-slot-filling ee-as with `-G 8`, both under the
  `period_obstack` preload), then the same reduction as the target.
- **`settings.toml`**: `compiler_type = "gcc"`, the objdump `mips-linux-gnu-objdump -drz -m
  mips:5900`, and `[weight_overrides]` with `perm_remove_ast = 0` and `perm_remove_var = 0`
  (passes that delete code or merge variables produce programs that are not the function).

The permuter prints every candidate from its own syntax tree, and that printer drops an
`__attribute__` written after a declarator: `Uint128` loses `mode(TI)`, the `sceVu0FVECTOR`
family loses `aligned(16)`. The compile script must put those declarations back from `base.c`
before compiling. Check each setup by compiling the permuter's re-print of `base.c` (parse and
print without changes): it must give the same code as `base.c`. Prove the setup once on
matched functions: their base scores 0, and with two independent statements swapped
(`func_001152D8`, 2 instructions off) the score rises and the permuter finds its way back to 0
within a minute.

Run it with `--stack-diffs --no-ignore-branch-targets --stop-on-zero --better-only` (frame
offsets and branch targets count, so 0 means the same bytes apart from relocated fields).
About 20 minutes on 3 threads per function is enough to tell: the matches it found took 1 to
5 minutes, and a run whose best has not moved for 10 minutes rarely moves again. A lower
score is not always fewer differing instructions; compile the best candidate and count again
as `tools/match.py diff` does. When the best candidate carries a plausible change, write that
change into the draft and run again from it: `func_00159600` went from 11 to 3 off in the
first run and to 0 in under a minute from the new form.

**A winner is a lead, not the result.** Compare its function with the re-printed base, apply
each change on its own to find the one that carries the match, then write that change in the
style of [AGENTS.md](../AGENTS.md) in the real unit (role-named locals, no leftover
temporaries, no dead expressions), build, and commit it as any other match. When only a
construct the rules forbid carries it (an empty `do { } while (0);`, a statement with no
effect, a cast that hides the type), keep that form in the draft, say in its notes which
construct carries it, and leave the row to the maintainers (`exact, blocked by rule` when it
reaches 0). `func_00142788`, `func_00144718`, `func_00115408`, `Particle_InitRingBurst`,
`func_00132A08`, `func_00110C00`, `func_0019B270`, `func_00159600`, `func_00144520`,
`func_00164198`, `func_001608F0`, `func_001765B0`, `ListMenu_Update`, `ShopMenu_Run`, `func_001B19F0` (the four 1.0f scale stores as one chain
`scale.vec[0] = scale.vec[1] = scale.vec[2] = scale.vec[3] = 1.0f;`), `func_001C2448` and
`func_00121720` were found this way; the facts above say
what carried each.

## Carried over from another project: verify before relying on

These held for the ee-gcc units of the Shadow Tower Abyss decomp (ee-gcc 2.96 and 2.9-991111).
None has been checked under this toolchain yet. When one is confirmed by a build here, move it
up with its example function.

- Uninitialised globals are commons; the linker script lists `<obj>(.bss COMMON)` per object to
  keep link order. Explicit zero initialisers go to `.sdata`. Arrays and records align to 8.
- `-G 8`: a known-size extern of 8 bytes or less is gp-relative; an incomplete-array extern
  forces `lui`/`addiu`.
- Independent constant stores come out in reverse source order. Switch layout follows source
  order. `movz`/`movn` sense follows the ternary orientation. Reading fields into locals before
  a `switch` stops hoisted loads.
- `LC_ALL=C`, the `period_obstack` preload, 32-bit glibc 2.42 or newer, and no spaces in the
  checkout path are needed for the period tools to produce the same output.
- When a function resists, compare RTL dumps (`-da`, `-fsched-verbose-6`) instead of permuting
  blindly.

## Stage loading, animation and menu checks

- In `Stage_LoadFile` and `CdArchive_RunLoadingScreen`, the three black
  fog arguments reuse a single conversion. A scalar float or three literal
  zeroes gives independent moves. The one-channel float array in
  `GsState_FogChannelInline` preserves the shared conversion. Both complete
  functions reproduce retail at 1,010 and 94 instructions respectively.
- In `Model_ParseHmd`, reading the group and entry counts again when
  advancing the cursor preserves both count loads. In
  `Model_SyncTextureBank`, checking a track for the missing-part sentinel
  before assigning its index and reading the strip count before the header
  gives the retail ordering. The functions have 40 and 87 instructions.
- `Model_FindFirstMarkerPosition` and `Model_FindMarkerPosition` need
  independent raw and packet vertex counts. In the packet loop the skip
  and scan branches can use the same counter. Reading the part index
  after the sentinel check and the strip count before the header reduced
  the second function from 16 differences to four. Sharing the packet
  vertex count closed the remaining four. Both functions use the typed
  model pointer for the part lookup.
- `ModelAnim_SelectClip` sets `model->bones[i].keyframe_idx` with a
  forward loop. The compiler starts at that member and steps by the bone
  size. A direct bone cursor gives 17 instructions instead of 19.
- `UiPanel_DrawFrame` and `UiPanel_DrawFrameAtDepth` both compute the
  background shade. Only the former draws the background. Removing the
  unused calculation from the depth variant loses the early division
  check. A shared inline with one final return retains the check and
  reproduces both frames. In `Hud_DrawSolidRectangle` the order of
  scratchpad cursor and vertex reads accounts for six instructions.
  Declaring the DMA send with a void return at this call adds three
  differences.
- `Collision_MoveActors` tests `ActorCtrl.motion` as a doubleword.
  The union keeps that test after the position stores. The separate load
  of the first eight bytes of `ModelInstance` tests bits 1 and 2 of the
  second halfword. A fixed-size `__builtin_memcpy` into a `u64` emits one
  load and avoids aliasing a model through a pointer to an unrelated type.
  The usual `Memory_ZeroWords` prototype moves three instructions used to
  calculate the actor list address. The implicit return form keeps their
  order.
- `Hud_DrawText` and `Hud_DrawMessageText` access the position and code
  arrays through `ItemFontMap`. Keeping intermediate addresses in locals
  adds address copies. Initialising the 0.75 glyph coordinate at declaration
  and the palette mode before the mode flags recovers the five remaining
  store positions in these renderers.
- In `Collision_FindStageFloor` the first group and the group count are
  read before the remainder. The initial test compares the decremented
  remainder to the local sentinel used for the missing floor. The loop
  back edge uses a literal -1. Using the literal for both tests folds the
  first into a comparison with zero. Copying the first group into the
  cursor after the transform keeps both loads in order.
- All eight `ActorCtrl.on_weapon_hit` callbacks use the same two-argument
  prototype. `Actor_ResolveWeaponPush` subtracts the previous weapon
  endpoint from the current one. `Wyvern_CheckWeaponRecoil` compares the
  current endpoint with two bone positions. In `Collision_CheckWeaponHits`,
  reading `game_work_state.elem_power` into a local before the hit flags
  keeps the timer and power pointers based on the same address as retail.
- `sceCdIntToPos` calculates each pair of packed decimal digits from
  the corresponding frame, second or minute value. Keeping separate
  quotients for seconds and minutes recovers all 50 instructions.
  `sceCdRead` and `sceCdReadIOPm` share the 24-byte command layout and
  an inline initialiser. Their address fields are 32-bit bus addresses.
- The integer command ID and 32-bit destination in `SifCmdHeader`
  preserve the 16-byte packet header. `_sceSifSendCmd` and both callers
  compile with the shared declaration. In `_getAllRefs`, keeping the
  predictive picture type local to the field branch lets the first
  comparison precede the image index clear.
- `Model_DrawLitStrips` uses the same scratchpad layout as the immediate
  primitives. A typed cursor for each change between quadwords and point
  vertices preserves the strip loop. Loading the bone pointer after the
  view matrix multiplication and before the light matrix multiplication
  shortens the lifetime of the light matrix address. The second loop
  optimisation pass then keeps its high half in the loop. This removes
  the last two differences in 471 instructions. The shared colour vector
  supplies the 16 bytes at 0x354140 also read by the sky draw.
- `_decodeOrSkipField` loads the decoder state pointer before clearing the
  second-field flag and initialising the decode decision. For the second
  field a single local records whether the reference update succeeded,
  then the short-circuit result of the picture decode. A second local for
  the first decision shortens the function by five instructions. With the
  shared result all 94 instructions agree in the library build.
- In `ModelShadow_DrawSilhouette`, the missing-part sentinel and the
  later vertex count share the part limit local. Initialising it just
  before the animated-part check leaves the sentinel in the branch
  delay slot. Separate variables swap that instruction and the index
  shift. The two draw-environment helpers and `Model_ProjectVertices`
  have this single caller. Placing all four together in the strip draw
  unit retains their instruction order and both colour initialisers.
- `sceCdInit` has separate delay loops for a rejected RPC bind and a
  bind without a server. A shared exit from the successful path and
  nested debug response checks reproduce all 168 words.
- `_csc_storeRefImage`, `_doCSC` and `_doCSC2` use the same eight-word
  callback record. Assigning the first word through its type member gives
  the layout expected by the callback dispatcher. The reference-image
  transfer matches in 85 words.
- In `sceGsExecStoreImage`, computing the padded transfer length before
  subtracting full groups and indexing the final bytes after the DMA and
  FIFO quadwords preserves the cleanup paths. The command terminator,
  jump table and diagnostic strings match alongside the code.
- `Model_DrawSkyStrips` and `Model_DrawLitStrips` read the same floating
  colour template at 0x354140. The integer sky colour starts at 0x354170.
  The two initialisers between them belong to the model draws at 0x104D48
  and 0x106230. One shared definition and a local integer initialiser
  preserve the order. In the sky loop, clearing clip history before
  computing the remaining strip count and advancing the cursor before
  reading the vertex count preserve the saved registers. The projected
  vertex countdown can also hold the remaining strip count.
- In `RingSelectBar_Draw` the local test for a timer below 165 precedes
  the hidden-bar test. The two explicit returns now reproduce all 358
  instructions. The caller ignores the result. The decremented timer
  is inferred from the value left at the final return.
  `RingSelectBar_Hide` reads the same slot member as `RingSelectBar_Show`.
  Its two calls from `Hud_Reset` and `Hud_ClearOverlays` require the
  implicit integer return. A void call first differs at 0x17BBF8 and
  0x17BC80 respectively. The two small-text format strings compile
  consecutively at 0x3559D0 and 0x3559E0.
- In `Hud_DrawTexturedQuad` and `Hud_DrawShadedTexturedQuad`, the two
  palette data stores precede the two register stores. The packet builder
  advances the pair pointer before the primitive tag, then writes the new
  cursor through the address of the member. A plain store moves ahead of
  three tag words. Both routines share the same setup and send helpers,
  with the uniform draw repeating its colour at all four corners.
- In `MovieDisplay_BuildFieldPackets`, round the field height up in units
  of 32 rows before rounding the display width up in units of 64 pixels.
  Keeping the stride in pixels separate from the width in blocks gives the
  expected texture base and removes the final 14 differences. The caller
  can pass the packet and picture byte arrays directly. Both fields and
  the caller retain their original instructions.
- `sceSifRebootIop` uses one cursor to scan the input and write the
  command. It keeps a separate read-only path cursor between the RPC
  initialisation and exit calls. The normal void prototype at
  `sceSifExitRpc` changes five instructions in the copy loops. The
  implicit integer return form reproduces all 62 instructions.
- In `ModelAnim_BlendToClipWithRotationLimits` the explicit loop jump
  preserves multiplication by the bone stride. A single-pass block with
  an early break for a skipped bone or missing keyframe recovers the
  floating-point registers. The version using a direct jump to the
  advance step had 18 differences. As in `ModelAnim_BlendToClip`, the
  final halfword read must be independent of the loop test. An ordinary
  read leaves 165 instructions instead of 166.
- `Actor_SpawnSpell` reads the typed spell definition and stores the
  caster index in the low eight-bit field through a pointer to the
  control record. A direct nested union access moved the controller
  load. The pointer to the bit-field record preserves all 33 words with
  no volatile access. The initial word of 0x200 occupies four bytes in
  small data.
- `AuraSpell_SpawnGlow` initialises its colour array just after the local
  scale vector. Writing the four components in separate assignments led
  to ten differences. The array initialiser also preserves the scale
  constant's 16 bytes at 0x355F80.
- `Particle_SetSpawnControlInline` clears the word and applies the flag
  mask to the top byte. The pillar spell passes 0x81. The forge link,
  snare beam and kind 9 beam pass zero. In those three callers ee-gcc
  drops the zero mask after register allocation. Replacing the shared
  initialiser with just a word store changes the generated order.
- `Particle_SetSpiralScaleInline` updates the top-byte mode and the
  scale delay. `RankSpell_EncircleTarget` clears the control word later.
  The first spiral in each of `SpiralSpell_Update`, `GroundSpiral_Update`
  and `CrawlSpell_Update` has that order too. The second clears the word
  before setting mode one and delay 30. Moving both clears to the start
  of setup changes the allocation and the first group's store sequence.
  All three complete functions and the existing rank spell match with
  the shared helper.
- `OrbChild_Init` cycles through the four positions read by
  `OrbChild_AdvanceOffset`. The slot starts at -1. Using an enum for
  these choices keeps the word independent from the signed turn count,
  so the allocator gives the increment and the byte reload different
  registers. A plain signed counter differs at five positions. The
  contiguous offset table, tuning values, initial slot and callbacks
  reproduce the original data and all twelve functions in the unit.
- `ActorWorkLinked.link` is a motion function for an orb child, a target
  position for the aiming routines, or a spell or effect pointer in the
  other actors. In `func_00133FC0` assigning through the address of the
  pointer member preserves the relative order of the callback and reset
  stores. Writing the union member directly first differs at 0x133FD8.

### Returning the directory lookup base

In `McSave_CreateSlotDirectory`, direct indexing and a separate return
expression make ee-gcc calculate the scaled base twice. Adding the slot to
the table pointer shares the calculation but exchanges the two operands
of the addition. Measuring the signed byte distance back to the first
entry and subtracting it from the work address keeps one base for the
directory read and for the existing-directory return. A typed address
union follows the pattern in `Wyvern_Init`. The save unit reproduces all
26 instructions as well as its string data. The returned value describes
what the executable does. The original source's intended status on that
path is unknown.

### Particle draw calls and shared model declarations

The two calls to `Model_DrawFoggedStrips` in `Particle_DrawAll` use the integer
return convention even though the caller discards the result. Calling
the void prototype directly changes instruction order. Keeping
`CALL_UNPROTOTYPED` at both sites reproduces all 351 instructions. The
sibling `Model_DrawOpaqueFoggedStrips` call already uses the void prototype. Both draw
routines end by toggling the packet index and have no consistent result
for a hidden or culled part.

The definition of `Vu0_ApplyMatrixNoTranslate` takes a vector, a four-row
matrix and a vector. Using this prototype in `Model_GetPartFacingAngles`
preserves its code and removes the older untyped matrix declaration.
The two target setters use `game_camera.rot` directly. The separate
rotation symbol is unnecessary for their instructions.

### Streaming audio callback types

`_sdrCB` dispatches commands 1 through 3 to callbacks with no arguments
and commands 11 through 13 to callbacks with two integers. Declaring
these signatures at the shared globals removes the integer-to-function
casts and preserves all 56 instructions. The RPC server record in
`_sdrCBThread` can be a `sceSifServeData` directly. The frame already
provides the alignment and tail space that the old byte array reserved.

The `sceSdRemote` comparison uses the SDK header's argument cursor.
The forward loop over six payload words gives the retail placement of
the client address and the loop count. The reverse spelling exchanges
those two instructions. The draft still has unsafe inputs as described
in the [SDK comparison](near_misses/sceSdRemote.md).

### Access to the four aura timers

The timer at 0x1FF52C is the Protect slot in
`player_render_work.aura_timers`. The same array subscript works for
the initial cast, the repeat cast and the ambient lightning test.
The initial cast and lightning test previously used a second global
symbol for that field. Both references now resolve through the player
record, with the same retail instructions and linked bytes.

In the [Orbiter comparison](near_misses/func_0019B6D0.md), adding the
slot to a pointer within the loop and using the named slot in the final
timer check reduces the difference from 14 to eight positions.
