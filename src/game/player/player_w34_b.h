/* Player spell state initialization and update dispatcher. */
#ifndef ER_PLAYER_PLAYER_W34_B_H
#define ER_PLAYER_PLAYER_W34_B_H

#include "common.h"
#include "actor.h"

typedef void (*PlayerW34BStateFunc)(Spell *spell);

extern PlayerW34BStateFunc D_0034C1F8[];

extern void effect_w33_c_find_spell_target(Spell *spell);
#endif
