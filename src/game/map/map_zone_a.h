/* Map healing, orb, and cure spell initialization and update dispatch helpers. */
#ifndef ER_MAP_MAP_ZONE_A_H
#define ER_MAP_MAP_ZONE_A_H

#include "common.h"
#include "actor.h"

typedef void (*MapZoneAStateFunc)(Spell *spell);

extern MapZoneAStateFunc D_0034C208[];

extern void effect_w33_c_find_spell_target(void);
#endif
