/* Player spell state initialization and update dispatcher. */
#ifndef ER_PLAYER_PLAYER_W34_B_H
#define ER_PLAYER_PLAYER_W34_B_H

#include "common.h"
#include "actor.h"

typedef void (*PlayerW34BStateFunc)(Spell *spell);

extern PlayerW34BStateFunc D_0034C1F8[];

extern void effect_w33_c_find_spell_target(Spell *spell);
extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void player_w34_b_spell_init(Spell *spell);
void player_w34_b_spell_update(Spell *spell);
#endif
