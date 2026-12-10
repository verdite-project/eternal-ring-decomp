/* Ring cast spell initialization and state dispatchers. */
#ifndef ER_RING_RING_CAST_G_H
#define ER_RING_RING_CAST_G_H

#include "common.h"
#include "actor.h"

typedef void (*RingCastGStateFunc)(Spell *spell);

extern RingCastGStateFunc D_0034C760[];
extern RingCastGStateFunc D_0034C778[];

extern void effect_w33_c_find_spell_target(void);
#endif
