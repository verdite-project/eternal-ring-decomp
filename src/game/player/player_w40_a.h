/* Player healing spell initialization helper (0x001918B8 - 0x00191907). */
#ifndef ER_PLAYER_PLAYER_W40_A_H
#define ER_PLAYER_PLAYER_W40_A_H

#include "common.h"
#include "actor.h"

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void player_w40_a_spell_init(Spell *spell);
#endif
