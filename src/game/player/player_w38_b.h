/* Player healing ring spell initialization (0x00197390 - 0x001973F3). */
#ifndef ER_PLAYER_PLAYER_W38_B_H
#define ER_PLAYER_PLAYER_W38_B_H

#include "common.h"
#include "actor.h"

extern void effect_w29_b_set_spell_faction(Spell *spell, s32 faction);
extern Spell *menu_spell_find_matching_slot(Spell *spell);
void player_w38_b_heal_init(Spell *spell);
#endif
