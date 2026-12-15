#ifndef ER_GAME_RING_H
#define ER_GAME_RING_H

#include "common.h"
#include "actor.h"

struct EffectOrbSlot;

/* One entry of the ring menu's item list: what it shows and how many. */
typedef struct {
    u8 category;
    u8 slot_id;
    u8 quantity;
    u8 pad_03;
} RingMenuListEntry;

/* A scrolling list window of the ring/item menu (ring_menu_buffer's name_list): its step and
   state, position and size, rows per page, entry count, selection and scroll, then the per-row
   names, counts, ids and prices the list functions read through it. */
typedef struct {
    s32 flags;
    s16 step;
    s16 state;
    s16 pos_x;
    s16 pos_y;
    s16 width;
    s16 height;
    s16 page_rows;
    s16 item_count;
    s16 selected;
    s16 prev_selected;
    s16 scroll;
    s16 icon_id;
    s32 result;
    char names[64][20];
    u8 pad_520[0xF00];
    s8 icon_ids[64];
    u8 pad_1460[0xC0];
    s8 magic_ids[64];
    u8 pad_1560[0xC0];
    s8 chosen_counts[64]; /* the quantity picked in each row (gem shop, gem craft) */
    s8 slot_indices[64];
    s8 item_kinds[64];
    s8 entry_types[64];
    s8 categories[64];
} RingMenuList;

/* The ring/item menu work buffer (ring_menu_buffer): the element values the equip screens
   preview and the bonus scratch they are summed from, the list entries, the list window, then
   the description text. */
typedef struct {
    s16 elem_power[8];
    /* The unequip row shares the last two bonus values, cleared before preview. */
    union {
        s16 elem_bonus[8];
        struct {
            s16 bonus_prefix[6];
            RingMenuListEntry rows[129];
        } list;
    } preview;
    RingMenuList name_list;
    u8 pad_1980[0x880];
    u8 desc_buf[0x8000];
} RingMenuBuffer;

/* Shadows index the shared texture coordinates by vertex, environment maps by normal. */
typedef union {
    RingMenuBuffer menu;
    sceVu0FVECTOR projected_uv[sizeof(RingMenuBuffer) / sizeof(sceVu0FVECTOR)];
} RingMenuStorage;

/* The ring menu explain window: its state (0 closed, 1 opening or open, 2 closing) and its
   open timer (0-8). The game also tests both halves at once through the word. */
typedef union {
    struct {
        s16 state;
        s16 timer;
    } half;
    s32 both;
} RingMenuExplain;

/* The ring menu state (ring_menu_work). */
typedef struct {
    s32 state;
    s32 step;
    s32 frame_count;
    s32 result;
    s16 page_index;
    s16 equip_menu_sel; /* the choice of list menu 1 (the equipment sub-menu) */
    s16 sub_menu_a;
    s16 sub_menu_b;
    s16 card_port_sel; /* the memory card port picked in the load/save menu, the list row to reopen */
    u8 pad_01A[0x76];
    s16 equip_slots[64];
    s16 pending_slot;
    s16 explain_fade; /* the explain prompt fades in while a slot is pending */
    RingMenuExplain explain;
    u8 pad_118[0x20];
} RingMenuWork;

/* A ring's definition (spell_entry_table holds one 0x100-byte record per ring id, loaded from the
   common archive): the spell it casts, its stage asset flag, its name and description. */
typedef struct {
    u8 spell_idx; /* SPELL_DEF index; + 0x5DC is the spell's stage asset file */
    u8 pad_01;
    s16 mp_cost;
    s16 charge_time; /* the frames its ring takes to charge, in eighths of the charge gauge time */
    s8 unk_06;
    s8 load_flag;
    u16 cast_flags;
    u8 pad_0A[6];
    ActorAttack attack;
    char name[0x18];
    char desc[0xA8];
} RingDef;

