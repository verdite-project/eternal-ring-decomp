/* Player spell initialization handler. */
#ifndef ER_PLAYER_PLAYER_W35_H_H
#define ER_PLAYER_PLAYER_W35_H_H

#include "common.h"
#include "actor.h"

extern Spell *menu_spell_find_matching_slot(Spell *spell);
extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
void player_w35_h_spell_init(Spell *spell);
#endif
