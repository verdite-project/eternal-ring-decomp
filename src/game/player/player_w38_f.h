/* Player target spell initialization (0x00194440 - 0x001944E7). */
#ifndef ER_PLAYER_PLAYER_W38_F_H
#define ER_PLAYER_PLAYER_W38_F_H

#include "common.h"
#include "actor.h"

extern Spell *menu_spell_find_matching_slot(Spell *spell);
extern s32 player_w33_d_snap_to_target_center(Spell *spell);
void player_w38_f_target_spell_init(Spell *spell);
#endif
