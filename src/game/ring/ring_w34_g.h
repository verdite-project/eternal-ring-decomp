/* Ring W34 G spell update dispatcher. */
#ifndef ER_RING_RING_W34_G_H
#define ER_RING_RING_W34_G_H

#include "common.h"
#include "actor.h"

typedef void (*RingW34GStateFunc)(Spell *spell);

extern RingW34GStateFunc D_0034C750[];

extern void effect_w33_c_find_spell_target(Spell *spell);
void ring_w34_g_update_spell(Spell *spell);
#endif
