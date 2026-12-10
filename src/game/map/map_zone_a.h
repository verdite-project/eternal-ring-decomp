/* Map healing, orb, and cure spell initialization and update dispatch helpers. */
#ifndef ER_MAP_MAP_ZONE_A_H
#define ER_MAP_MAP_ZONE_A_H

#include "common.h"
#include "actor.h"

typedef void (*MapZoneAStateFunc)(Spell *spell);

extern MapZoneAStateFunc D_0034C208[];

extern void effect_w33_c_find_spell_target(void);
extern void effect_w29_b_set_spell_faction(Spell *spell, s32 param);
extern Spell *menu_spell_find_matching_slot(Spell *spell);
void map_zone_a_heal_init_a(Spell *spell);
void map_zone_a_orb_update(Spell *spell);
void map_zone_a_cure_init(Spell *spell);
void map_zone_a_heal_init_b(Spell *spell);
#endif
