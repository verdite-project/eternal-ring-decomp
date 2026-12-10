#ifndef ER_GAME_RING_H
#define ER_GAME_RING_H

#include "common.h"
#include "actor.h"

/* One entry of the ring menu's item list: what it shows and how many. */
typedef struct {
    u8 category;
    u8 slot_id;
    u8 quantity;
    u8 pad_03;
} RingMenuListEntry;

/* The ring/item menu work buffer (ring_menu_buffer): list entries, names, per-entry ids and
   flags, then the description text. */
typedef struct {
    u8 pad_00[0x20];
    RingMenuListEntry list_items[128];
    u8 pad_0220[0x12];
    s16 menu_mode;
    u8 pad_0234[0x0C];
    s8 names[64][20];
    u8 pad_0740[0xF00];
    u8 icon_ids[64];
    u8 pad_1680[0xC0];
    u8 magic_ids[64];
    u8 pad_1780[0xC0];
    u8 flags[64];
    u8 slot_indices[64];
    u8 item_kinds[64];
    u8 entry_types[64];
    u8 categories[64];
    u8 pad_1980[0x880];
    u8 desc_buf[0x8000];
} RingMenuBuffer;

/* The ring menu state (ring_menu_work). */
typedef struct {
    s32 state;
    s32 step;
    s32 frame_count;
    s32 result;
    s16 page_index;
    u8 pad_012[2];
    s16 sub_menu_a;
    s16 sub_menu_b;
    u8 pad_018[0x78];
    s16 equip_slots[64];
    s16 pending_slot;
    u8 pad_112[0x26];
} RingMenuWork;

/* A ring's definition (spell_entry_table holds one 0x100-byte record per ring id, loaded from the
   common archive): the spell it casts, its stage asset flag, its name and description. */
typedef struct {
    u8 spell_idx; /* SPELL_DEF index; + 0x5DC is the spell's stage asset file */
    u8 pad_01[5];
    s8 unk_06;
    s8 load_flag;
    u8 pad_08[8];
    u8 payload[0x30];
    char name[0x18];
    char desc[0xA8];
} RingDef;

/* One accessory ring of ring_info_table (common archive entry 5): its name and description. */
typedef struct {
    u8 pad_00[0x3C];
    char name[0x14];
    char desc[0xB0];
} RingInfo;

/* A ring menu step, called once a frame for the current ring_menu_work.state. */
typedef void (*RingMenuStateFn)(void);

extern RingMenuWork ring_menu_work;
extern RingMenuStateFn ring_menu_state_handlers[];
extern RingMenuBuffer *ring_menu_buffer;
extern RingMenuListEntry *ring_menu_list_entries;
extern s32 ring_menu_entry_count;
extern RingDef *spell_entry_table;
extern s8 ring_owned_counts[128];
extern RingInfo *ring_info_table;
/* the equipped accessory's name, formatted for the status screen */
extern char D_00344A60[];
/* the level of each magic spell learned, 0 = not learned */
extern s8 magic_level_table[64];
extern s32 D_0035C4D0;
extern s32 D_0035C4D4;

