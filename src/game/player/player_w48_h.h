/* Player spell burst trail and beam charge update helpers. */
#ifndef ER_PLAYER_PLAYER_W48_H_H
#define ER_PLAYER_PLAYER_W48_H_H

#include "common.h"
#include "sdk/libvu0.h"
#include "math/vu0.h"
#include "particle.h"

typedef struct {
    u32 pad_0 : 20;
    u32 flag_20 : 1;
} PlayerW48HParticleFlags;

typedef struct {
    u8 pad_00[0xE8]; /* 0x00 */
    u16 flags; /* 0xE8 */
} PlayerW48HActor;

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    PlayerW48HActor *actor; /* 0x04 */
} PlayerW48HEffectSlot;

typedef struct {
    u16 active; /* 0x00 */
    u16 pad_02; /* 0x02 */
    s32 timer; /* 0x04 */
    void *owner; /* 0x08 */
    u32 flags; /* 0x0C */
    s32 max_timer; /* 0x10 */
    s32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    s32 phase_timer; /* 0x1C */
    u8 pad_20[0x30]; /* 0x20 */
    f32 pos[4]; /* 0x50 */
    f32 rot[4]; /* 0x60 */
    s32 kind; /* 0x70 */
    void *meta; /* 0x74 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[2]; /* 0x79 */
    s8 se_slot; /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) PlayerW48HSpell;

extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
extern f32 effect_last_spawn_pos[];
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355EF0;
extern const Vec4 D_00355F00;
extern u32 game_frame_counter;

extern void func_001132B0(s32 entity);
extern void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 func_0017C738(PlayerW48HSpell *spell, s32 param, f32 scale);
extern void effect_w29_b_set_spell_faction(PlayerW48HSpell *spell, s32 faction);
extern void ring_w50_g_update_orbit_pos(PlayerW48HSpell *spell, s32 timer);
extern void menu_spell_clear_extra(PlayerW48HSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_loop(s32 se_id, s32 packed_param);
void player_w48_h_burst_trail_update(PlayerW48HSpell *spell);
void player_w48_h_beam_charge_update(PlayerW48HSpell *spell);
#endif
