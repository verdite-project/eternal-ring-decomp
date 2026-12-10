/* Player burst spell initializer helper. */
#ifndef ER_PLAYER_PLAYER_W50_H_H
#define ER_PLAYER_PLAYER_W50_H_H

#include "common.h"
#include "actor.h"

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void player_w50_h_burst_spell_init(Spell *spell);
#endif