/* One accessory ring of ring_info_table (common archive entry 5): its name and description. */
typedef struct {
    u8 pad_00[0xC];
    s16 elem_power[7]; /* the element values it adds while worn */
    u8 pad_1A[0x22];
    char name[0x14];
    char desc[0xB0];
} RingInfo;

/* One entry of a shop's inventory (shop_inventory_slots[shop][64]): whether the slot is used,
   item (0) or weapon (1), its id and price in gems, and in the gem shop's working copy
   (D_01ADE990) the quantity bought. */
typedef struct {
    s8 active;
    s8 kind;
    s16 item_id;
    u8 price;
    u8 pad_05;
    s16 count;
    u8 pad_08[8];
} RingShopSlot;

/* A ring menu step, called once a frame for the current ring_menu_work.state. */
typedef void (*RingMenuStateFn)(void);

extern RingMenuWork ring_menu_work;
extern RingMenuStateFn ring_menu_state_handlers[];
extern RingMenuBuffer *ring_menu_buffer;
extern RingMenuStorage ring_menu_storage;
extern RingMenuListEntry *ring_menu_list_entries;
extern s32 ring_menu_entry_count;
extern RingDef *spell_entry_table;
extern s8 ring_owned_counts[128];
/* one bit per ring id whose ring_owned_counts entry is not zero */
extern u32 ring_owned_bits[4];
extern char ring_type_names[6][20];
extern RingInfo *ring_info_table;
extern RingShopSlot shop_inventory_slots[][64];
/* the gem shop's copy of the open shop's inventory, with the quantity bought per slot */
extern RingShopSlot D_01ADE990[64];
/* The colours a cycling spell blends through, red, green, blue and red again. */
extern Vec4 spell_color_cycle[];
extern const Vec4 pillar_beam_rotation;
/* the equipped accessory's name, formatted for the status screen */
extern char D_00344A60[];
/* the level of each magic spell learned, 0 = not learned */
extern s8 magic_level_table[64];
extern s32 D_0035C4D0;
extern s32 shop_gems_owned;
extern s32 shop_gems_needed;
extern s32 shop_gems_selected;
/* the shop the gem shop screen was opened for */
extern s32 shop_menu_idx;
/* the bursts of the cluster spell (kind 0x15), one picked at random */
extern SpellBurstFn cluster_spell_bursts[];
/* the burst of the burst orb spell (kind 0x18), set off around the orb and at it */
extern SpellBurstFn burst_orb_spell_bursts[];

