/* Player spell initialization helpers (wave 49). */
#ifndef ER_PLAYER_PLAYER_W49_H_H
#define ER_PLAYER_PLAYER_W49_H_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "actor.h"

extern const Vec4 effect_color_128_vec4;
extern const Vec4 player_spell_scale_vec4;

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern Spell *menu_spell_find_matching_slot(Spell *spell);
// match: retail callers pass dist in $f12 even though callee ignores it
extern s32 ring_cast_c_snap_target_to_ground(Spell *spell, f32 dist);
// match: retail callers pass dist in $f12 even though callee ignores it
extern s32 ring_cast_h_init_target_pos_a(Spell *spell, f32 dist);
// match: retail callers pass dist in $f12 even though callee ignores it
extern s32 ring_cast_h_init_target_pos_b(Spell *spell, f32 dist);
void player_w49_h_spell_a_init(Spell *spell);
void player_w49_h_spell_c_init(Spell *spell);
void player_w49_h_spell_e_init(Spell *spell);
void player_w49_h_spell_g_init(Spell *spell);
#endif