void ring_act_aura_noop(void);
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
void ring_draw_menu_prompts(void);
void RingMenu_BuildCategoryList(s32 category, s32 skip_equipped);
void ring_build_owned_list(void);
void ring_build_magic_list(void);
void ring_build_shop_list(s32 shop_idx);
void ring_build_magic_menu_entries(void);
void RingMenu_FormatEquippedLabels(void);
void ring_format_accessory_name(void);
void ring_clear_menu_selection(void);
void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);
void ring_upload_256x64_texture(s32 tex_vram, void *tex_data);
void ring_load_category_desc(s32 category, s32 item_id);
void ring_load_ring_desc(s32 ring_id, void *dst);
void ring_load_magic_desc(s32 magic_id);
s32 func_0019F898(void);
void func_001A0330(Spell *spell, s32 elapsed, f32 scale);
void func_001A04D8(Spell *spell, s32 elapsed);
void func_001A0960(f32 *pos);
void func_001A2820(Spell *spell);
void func_001A2BE0(Spell *spell, s32 angle);
void func_001A2528(f32 *pos, u32 timer, f32 scale);
void func_001A1880(f32 *pos);
void func_001A3490(Spell *spell, f32 fall, f32 rise);
void func_001A3608(Spell *spell);
void func_001A37C0(Spell *spell);
void func_001A3A40(Spell *spell);
void func_001A0E68(Spell *spell);
void func_001A12C0(Spell *spell);
void func_001A1490(Spell *spell);
void player_w40_d_emit_beam_hit(Spell *spell, f32 *pos, f32 *target_pos);
void func_001A1B90(f32 *pos);
void func_001A21B8(f32 *pos);
void func_00197850(Spell *spell);
void CureWaveSpell_SpawnCastSprites(void);
void CureWaveSpell_SpawnSprites(void);
void func_0019E590(Spell *spell);
void func_001A3DD8(Spell *spell);
void func_001A3FC8(Spell *spell);
void func_001A47B0(Spell *spell);
void func_0019F440(Spell *spell);
void func_0019FD10(Spell *spell);
Spell *TrackSpell_FindNearestSpell(Spell *self, s32 team);
Spell *OrbSpell_FindNearestSpell(Spell *self, s32 team);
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
void ScreenFlashSpell_Update(Spell *spell);
void ScreenFlashSpell_SpawnSprite(void);
void PillarSpell_Swirl(Spell *spell);
void PillarSpell_Burst(Spell *spell);
void BarrierSpell_Init(Spell *spell);
void BarrierSpell_Update(Spell *spell);
void StormSpell_Charge(Spell *spell);
void StormSpell_FadeOut(Spell *spell);
void ring_act_aura_init(Spell *spell);
void func_001AB1C8(Spell *spell, u32 timer);
void func_0019D090(Spell *spell, f32 *pos, f32 *dst_pos, f32 radius);
void func_0019B6D0(Spell *spell);
void func_0019B808(Spell *spell, f32 angle, f32 alpha);
void ring_act_aura_hold(Spell *spell);
void RingBind_Init(Spell *spell);
void func_001A9948(Spell *spell);
void func_001A9DF8(Spell *spell);
void ring_act_bind_update(Spell *spell);
void ring_act_bind_fade(Spell *spell);
void ring_act_hide_target(Spell *spell);
void ring_act_release_target(Spell *spell);
void ring_act_seal_init(Spell *spell);
void ring_act_seal_update(Spell *spell);
void ring_act_seal_hold(Spell *spell);
void ring_act_seal_fade(Spell *spell);
void ring_act_set_xy_velocity(Spell *spell);
s32 ring_act_check_target_timeout(Spell *spell);
void ring_act_spawn_random_arc(Spell *spell, f32 radius);
void ring_cast_a_spawn_random_bolt(Spell *spell, f32 radius);
void func_001A8C70(Spell *spell, f32 *src_pos, f32 *dst_pos, f32 radius);
s32 ring_cast_a_probe_max_height(Spell *spell, f32 *out_max);
s32 ring_cast_a_check_target_timeout(Spell *spell);
s32 ring_cast_a_snap_to_target_center(Spell *spell);
void ring_cast_b_emit_charge_ring(Spell *spell);
void func_001A66D8(Spell *spell);
void TargetSnareSpell_Grow(Spell *spell);
void TargetSnareSpell_Strike(Spell *spell);
void ring_cast_k_hide_target(Spell *spell);
void ring_cast_k_release_target(Spell *spell);
void func_001A7130(Spell *spell, f32 scale);
void func_001A7418(Spell *spell, f32 scale_a, f32 scale_b);
void func_001A75D0(Spell *spell, f32 scale_a, f32 scale_b);
void func_001A7BD0(Spell *spell);
void func_001A7D78(Spell *spell);
void func_001A7FD0(Spell *spell);
void func_001A81B0(Spell *spell);
void func_001A8668(Spell *spell);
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
void func_001A4BC8(Spell *spell);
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
void func_001A6140(Spell *spell);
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
void ring_spell_barrier_init(Spell *spell);
void func_00198218(Spell *spell);
void func_00198368(void);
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
void func_0019BA90(Spell *spell);
void ring_w33_a_set_launch_vel(Spell *spell);
void func_001AF870(Spell *spell, f32 *pos, f32 *rot);
void ring_w33_a_copy_particle_timer(Spell *spell);
void ring_w33_a_init_beam_spell(Spell *spell);
void ring_w33_a_update_beam_spell(Spell *spell);
void ring_w33_a_beam_charge_update(Spell *spell);
void ring_w33_a_beam_fire_update(Spell *spell);
void ring_w33_a_init_floor_spell(Spell *spell);
void ring_w34_g_update_spell(Spell *spell);
void ring_w37_g_spawn_floor_ripple(Spell *spell);
void ring_w49_j_init_bound_spell(Spell *spell);
void ring_w49_j_emit_triple_ring(Spell *spell);
void ring_w50_g_update_orbit_pos(Spell *spell, s32 step);
void ring_w50_i_spawn_cast_flash(Spell *spell);
void func_00199760(Spell *spell);
void func_00199AE0(Spell *spell);
void func_0019A4C0(Spell *spell);
void func_001A8888(Spell *spell, f32 *pos_a, f32 *pos_b, f32 radius);
void func_001A8F58(f32 *dst, f32 *src, f32 *scale, f32 size);
void func_001A8B38(Spell *spell, f32 *from, f32 *to);
void BoltStormSpell_Update(Spell *spell);
void WaveSpell_Init(Spell *spell);
void WaveSpell_Strike(Spell *spell);
#endif
