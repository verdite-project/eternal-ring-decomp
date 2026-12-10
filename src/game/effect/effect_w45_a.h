/* Spell positioning, category checks, and projectile state helpers. */
#ifndef ER_EFFECT_EFFECT_W45_A_H
#define ER_EFFECT_EFFECT_W45_A_H

#include "common.h"
#include "actor.h"

extern f32 sin_cos_table[];
extern f32 player_eye_height_offset[];

void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 distance);
void effect_w45_a_place_behind_camera(Spell *spell, f32 distance);
void effect_w45_a_reset_spell_ground(Spell *spell);
void effect_w45_a_drop_spell_a(Spell *spell);
void effect_w45_a_drop_spell_b(Spell *spell);
void effect_w45_a_drop_spell_c(Spell *spell);
#endif
