# Notes for a PC port

These observations come from the US retail build. The C functions linked
below reproduce the retail instructions. The host checks use synthetic
records and stand-ins for scratchpad memory and vector operations. They
exercise selected paths without running the game.

## Common archive

[Boot_LoadCommonArchive](../src/game/core/boot_data.c) loads entry 4
of the disc archive. A 16-byte header holds the total size and entry
count. Each 16-byte directory record starts with the data size, then
the byte offset from the start of the common archive. In the US image,
the first data block follows the eight directory records at 0x90.
Every size equals the distance to the next offset, or to the declared
end for the final record.

| Entry | Content | Record bytes | Capacity |
| ---: | --- | ---: | ---: |
| 0 | Font data | Variable | |
| 1 | UI image block | Variable | |
| 2 | Actor data | 512 | 128 |
| 3 | Spell parameters | 64 | 256 |
| 4 | Spell ring definitions | 256 | 128 |
| 5 | Accessory rings | 256 | 16 |
| 6 | Items | 128 | 128 |
| 7 | Magic | 128 | 64 |

Both host widths ran the loader against this archive with the disc read
and font and image setup calls replaced by host callbacks. The tests
checked all eight base pointers, six record strides and capacities and
all 256 spell lookups. The counts describe allocated space. Individual
slots may be unused.

## Reading a stage

[Stage_LoadFile](../src/game/core/stage_main.c) reads archive entry
`0x76C + stage_id`. The first two words are offsets with **different bases**.
Add `arena_offset` to the start of the file. Add `tex_table_offset` to
the script cursor after walking the model and animation data.

The table gives offsets relative to [StageControl](../include/game_work.h),
which starts 16 bytes into the file. The capacities are layout inferences.
The loader uses the counts in the first four halfwords. Use these counts
when walking a stage, and check them against the available data.

| Field | Offset | Record size | Slots |
| --- | ---: | ---: | ---: |
| Model spawns | 0x280 | 128 | 1,024 |
| Prop spawns | 0x20280 | 128 | 1,024 |
| Actor spawns | 0x40280 | 128 | 256 |
| Item spawns | 0x48280 | 128 | 128 |
| Area visibility | 0x74280 | 32 | 256 |
| Sound map | 0x76280 | 2 | 8,192 |

The first model follows the 0x80280-byte control record. The first three
spawn capacities follow from the spacing of the arrays. The pickup bitset
allows 128 items per stage. Among 55 populated stage headers examined on
disc, sound IDs and `-1` entries occupied the range up to 0x7A280 relative
to the control record. The remaining bytes are kept separate.

The loader matches repeated item IDs within each spawn array. A later
instance can reuse the HMD collision mesh or a copy of the draw packet.
It still gets its own transform and animation state. In the actor pass,
`ModelAnim_BindPack` receives a relocation flag of one for the first user
and zero for the later users. A host loader should relocate the shared data
once and bind each instance separately.

## Model records and rendering

- [Model_ParseHmd](../src/game/gfx/model_load.c) walks a 32-byte header
  followed by groups. Each group has a 32-byte header and a variable number
  of 16-byte entries. Each entry starts with a 32-bit vertex index. The
  loader replaces that index with a pointer into the collision work buffer.
  The vertex array starts after the last group. Each vertex takes 16 bytes.
  For a 64-bit port, decode the little-endian indices before allocating
  native pointers. A direct overlay with 64-bit pointers changes the stride.
- `Model_SyncTextureBank` shifts the TEX0 texture base by 0x100 and the
  palette base by 0x20 when switching to the upper bank. Switching back
  reverses both changes. Calling it twice with the same selector leaves
  the addresses unchanged. An animated track with `part_index == 0xFFFF`
  contributes no strips.
- [ModelAnim_SelectClip](../src/game/gfx/model_anim.c) resets the active
  clip's timer and the keyframe index of every bone in the model. A frame
  equal to the clip duration passes `ModelAnim_IsClipFinished`.
- `Model_FindMarkerPosition` skips marked **strips**, even when a strip
  has several qualifying vertices. Raw vertices require red above 254.9
  and green and blue below 0.1. In draw packets the indexed search tests
  red and green. `Model_FindFirstMarkerPosition` tests only red in packets.
  On a packet search with no hit, that first-marker function still applies
  the matrix to the caller's output vector. Check asset and caller
  preconditions before using that path in a host renderer.

