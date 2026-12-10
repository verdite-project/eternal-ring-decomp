/* Ring cast spell target-sync, seek, and state dispatcher helpers. */
#ifndef ER_RING_RING_CAST_I_H
#define ER_RING_RING_CAST_I_H

#include "common.h"
#include "game/math.h"
#include "actor.h"

typedef void (*RingCastIStateFunc)(Spell *spell);

extern RingCastIStateFunc D_0034C720[];
extern RingCastIStateFunc D_0034C730[];
extern RingCastIStateFunc D_0034C740[];

extern void effect_w33_c_find_spell_target(void);
#endif
