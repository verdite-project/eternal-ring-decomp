/* Map spell effect dispatch, target sync, and fade helpers. */
#ifndef ER_MAP_MAP_WORLD_H
#define ER_MAP_MAP_WORLD_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*MapSpellStateFunc)(Spell *spell);

extern MapSpellStateFunc D_0034C238[];
extern MapSpellStateFunc D_0034C250[];
extern MapSpellStateFunc D_0034C268[];
extern const Vec4 effect_color_128_vec4;
extern MapSpellStateFunc D_0034C278[];
extern const Vec4 D_00355E90;
#endif
