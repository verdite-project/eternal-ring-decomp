/* Player spell burst trail and beam charge update helpers. */
#ifndef ER_PLAYER_PLAYER_W48_H_H
#define ER_PLAYER_PLAYER_W48_H_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u32 pad_0 : 20;
    u32 flag_20 : 1;
} PlayerW48HParticleFlags;

extern f32 effect_last_spawn_pos[];
extern const Vec4 effect_scale_one_vec4;
extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355EF0;
extern const Vec4 D_00355F00;
extern u32 game_frame_counter;

extern s32 func_0017C738(Spell *spell, s32 param, f32 scale);
extern void effect_w29_b_set_spell_faction(Spell *spell, s32 faction);
extern void ring_w50_g_update_orbit_pos(Spell *spell, s32 timer);
extern void menu_spell_clear_extra(Spell *spell);
void player_w48_h_burst_trail_update(Spell *spell);
void player_w48_h_beam_charge_update(Spell *spell);
#endif