s32 RingForge_RollFromTrios(struct EffectOrbSlot **orbs);
s32 RingForge_RollFromPool(struct EffectOrbSlot **orbs);
void AuraSpell_DoNothing(void);
void ring_act_bind_hold(void);
void ring_cast_b_snap_pos_to_ground(f32 *pos);
s32 ring_cast_c_snap_pos_to_ground(f32 *pos);
void ring_cast_c_spawn_random_spark(f32 *pos);
void ring_cast_c_snap_pos_floor(f32 *pos);
void ring_cast_d_spawn_ripple_rings(f32 *pos);
void ring_cast_d_spawn_shockwave_rings(f32 *pos);
void ring_cast_d_snap_pos_to_ground(f32 *pos);
s32 ring_cast_f_probe_max_height(void *probe_pos, f32 *out_max);
s32 ring_cast_h_snap_pos_to_ground_a(f32 *pos);
void ring_cast_h_snap_pos_to_ground_b(f32 *pos);
void ring_update_prompt_param(s32 slot_idx, s32 item_id, f32 scale);
void ring_format_item_code(s32 param0, s32 param1, s8 *suffix, s32 code_num);
void RingMenu_Init(s32 mode, void *buffer);
s32 RingMenu_Update(void);
s32 RingMenu_Run(s32 mode);
void ring_draw_menu_prompts(void);
void RingMenu_BuildCategoryList(s32 category, s32 skip_equipped);
void ring_build_owned_list(void);
void ring_build_magic_list(void);
void ring_build_shop_list(s32 shop_idx);
void ring_build_magic_menu_entries(void);
void RingMenu_FormatEquippedLabels(void);
void ring_format_accessory_name(void);
void ring_clear_menu_selection(void);
void item_act_c_reset_list_menu(RingMenuList *list);
s32 RingMenu_UpdateItemList(RingMenuList *list);
void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);
void ring_upload_256x64_texture(s32 tex_vram, void *tex_data);
void ring_load_category_desc(s32 category, s32 item_id);
void ring_load_ring_desc(s32 ring_id, void *dst);
void ring_load_magic_desc(s32 magic_id);
s32 TrackSpell_CheckTargetHit(Spell *spell);
void Spell_EmitWaveRing(Spell *spell, s32 elapsed, f32 scale);
void Spell_EmitWaveSpark(Spell *spell, s32 elapsed);
void Spell_EmitFloorSplash(f32 *pos);
void PillarSpell_SpawnBurst(Spell *spell);
void PillarSpell_SpawnBeam(Spell *spell, s32 angle);
void Spell_EmitFloorSpin(Spell *spell);
void Spell_EmitFloorSpray(Spell *spell);
void SkySpell_SpawnColumn(f32 *pos, s32 timer, f32 scale);
void Spell_EmitGroundDust(f32 *pos);
void func_001A3490(Spell *spell, f32 fall, f32 rise);
void func_001A3608(Spell *spell);
void func_001A37C0(Spell *spell);
void DropSpell_SpawnShards(Spell *spell);
void Spell_EmitStarBurst(Spell *spell);
void player_w40_d_emit_beam_hit(Spell *spell, f32 *pos, f32 *target_pos);
void Spell_EmitGroundRing(f32 *pos);
void Spell_EmitGroundSpray(f32 *pos);
void func_00197850(Spell *spell);
void CureWaveSpell_SpawnCastSprites(void);
void CureWaveSpell_SpawnSprites(void);
void func_0019E590(Spell *spell);
void func_001A3DD8(Spell *spell);
void func_001A3FC8(Spell *spell);
void VortexSpell_EmitSpinningPair(Spell *spell);
void TrackSpell_EmitOrbitSparks(Spell *spell);
s32 SeekSpell_HoverAroundCaster(Spell *spell);
void SeekSpell_EmitGlow(Spell *spell);
s32 SeekSpell_TrackTarget(Spell *spell);
void Spell_BlendCycleColor(Spell *spell, f32 *color);
void Spell_EmitSpark(Spell *spell);
void Spell_EmitPaletteSpark(Spell *spell);
void func_001B9C28(Spell *spell);
void OrbSpell_SpawnRing(Spell *spell);
Spell *TrackSpell_FindNearestSpell(Spell *self, s32 team);
Spell *OrbSpell_FindNearestSpell(Spell *self, s32 team);
void OrbSpell_EmitBeam(f32 *from, f32 *to);
void Spell_EmitGyroRings(Spell *spell);
void func_0019D808(Spell *spell);
void HoverOrbSpell_EmitSpirals(Spell *spell);
void func_0019E038(Spell *spell);
void ChargeOrbSpell_Init(Spell *spell);
void ChargeOrbSpell_Update(Spell *spell);
void ClusterSpell_Update(Spell *spell);
void ClusterSpell_BurstGlow(Spell *spell, f32 *pos);
void ClusterSpell_BurstPuffs(Spell *spell, f32 *pos);
void CastGlow_Update(Spell *spell);
void CastRing_Update(Spell *spell);
void SmallCastRing_Update(Spell *spell);
void DustRing_Update(Spell *spell);
void FloatOrbSpell_Fly(Spell *spell);
void SpiralBoltSpell_Launch(Spell *spell);
void SpiralBoltSpell_Fly(Spell *spell);
void SpiralBoltSpell_Burst(Spell *spell);
void HoldBoltSpell_Launch(Spell *spell);
void HoldBoltSpell_Fly(Spell *spell);
void HoldBoltSpell_Hold(Spell *spell);
void TripleRingSpell_Update(Spell *spell);
void FanSpell_Update(Spell *spell);
void GreenOrbSpell_Launch(Spell *spell);
void GreenOrbSpell_Fly(Spell *spell);
void GreenOrbSpell_Linger(Spell *spell);
void ImpactBurst_Update(Spell *spell);
void ArcBolt_Update(Spell *spell);
void BurstOrbSpell_Update(Spell *spell);
void BurstOrbSpell_Burst(Spell *spell, f32 *pos);
void ShockwaveRing_Update(Spell *spell);
void ForwardShockwave_Update(Spell *spell);
void FloatOrbSpell_SpinRings(Spell *spell);
void RadialShockwave_Update(Spell *spell);
void ArcBurstSpell_Fly(Spell *spell);
void ArcBurstSpell_Gather(Spell *spell);
void LobSpell_AimArc(Spell *spell);
void LobSpell_Impact(Spell *spell);
void SpinSpell_Init(Spell *spell);
void SpinSpell_Charge(Spell *spell);
void SpinSpell_Fly(Spell *spell);
void MarkSpell_Charge(Spell *spell);
void MarkSpell_Fly(Spell *spell);
void MarkSpell_Hold(Spell *spell);
void HoverOrbSpell_Charge(Spell *spell);
void HoverOrbSpell_Hover(Spell *spell);
void HoverOrbSpell_Land(Spell *spell);
void GlowPillarSpell_FadeIn(Spell *spell);
void RadialBurstSpell_Update(Spell *spell);
void GroundBurstSpell_Update(Spell *spell);
void BlastSpell_Update(Spell *spell);
void TargetOrbSpell_Burst(Spell *spell);
void ArcBurstSpell_Init(Spell *spell);
void ArcBurstSpell_Strike(Spell *spell);
void ArcBurstSpell_Burst(Spell *spell);
void BlastBoltSpell_Update(Spell *spell);
void BlastBoltSpell_PickTrailPoint(Spell *spell, f32 *pos, f32 *rot);
void TrapSpell_Charge(Spell *spell);
void GroundTrailSpell_Charge(Spell *spell);
void GroundTrailSpell_Move(Spell *spell);
void LatchSpell_Charge(Spell *spell);
void LatchSpell_Cling(Spell *spell);
void WhirlSpell_Charge(Spell *spell);
void WhirlSpell_Fly(Spell *spell);
void WhirlSpell_TurnBack(Spell *spell);
void GroundRushSpell_Charge(Spell *spell);
void GroundRushSpell_Run(Spell *spell);
void MinorHealSpell_Update(Spell *spell);
void MinorHealSpell_SpawnSprites(void);
void HealOrbSpell_Charge(Spell *spell);
void HealOrbSpell_Fly(Spell *spell);
void HealOrbSpell_Sparkle(Spell *spell);
void CureSpell_Update(Spell *spell);
void CureSpell_SpawnGlow(void);
void CureSpell_SpawnRings(void);
void CureSpell_Flash(Spell *spell);
void HealSpell_Update(Spell *spell);
void HealSpell_SpawnSprites(void);
void BurstSpell_Update(Spell *spell);
void BurstSpell_SpawnSprites(void);
void TargetSpell_SpawnBolts(Spell *spell);
void TargetBoltSpell_Fly(Spell *spell);
void SkySpell_Init(Spell *spell);
void SkySpell_Fall(Spell *spell);
void SkySpell_Strike(Spell *spell);
void SkySpell_Dissipate(Spell *spell);
void PillarSpell_Rise(Spell *spell);
void PillarSpell_Strike(Spell *spell);
void DropSpell_Lift(Spell *spell);
void InvisibleSpell_Init(Spell *spell);
void InvisibleSpell_Update(Spell *spell);
void InvisibleSpell_SpawnSprite(void);
void PillarSpell_Swirl(Spell *spell);
void PillarSpell_Burst(Spell *spell);
void BarrierSpell_Init(Spell *spell);
void BarrierSpell_Update(Spell *spell);
void StormSpell_Charge(Spell *spell);
void StormSpell_FadeOut(Spell *spell);
void LastingSpell_HoldTarget(Spell *spell);
void LastingSpell_Burst(Spell *spell);
void LastingSpell_TurnBack(Spell *spell);
void RankSpell_Launch(Spell *spell);
void RankSpell_Fly(Spell *spell);
void RankSpell_EncircleTarget(Spell *spell);
void LobSpell_Init(Spell *spell);
void BurstShotSpell_Init(Spell *spell);
void BurstShotSpell_Update(Spell *spell);
void WindBladeSpell_Update(Spell *spell);
void AuraSpell_Init(Spell *spell);
void RingSeal_EmitSideGlows(Spell *spell, s32 timer);
void RingBind_EmitStarBurst(Spell *spell);
void RingBind_EmitFinalStarBurst(Spell *spell);
void RingBind_EmitSparks(Spell *spell);
void RingSeal_EmitStarBurst(Spell *spell);
void RingSeal_EmitStrikeGlows(Spell *spell, s32 timer);
void RingSeal_EmitRestrikeGlows(Spell *spell, s32 timer);
void Spell_EmitScaledBeam(Spell *spell, f32 *pos, f32 *dst_pos, f32 radius);
void func_0019B6D0(Spell *spell);
void AuraSpell_SpawnGlow(Spell *spell, f32 angle, f32 alpha);
void AuraSpell_Hold(Spell *spell);
void RingBind_Init(Spell *spell);
void RingBind_EmitFlankingSparks(Spell *spell);
void func_001A9DF8(Spell *spell);
void ring_act_bind_update(Spell *spell);
void RingBind_Strike(Spell *spell);
void ring_act_bind_fade(Spell *spell);
void ring_act_hide_target(Spell *spell);
void ring_act_release_target(Spell *spell);
void ring_act_seal_init(Spell *spell);
void ring_act_seal_update(Spell *spell);
void RingSeal_Strike(Spell *spell);
void RingSeal_Restrike(Spell *spell);
void ring_act_seal_hold(Spell *spell);
void ring_act_seal_fade(Spell *spell);
void ring_act_set_xy_velocity(Spell *spell);
void Spell_OrbitPointPair(Spell *spell, f32 *out_a, f32 *out_b, f32 radius);
void Spell_EmitBeam(Spell *spell, f32 *pos, f32 *target_pos);
void Spell_BankWithTurn(Spell *spell);
void Spell_CalcPulseScale(Spell *spell, f32 *out_scale);
s32 Spell_FallAndSpawnImpact(Spell *spell);
s32 Spell_CenterOnOwnerBones(Spell *spell);
void Spell_EmitSparkle(Spell *spell);
s32 Spell_WanderToTarget(Spell *spell);
void ring_act_steer_target(Spell *spell, ParticleExtra *point);
s32 ring_act_check_target_timeout(Spell *spell);
void ring_act_spawn_random_arc(Spell *spell, f32 radius);
void ring_cast_a_spawn_random_bolt(Spell *spell, f32 radius);
void Spell_EmitBoltBeam(Spell *spell, f32 *src_pos, f32 *dst_pos, f32 radius);
s32 ring_cast_a_probe_max_height(Spell *spell, f32 *out_max);
s32 ring_cast_a_check_target_timeout(Spell *spell);
s32 ring_cast_a_snap_to_target_center(Spell *spell);
void ring_cast_b_emit_charge_ring(Spell *spell);
void func_001A66D8(Spell *spell);
void TargetSnareSpell_Grow(Spell *spell);
void TargetSnareSpell_Strike(Spell *spell);
void ring_cast_k_hide_target(Spell *spell);
void ring_cast_k_release_target(Spell *spell);
void TargetSnareSpell_SpawnBeam(f32 *from, f32 *rot, f32 *to);
void func_001A7130(Spell *spell, f32 scale);
void TargetSnareSpell_SpawnSpinRing(Spell *spell, f32 scale_a, f32 scale_b);
void func_001A75D0(Spell *spell, f32 scale_a, f32 scale_b);
void func_001A7BD0(Spell *spell);
void TargetSnareSpell_SpawnRings(Spell *spell);
void func_001A7FD0(Spell *spell);
void func_001A81B0(Spell *spell);
void TargetSnareSpell_SpawnSpark(Spell *spell);
void ring_cast_c_calc_front_pos(Spell *spell, f32 *out_pos);
void ring_cast_c_spawn_charge_orb(Spell *spell, f32 scale);
s32 ring_cast_c_snap_target_floor(Spell *spell, f32 dist);
s32 ring_cast_d_init_target_ground_pos(Spell *spell);
void ring_cast_d_spawn_swirl_particle(Spell *spell, f32 radius);
void ring_cast_d_spawn_pillar_burst(Spell *spell);
void ring_cast_d_spawn_aura_pulse(Spell *spell, f32 scale_factor);
void ring_cast_e_snap_ground_pos(Spell *spell, f32 *pos);
s32 ring_cast_e_check_ground_hit(Spell *spell);
f32 ring_cast_e_get_target_scale(Spell *spell);
void ring_cast_e_emit_core_glow(Spell *spell);
void ring_cast_e_orbit_follow_a(Spell *spell, s32 mode);
void ring_cast_e_detonate_target(Spell *spell);
void ring_cast_e_orbit_follow_b(Spell *spell, s32 mode);
void ring_cast_e_emit_ring_wave(Spell *spell, s32 angle);
void ring_cast_f_place_target_a(Spell *spell, f32 *out_pos, f32 dist);
void ring_cast_f_snap_to_ground_a(Spell *spell, f32 *out_pos);
void ring_cast_f_calc_rear_offset(Spell *spell, f32 *out_pos);
void ring_cast_f_place_target_b(Spell *spell, f32 *out_pos, f32 dist);
void ring_cast_g_spell_a_init(Spell *spell);
void ring_cast_g_spell_a_update(Spell *spell);
void ring_cast_g_spell_b_init(Spell *spell);
void ring_cast_g_spell_b_update(Spell *spell);
void ring_cast_g_spell_c_init(Spell *spell);
void func_001A4270(Spell *spell);
void func_001A4A68(Spell *spell, f32 size_a, f32 size_b, f32 alpha);
void VortexSpell_SpawnSpark(Spell *spell);
void ring_cast_h_spawn_glow_a(Spell *spell, f32 color_scale);
void ring_cast_h_spawn_rings_a(Spell *spell);
void ring_cast_h_spawn_orb_a(Spell *spell, f32 *color);
s32 ring_cast_i_sync_target_pos(Spell *spell);
void ring_cast_i_spell_a_update(Spell *spell);
void ring_cast_i_spell_a_seek(Spell *spell);
void ring_cast_i_spell_b_update(Spell *spell);
void ring_cast_i_spell_c_update(Spell *spell);
void VortexSpell_Grow(Spell *spell);
void VortexSpell_Strike(Spell *spell);
void VortexSpell_Shrink(Spell *spell);
void ring_spell_snare_hide_target(Spell *spell);
void ring_spell_snare_release_target(Spell *spell);
void ring_spell_snare_init(Spell *spell);
void ring_spell_snare_update(Spell *spell);
void ring_spell_snare_charge(Spell *spell);
void ring_spell_snare_lock(Spell *spell);
void SnareSpell_SpawnLockSparks(f32 *pos);
void SnareSpell_SpawnLockBurst(Spell *spell);
void func_001A4EA0(Spell *spell);
void func_001A53E8(f32 *pos);
void func_001A58B0(f32 *pos);
void SnareSpell_Strike(Spell *spell);
void ring_spell_snare_fade(Spell *spell);
void ring_spell_snare_hide_actor(Spell *spell);
void ring_spell_snare_show_actor(Spell *spell);
void HealWaveSpell_Update(Spell *spell);
void HealWaveSpell_SpawnSprites(void);
void ring_spell_cure_init(Spell *spell);
void ProtectSpell_Init(Spell *spell);
void ProtectSpell_Update(Spell *spell);
void ProtectSpell_SpawnSprite(void);
void MissileSpell_Init(Spell *spell);
void ring_spell_missile_update(Spell *spell);
void MissileSpell_Launch(Spell *spell);
void MissileSpell_Fly(Spell *spell);
void ring_spell_beam_init(Spell *spell);
void ring_spell_beam_update(Spell *spell);
void ring_spell_beam_sustain(Spell *spell);
void BeamSpell_Fade(Spell *spell);
void func_001A6D30(Spell *spell);
void BoltSpell_Init(Spell *spell);
void SparkRingBurst_Update(Spell *spell);
void FanBolt_Update(Spell *spell);
void OrbStormSpell_Update(Spell *spell);
void OrbBoltSpell_Init(Spell *spell);
void FanBoltStrike_Update(Spell *spell);
void OrbBoltSpell_Impact(Spell *spell);
void func_0019BA90(Spell *spell);
void ring_w33_a_set_launch_vel(Spell *spell);
void Spell_EmitChargeFlashes(Spell *spell, f32 *pos, f32 *rot);
void ring_w33_a_copy_particle_timer(Spell *spell);
void ring_w33_a_init_beam_spell(Spell *spell);
void ring_w33_a_update_beam_spell(Spell *spell);
void ring_w33_a_beam_charge_update(Spell *spell);
void ring_w33_a_beam_fire_update(Spell *spell);
void GroundSpiral_Init(Spell *spell);
void GroundSpiral_Update(Spell *spell);
void ring_w34_g_update_spell(Spell *spell);
void ring_w37_g_spawn_floor_ripple(Spell *spell);
void ring_w49_j_init_bound_spell(Spell *spell);
void ring_w49_j_emit_triple_ring(Spell *spell);
void ring_w50_g_update_orbit_pos(Spell *spell, s32 step);
void ring_w50_i_spawn_cast_flash(Spell *spell);
void BoltSpell_Fly(Spell *spell);
void BoltSpell_Burst(Spell *spell);
void WaveSpell_Fly(Spell *spell);
void WaveSpell_OrbitPointPair(Spell *spell, f32 *pos_a, f32 *pos_b, f32 radius);
void func_0019D380(f32 *pos, f32 *rot, f32 *scale, f32 alpha);
void func_001A8F58(f32 *dst, f32 *src, f32 *scale, f32 size);
void WaveSpell_EmitBeam(Spell *spell, f32 *from, f32 *to);
void BoltStormSpell_Update(Spell *spell);
void CameraFieldSpell_Update(Spell *spell);
void WaveSpell_Init(Spell *spell);
void WaveSpell_Gather(Spell *spell);
void WaveSpell_Strike(Spell *spell);
void SeekSpell_Init(Spell *spell);
void SeekSpell_Chase(Spell *spell);
void SeekSpell_DestroyTarget(Spell *spell);
void FactionSpell_Init(Spell *spell);
void FactionSpell_Launch(Spell *spell);
void FactionPillarSpell_Init(Spell *spell);
void FactionPillarSpell_Launch(Spell *spell);
void CrawlSpell_Update(Spell *spell);
s32 CrawlSpell_Move(Spell *spell);
void BoundSpell_Launch(Spell *spell);
void BoundSpell_Fly(Spell *spell);
void BoundSpell_Hold(Spell *spell);
void LastingSpell_Launch(Spell *spell);
void FactionSpell_Fly(Spell *spell);
void FactionSpell_RingTarget(Spell *spell);
void FactionPillarSpell_Fly(Spell *spell);
void FactionPillarSpell_RingTarget(Spell *spell);
void LastingSpell_Fly(Spell *spell);
#endif