The transition in [ModelAnim_BlendToClip](../src/game/gfx/model_anim.c)
checks the residual **after** interpolation. The absolute rotation error
must be below 0.001 on every axis and the absolute position error below
one. A skipped bone or a track without keyframes counts as settled. Only
when all parts settle does the function select the clip, which resets
the frame timer and keyframe indices. The rotation-limited variant
clamps the three angular steps independently before applying them. Its
position interpolation remains unrestricted. A host test with different
positive and negative step limits confirmed the later clip switch.

The 32-bit and 64-bit host checks covered a zero-group HMD, an empty group
between populated groups, relocation, repeated texture swaps, an unmapped
track, clip selection, the Hermite midpoint with zero tangents, and the
first and second marked strips in raw and packet data. The 64-bit checks
used Clang's undefined behaviour sanitizer. These tests do not validate VU rounding
or hardware timing.

The two lookup functions have different fallback values. In
[Model_FindPartBone](../src/game/gfx/model_anim.c) the unanimated and
empty cases keep the requested part. A nonempty search returns the
first matching index or zero. If the chosen track has no mapping,
`Model_CountMarkerStrips` instead returns the offset of the active slot
in the EE track-pointer table, four times the slot number. That value
can be larger than the number of strips. Code using the result as a
loop bound must account for this retail behaviour.

An integer-instruction test stepped the retail lookup with synthetic
models and compared 5,376 results to the C function on both host
architectures. It also checked 96 missing-marker results across all
32 animation slots. The host tests exercise both the raw and packet
marker counts with valid mappings.

## Input and menus

[Player_FindInteractionTarget](../src/game/player/item_pickup.c) shortens
the ray after an actor or prop hit. Stage items and drops use separate
distance, height and angle tests. Subsequent eligible items overwrite
earlier choices in array order. A pickup source of `0xFF` suppresses the
drop scan. A port that sorts all candidates by distance changes selection.

[The two forge screens](../src/game/ui/status_panel.c) use six slots. The
trio screen requires a gem in each group of three. The pool screen accepts
a gem in any slot. Their [result rolls](../src/game/ring/forge_roll.c)
are separate. On the accessory screen row zero clears the accessory.
The list pointer starts at row one of the backing array so that the
selection minus one still refers to valid storage on row zero.

[RingSelectBar_Show](../src/game/ui/ring_select_bar.c) gives a hidden bar
180 frames and sets an already visible one to 164 frames. Changing slots
also clears the current charge. The draw function checks the fade-in
threshold before testing for zero. Alpha rises by eight per frame during
the first 16 frames, stays at 128 and falls by eight per frame over the
last 16. The selected icon also pulses over a 32-frame cycle. The forced
display option sets the timer to 160 before the draw decrements it.

The host tests exercised every countdown value from 180 through one, plus
a hidden bar, a slot change, the always-visible option, a menu request
and opening timer values one through three.
Drawing and transfers were replaced by calls that recorded the sprite
counts and alpha, and the tests used declared host function signatures.

### Ring menu entry and selection

The [main loop](../src/game/core/main.c) starts `ring_menu_open_timer`
at one on an eligible Start press. The
[scripted dialog handler](../src/game/save/save_menu4.c) also sets
it to one and records the dialog ID. The main loop increments the
timer before testing for three. It waits for the clock to be unpaused
and for the player's swing count to reach zero. It then runs the
ring menu in normal or dialog mode, restores the frame and clears
the timer. The adjacent `menu_request` handles a separate set of
screens.

[Player_UpdateControls](../src/game/player/player_control.c) blocks
Circle cycling while this timer is active. After the menu closes,
a Circle press can bring the selected slot back into the range zero
through four when at least one castable ring is equipped. The charge
update can run before any such press. A port should validate the
selected slot at the menu boundary. The
[retail instruction replay](near_misses/func_00171D38.md#what-slot-16-reads)
shows how an invalid slot can turn the poison timer into a ring ID.

## Title card checks

[McSave_WatchPorts](../src/game/save/mc_save_update.c) alternates
between two ports. A card info result of 0 or −2 with card type 2 sets
`ps2_card_present` before the directory lookup. The [title draft](near_misses/func_00101F20.md#card-and-fade-checks)
lets the player choose Continue even when the directory count is zero.
[The main loop](../src/game/core/main.c) then opens the load menu.

The boot and New Game prompts use a second test. After five completed
port checks, either port can supply the required 100 KB. On a successful
directory scan `save_space_kb` includes the free block count plus 100
per directory returned. With one such directory and no free blocks the
prompt was skipped. With zero directories, 99 blocks showed the prompt
and 100 skipped it. A type 2 card with a −2 result on both requests
took the 8,000 fallback. A new slot still has a separate check against
the raw free block count before directory creation.

A host test ran [the unformat loop](../src/game/core/title_sequence.c)
with a simulated card update that ended the loop on each frame from
1 through 257. On each host width it checked 33,153 frames. Both pad
reports changed every frame. The final poll updated the held words
but left the pressed words and the frame counter at their previous
values. Sound and text updates ran only on the preceding frames.

## Save directory creation

[McSave_CreateSlotDirectory](../src/game/save/mc_save_load.c) checks
`slot_to_dir` for the active slot. If the slot is missing, it requests
creation of the numbered directory and returns the request status.
The only direct caller, the save state machine, tests for the missing
slot before calling. Do not treat the other exit as a card status.

For an existing directory, retail returns the address of `mc_save_work`
plus the slot index times the size of one directory index. The load adds
the distance from the start of the record to the table. The result omits
that distance. Stepping the retail code for eight slots and four
directory values per slot confirmed all 32 results. The C function
uses host-width address arithmetic and returns the low 32 bits. A port
with a different address space will get a different numeric address.

The 32-bit and 64-bit host tests each exercised 64 existing directories
and 40 creation requests. A substitute for `sceMcMkdir` checked the path,
port and card slot and supplied five different return codes.

## Paths to resolve before replacing the remaining assembly

| Path | Evidence and implication |
| --- | --- |
| [Title fade](near_misses/func_00101F20.md) | The four untextured triangles still copy texture arguments from unwritten stack storage into their packets. Supply defined inputs on a host and account for both TEX0 and TEX2 writes. |
| [Side-filtered actor movement](near_misses/func_0011E488.md) | A constructed stage 11 step passed actor culling and landed on prop 2 without a floor kind. The port must define a fallback for prop-only landings while preserving the previous kind when the stage already supplied one. |
| [Player movement](near_misses/func_0011CF80.md) and [alternate movement](near_misses/func_0011D9E0.md) | An actor can set the landing flag without setting the floor model. The [platform check](#platform-contact) and the next camera adjustment both need a valid model. |
| [Ring selection](near_misses/func_00171D38.md) | The two equip paths can retain the caller's saved address as the list index. A nonzero byte there can set the slot to 16. See [the slot check](#ring-menu-entry-and-selection). |
| [Drop position](near_misses/func_001BA038.md) | The secondary drop calculation can read an uninitialised height. A successful spawn overwrites the position. |

The `CALL_UNPROTOTYPED` sites preserve the period compiler's calling
convention. Audit the arguments against the actual callee and use its
declared type on the host. [Compiler notes](MATCHING.md) record which
calls required this treatment in the retail build.

A separate clean build substituted the two player movers, the
side-filtered actor mover, the ring selection handler and
`sceSdRemote`. The image matched retail, lint passed and the report
showed 3,602 of 3,609 functions. Comparing all addresses and sizes
confirmed that only those five entries changed status. They account
for 12,540 code bytes. This is a compiler comparison. The normal build
retains the five assembly bodies and excludes them from the match count.

Adding the title draft in another scratch link left just the four
differing words from 0x102D50 through 0x102D5C. The tests never
executed the unsafe variants.

## Platform contact

`Player_UpdateControls` checks `platform_active` immediately after moving
the player. When it is set, [Player_ApplyPlatformDelta](../src/game/player/platform_camera.c)
reads `platform_actor->pos` without a null check. It adds the difference
from `anchor_pos` to the camera, adds the vertical part to the eye height
and refreshes the anchor. The movers also save `anchor_rot` on a change
of model. This helper uses only the position.

The player movers can accept an actor top without a stage or prop mesh.
Both then set `platform_active` when the remaining vertical gap is under
80 units. Simply initialising the local model pointer to null still
leaves a possible null dereference in the camera update. A port needs
to decide whether to follow the actor or skip platform tracking on that
path. Keep the stage floor index separate. It selects the area even when
a closer prop supplies the platform.

In the [stage 90](near_misses/func_0011CF80.md#movement-test) and
[stage 11](near_misses/func_0011D9E0.md#movement-test) checks, the player
reached that flag assignment before the test intercepted the missing
pointer. With a mesh instead, moving the model by (3, 2, −1) moved the
camera by the same amount and raised the eye coordinate by two. A second
call without further motion left both unchanged. The [damage check](near_misses/func_001BA038.md#floor-damage-and-sacrifice)
covers the separate 50-unit threshold and the Sacrifice ring.

Two host variants exercised the actor-only case with a known pointer.
In one, a mesh was required to enable platform tracking. In the other,
an actor top supplied a fallback model until a mesh wrote one. Moving
the actor by (7, −2, 3) left the camera in place with the mesh check
and moved it by that vector with the actor fallback. Repeating the
camera adjustment without another actor movement had no further effect.
Both variants passed the 84 synthetic floor and revival checks per mover
and host width. Neither establishes the intended behaviour on a console.

## Stage collision selection

The 100 entries of `stage_params` occupy 32 bytes each. The first byte
selects side filtering on stages 11, 12 and 73 in the US image. The
player control loop, death camera and main actor update all test that
same byte. The side-filtered movers compare bit zero of the model's
information flags with the active side. The unfiltered movers skip
that comparison. See the [movement unit](../src/game/collision/movement.c)
and the [remaining drafts](NEAR_MISSES.md) for both pairs.

Two floats in each entry set the vertical range and receiver offset
for actor shadows. The sky draw subtracts the next integer from screen
Y after converting it to sixteenths. These names come from the shadow
and sky calculations. No game-wide meaning has been assigned to the
remaining half of the record.

Script opcode `0x6C` selects the texture table and then writes the
camera position and two rotation components. Argument one selects the
primary table and sets `active_stage_layer` to zero. Other values select
the alternate table and set it to one. Rendering and pickup checks use
the same field as the side-filtered movement code. Keep these in sync
when replacing the texture upload. The 32-bit and 64-bit host checks
used simulated uploads for selector values −1, 0, 1 and 2.

## Accessory flags and item drops

`Ring_UpdateAccessoryFlags` rebuilds the mask from equipped slots 5
through 9. The [flag names](../include/game_work.h) follow the US ring
records. Slot numbers and bit numbers are separate. In particular
there is no case for bit 7. Both host widths checked all 128 ring IDs
in all ten positions and a combination with duplicate rings.

Fortune (ring `0x26`) halves the integer roll before comparing it with
the drop chance. A threshold of 192 therefore accepts all 256 rolls.
Sacrifice (ring `0x28`) enables the revive path when the floor permits it.
The [stage 13 check](near_misses/func_001BA038.md#stage-13-drop-check)
explains why a port can build the secondary drop position on success
without reading a previous height.

## Actor status timers

`ActorCtrl.status_timers` holds eight signed 16-bit countdowns.
[Damage_CalcAgainstActor](../src/game/libdev/player_stats.c) tests
`status_resist_mask` one bit at a time. A set bit suppresses that
effect and skips its random roll. A nonzero timer 7 suppresses all
eight rolls. A successful roll copies the duration from the attack
and sets the corresponding bit in the event flags.

[Actor_DispatchStatusEffects](../src/game/entity/entity_w43_j.c)
resets the target on bit 4 and then calls the actor's status callback.
The [linked boss parts](../src/game/collision/collision_act_b3.c)
with entity IDs `0x13` and `0x20` copy the larger duration of each
of timers 2, 4, 5, 6 and 7 to both parts. They also share the higher
spell mark and rank. Their health values stay separate.

| Timer | Behaviour in the actor update and its callers |
| --- | --- |
| 0 | After decrement, adds two hit points of damage on every multiple of 64, including zero |
| 2 | Prevents `Actor_SpawnSpell` from spawning a spell while nonzero |
| 4 | Uses the controller's saved target. On expiry the camera or distant target is restored according to Invisible and resistance bit 3 |
| 5 and 6 | Count down while nonzero |
| 7 | Suppresses actor updates while positive and clears hit damage before counting down |

The [actor update draft](near_misses/func_001BA038.md) leaves timers
1 and 3 alone. A host check covered both directions of the boss pair,
all 256 resistance masks, 256 roll values and both initial states of
timer 7. The 262,144 combinations per host width used zero base damage
to isolate the status changes. Three extra cases checked a missing
part, the expected partner and the wrong entity. Another 2,056 cases
per width exercised the timer section of the draft. The harness kept
the event callback in separate host storage and recorded target resets.
It skipped the unresolved drop calculation.

## Actor targets and spawn flags

Casting ring `0x2F` calls [Actor_SetDistantTargets](../src/game/core/actor_targets.c).
The position comes from a fixed vector with components 100,000,000,
−100,000,000, 100,000,000 and 1. Actors with bit 3 of `ActorData.status_resist_mask`
set keep their original targets. Affected actors point at the distant
position while their rotation target still points at the camera. The
setter also copies the current values into the controller. When
the Invisible timer runs out, `Actor_RestoreCameraTargets` restores the camera
pointers and updates the copies for every slot in the active range.

The spawn table uses one bit per controller in a 32-byte row for each
stage. At initialisation, a set bit disables an actor with spawn mode
two. The [actor update draft](near_misses/func_001BA038.md) records a
bit using the same indexing. The memory clear and both save transfers
cover 3,200 bytes, enough for 100 rows. Both save transfers begin at
0x2660 in the image. The next field starts at 0x32E0. The save header
and the live table now use the same `StageEntitySpawnFlags` type.

The host tests checked the file size and member locations on both
architectures. For each stage and each of the 64 live actor slots, they
ran [Actor_InitStageControllers](../src/game/entity/entity_w49_c2.c)
in spawn modes one and two, with a different pattern in the adjacent
row. They verified which actor became inactive and which callbacks
were dispatched. Separate tests exercised the target setters with zero
through 64 actors and both alternating patterns of immunity flags.

## Actor hit callbacks

[Collision_CheckWeaponHits](../src/game/collision/collision_queries.c)
samples the same endpoint from two consecutive frames of the weapon
trail. The callback receives the current position, previous position and
weapon flags. Its return value controls the rest of that actor's hit test.

| Value | Constant | What happens next |
| ---: | --- | --- |
| 0 | `WEAPON_HIT_IGNORE` | Continue to the next actor. |
| 1 | `WEAPON_HIT_DAMAGE` | Calculate damage and check whether to play the hit effect. This is the default when no callback is installed. |
| 2 | `WEAPON_HIT_NO_DAMAGE` | Skip damage and still check whether to play the hit effect. |

The push reaction uses the horizontal difference between the two samples.
Preserve both samples even if the host renders at a different frame rate.
The shared hit record overlaps temporary collision results on the EE. A host
implementation can pass a separate record after saving the hit distance.

## Patrol boss movement

The [initialiser and dispatcher](../src/game/enemy/patrol_boss.c)
belong to entity `0x0E`. Its initial [target band](../src/game/entity/target_range.c)
depends on the absolute difference between the player's eye height
and the model's Y, the angle to the target and its XZ distance.

| Test in order | Band |
| --- | ---: |
| Height difference above 300 | 4 |
| Absolute yaw difference at least 60 degrees when angle checking is enabled | 4 |
| Distance at most 350 | 0 |
| Distance at most 550 | 1 |
| Distance at most 1,100 | 2 |
| Distance at most the far threshold | 3 |
| Beyond the far threshold | 4 |

The far threshold defaults to 1,800. Of the 16 model `0x23` records
for this entity on stages 8, 10 and 88, two override it. Stage 8
slot 30 uses 3,000 and slot 32 uses 4,200. On stage 10, slots 4 and
6 have parents of entity type `0x16`. Their initialiser sets the
maximum angle to pi, bypassing the facing test. The height and distance
tests still apply. Stage numbers and slots here are decimal.

The charge step holds at band zero. Band four allows a charge only
when the current step is `PatrolBoss_Patrol`. The band test runs
before the choice between a turn and direct tracking.

The [charge draft](near_misses/func_0013D088.md#charge-phases) uses
`ActorWorkPatrolBoss` for the boss's work area. Mode requests can arrive
while a 46-frame turn is in progress. The charge step checks for a new
mode only in phase zero. Preserve the order of the timer increment and
the movement dispatch, and the same-frame transition from sound playback
to the animation check.

The starting yaw and turn delta are angles in radians. The turn cap and
the threshold for choosing the turn path are stored or written in degrees.
The tests used the work record's EE offsets on both host widths. When
adapting the controller for native pointers, keep its work area separate
from the leading model pointer and entity fields.

## Timed rings

The four consecutive signed words in `PlayerRenderWork.aura_timers`
occupy bytes 0x194 through 0x1A3 of the saved player record. Stage
reset reads the following ring IDs and preserves each remaining duration
when it restarts that spell. The common archive's names and parameter
indices lead to the initialiser and update tables in the executable.

| Timer | Ring ID | Parameter index | Spell ID | First cast | Repeat cast |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bless | 0x55 | 35 | 0x45 | 600 | 570 |
| Invisible | 0x2F | 31 | 0x3F | 480 | 420 |
| Protect | 0x42 | 39 | 0x4F | 1,800 | 1,740 |
| Orbiter | 0x44 | 46 | 0x57 | 600 | 570 |

Durations are in frames. When the clock is running, the frame update
decrements nonzero timers and clamps negative results to zero. Invisible
restores camera targeting as its timer expires. Script opcode `0x8F`
clears all four directly. In the spell damage calculation, Bless skips
the calculation, Protect skips status rolls and Orbiter zeroes damage
component six. The ambient lightning handler also reads Protect's slot.

Both host widths passed 4,802 combinations of the four timers and the
clock pause flag, eight initial and repeat casts, and the script reset.
The test substituted calls for sound, spell lookup, movement and the
camera targeting callback. The 32-bit build also checked the saved
record's size and timer locations.

## Sound RPC arguments

[Movie audio](../src/game/gfx/movie_audio.c) passes two payload words
to `sceSdRemote` for 0x8010 and 0x8100, and four for 0x80E0. The callback
setup sends 0xE620 with no payload. The EE wrapper always copies six
register slots, including slots the caller did not supply. A host
implementation should marshal the known arguments per command and
provide defined storage for the remaining packet bytes. The playback
position uses the low 24 bits of the first reply word. See the
[call-site counts and retail tests](near_misses/sceSdRemote.md).

The [sound callback server](../src/sce/libsdr/libsdr_cb.c) receives
events on service `0x80000704`. This differs from the outgoing client
binding on `0x80000701`. Commands 1 through 3 take no arguments.
Commands 11 and 12 supply channel zero or one and the saved parameter.
Command 13 gets its channel from the second request word. The RPC
completion callback has a third signature and receives a single pointer.

A port should keep the native callbacks in its own table. The EE packet
holds addresses in 32-bit words. Treating those words as host function
pointers would truncate 64-bit addresses. The callback server tests
exercised all 64 patterns of installed handlers and 17 request codes on
both host widths. Thread creation and RPC registration were simulated.
The tests called the server's typed handlers directly and did not run
the unsafe client draft.

## Interlaced movie playback

[The field decoder](../src/sce/libmpeg/mpeg_skip.c) updates references for
both fields even when the frame limit suppresses picture decoding. The
second header must describe the complementary field. A missing header
flushes the decoder, marks the stream ended and returns zero. An unexpected
field order returns -1. Both exits occur before the normal frame counters
advance. The return value on a complete pair reflects the second decode.

With the MPEG callbacks and reference operations simulated, 2,880 cases
on each of the 32-bit and 64-bit hosts covered both initial field orders,
the output state, limits, reference availability, decode results and
header failures. These checks exercise the control flow and counter
updates. They do not test image reconstruction.

The field packet builder uploads 16-by-16 pixel macroblocks in column
order during the first field. The second field reuses that upload. The
texture coordinates for the two fields start one vertical texel apart.
Host tests with simulated GS packet writers verified the transfer addresses,
number and order of macroblocks and the two sprite rectangles for four
display sizes, including a 640-by-448 picture.

## Screen-space model draws

[The textured strip draws](../src/game/gfx/model_strip_draw.c) reuse the
last context-two TEX0 value across strips. The particle passes reset the
cache before drawing. The opaque variant clears the primitive's blending
bit as well as its fog bit. Each new vertex shifts the clip history left
one bit and adds its own clip bit. The low three bits decide whether the
triangle may draw. Reset that history at the start of each strip.

`ModelShadow_DrawSilhouette` uses the scratchpad for parts with fewer than
512 vertices. Larger parts project into the work buffer and send one strip
per packet. The small-part path combines strips only when the current byte
count plus the next strip's vertex bytes stays below 0xFF0. A host renderer
can maintain explicit byte counts instead of subtracting EE addresses.

In the [fogged strip draws](../src/game/gfx/model_strip_draw.c)
the ST pair is an eight-byte payload. The [shared vertex loop](../include/game/gfx.h)
copies both 32-bit components together, writes Q separately as 1.0 and
reuses the same colour across a strip. A host packet builder can copy the
bits through `GsST`. Refresh TEX0 only when the texture changes.

The [projected draw](../src/game/gfx/model_gif_draw.c) writes the texture
registers for every strip. It clears the blend bit. Fog is enabled
when the stage requests it or when the strip already has its fog bit
set. Its packet size check reserves five quadwords for the next strip's
tags and register pairs. An exact fit sends one packet.

Each host width passed 1,984 synthetic fog draw cases and 16,384
projected draw cases. The tests cover the primitive masks, hidden
bones, clipping, texture changes, buffer selection and packet boundaries.
Scalar substitutes for the VU and DMA operations let the tests check
packet contents and counts. They do not cover hardware timing or
rasterisation.

### Lit textured strips

[Model_DrawLitTexturedStrips](../src/game/gfx/model_gif_draw.c) chooses
its buffers using the sum of the part's vertex and normal counts.
Below 512, the scratchpad holds projected positions followed immediately
by lit colours. At 512 and above, positions and colours use separate
work buffers. In either case, look up positions by vertex index and
colours by normal index. Copy ST directly from each strip entry.

The two paths also differ in clipping and batching. Both accept linked
vertices through Z = 0xFFFFFF. For the remaining vertices the scratchpad
path lowers that limit to 0xFFFFF0. It combines strips while the next
strip fits, using the same five-quadword allowance as the projected draw.
The main memory path sends one packet per strip.

Each host width ran 27,648 synthetic calls and checked 410,112 packet
vertices. Cases included combined counts of 511, 512 and 513, an exact
packet fit and a one-vertex overflow, both GIF buffers, linked vertices
and normals, hidden bones and missing animation parts. The checks used
substitute projection and lighting operations and inspected the resulting
packets before DMA.

### Environment-mapped parts

The [stage draw](../src/game/core/stage_main.c) and the
[scene draw](../src/game/core/stage_scene.c) test `flags2 & 0x20`
on the OP2 path when the depth test selects the CPU strip draw.
The [environment draw](../src/game/gfx/model_gif_draw.c) skips hidden
bones. A visible bone with `environment_mapped` set gets a second
pass after its ordinary lit strips. Two hooks enable it on every
bone of the actor indicated below. The stage IDs and slots are decimal.

| Hook table | Stage | Actor slot | Spawn model | Default flags2 |
| --- | ---: | ---: | ---: | ---: |
| [Update](../src/game/map/stage_scenery_hooks.c) | 1 | 3 | `0x24` | `0x20` |
| [Init](../src/game/gfx/gfx_ops2.c) | 53 | 0 | `0x9F` | `0x20` |

The first pass copies ST from the strip. The second pass uses
`norm_index` to look up a reflected ST pair in
`ring_menu_storage.projected_uv`. Shadows use the same storage with
a vertex index. For an eye direction `e` and normal `n`, the draw
forms `r = 2 * dot(e, n) * n - e`, adds one to its Z component and
maps each of X and Y to `0.5 + 0.5 * component / length(r)`.
The overlay uses GS context 2, adds 2,000 to screen Z and takes
alpha from the screen vertex's fourth word shifted right by five.

Retain the colour and coordinate buffers across parts. In the US
stage 1 model above, all four clips map bone 14 to part 13. Its
second strip requests normal index 13 at the sixth vertex. The part
writes only slots 0 through 12. With those bones visible, part 10
writes 92 entries and parts 11 and 12 write 12 each, so slot 13
still holds part 10's values. This follows from the records and draw
order. Visibility in a running scene has yet to be checked.

The first pass forms the UV address even on a bone without an
overlay. It never reads the corresponding entry. A host renderer can
skip that calculation and use the strip ST directly. The overlay
selects TEX0 `0x8007CC05DD31F240`. Changing the caller's last argument
from `0x80076A85E1322400` to zero left the generated packets unchanged.

I scanned 550,308 strip entries in 230 OP2 model records across 55
stage archives. The largest normal index was 720. The shared table
holds 2,592 entries. Three model records had both OP2 data and the
environment draw flag, in stages 1, 53 and 80. Replaying the address
arithmetic and transfer instructions for their 12,734 strip entries
formed the UV address in both passes and read it only in the overlay.
The replay exercises both paths independently of in-game visibility.

Each host width also ran 21,507 synthetic draws covering 209,742
output vertices, including clip history across two strips, linked
vertices, all three normal-count remainders and scratch buffer reuse.
These tests use substitutes for projection, lighting and DMA.

## Spell and particle updates

[Actor_SpawnSpell](../src/game/entity/actor_attacks.c) checks the
controller status, selects an attack from the actor data and updates
the low byte of the spawn control word with the owner index. The initial
word is 0x200. Use explicit masks for this layout on a host whose
bit-field order differs. The spell keeps a reference to its parameter
record only when the allocator returns a slot.

The [beam update](../src/game/effect/beam_spell.c) reads two saved
endpoints. The [forge link](../src/game/effect/particle_fly_drop_step.c)
and [snare beam](../src/game/ring/target_snare_spell_fx.c) suppress
particles below distances of 30 and 50 respectively. A link exactly
at either threshold is drawn. The three routines clear the spawn
control word with no top-byte flags. The pillar spell uses the same
initialiser with 0x81.

The [timed spiral](../src/game/effect/spiral_spell.c),
[ground spiral](../src/game/ring/ground_spiral.c) and
[crawl spell](../src/game/ring/crawl_spell.c) emit two spiral particles
every fourth frame. The eighth-frame group uses the height computed in
that fourth-frame path. The game increments the frame counter in
`main` outside these calls. A port should take one simulation tick for
the entire update, including callbacks. The spiral mode occupies the
high control byte and its delay is a separate parameter. Resetting the
control word removes the mode while preserving the delay.

The 32-bit and 64-bit host tests checked allocation failure, owner-index
changes and the two beam thresholds. They also ran 28,800 combinations
of update routine, frame and spell timer per architecture, with movement,
hits, random numbers, audio and particle allocation simulated. They
verified hit windows, spawn counts, scale delay, mode and height.

## An existing allocation failure path

[The spell allocator wrapper](../src/game/effect/effect_w29_b2.c) falls
through on a failed slot allocation after calling an empty function. In
the US executable the empty function leaves the allocator's zero in the
return register. The C source has no defined pointer result on this path.
A host implementation should return a null pointer explicitly and test
the full-slot case. The existing match still needs a defined equivalent.

## Orb child formation

[OrbChild_Init](../src/game/entity/orb_child.c) is actor 0x30's entry in
the start table. It checks for an orb parent of kind 0x2E. A shared
four-slot counter starts at -1. The initialiser advances it once, copies
the result into the actor's work area, then advances that actor's local
slot before reading the coordinates. The first four children therefore
use slots 1, 2, 3, 0. Later changes to an individual offset do not advance
the shared counter.

The linked work area holds a callback in these actors. Other actor kinds
use the same space for a target position, a spell or an effect. Native
64-bit pointers change both the size and alignment of that union.
The PS2 `ACTOR_WORK` layouts assume a 32-bit actor pointer at the start
of the controller. On a 64-bit port, keep native actor state separate
from the fixed offsets used for PS2 storage.

The host tests ran 16 initialisations with a parent, advancing each
child's offset five more times to check that the shared sequence stayed
independent. They also exercised the early return on stage 0x17 without
a parent, the parent activity gate, owner and sibling spell checks, the
pursuit and cast timers, hit recovery and the death scale threshold.
The 32-bit test checked the work size and callback location and used the
controller layout. The 64-bit test supplied a separate linked work record.
Both used an identity transform, deterministic random values and stand-ins
for movement, audio, spell creation, trigonometry and event dispatch.
The checks cover local state and call arguments. Gameplay and timing
on a console remain untested.
