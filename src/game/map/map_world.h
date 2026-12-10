/* Map spell effect dispatch, target sync, and fade helpers. */
#ifndef ER_MAP_MAP_WORLD_H
#define ER_MAP_MAP_WORLD_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*MapSpellStateFunc)(Spell *spell);

void map_spell_sky_update(Spell *spell);
void map_spell_sky_fade(Spell *spell);
void map_spell_pillar_update(Spell *spell);
void map_spell_pillar_fade(Spell *spell);
void map_spell_pillar_hide_target(Spell *spell);
void map_spell_pillar_sync_target(Spell *spell);
void map_spell_drop_update(Spell *spell);
void map_spell_drop_emerge(Spell *spell);
void map_spell_drop_flash(Spell *spell);
void map_spell_drop_fade(Spell *spell);
void map_spell_drop_hide_target(Spell *spell);
void map_spell_drop_offset_target(Spell *spell, f32 offset_y);
void map_spell_vortex_update(Spell *spell);
void map_spell_vortex_charge(Spell *spell);
void map_spell_vortex_fade(Spell *spell);

extern MapSpellStateFunc D_0034C238[];
extern MapSpellStateFunc D_0034C250[];
extern MapSpellStateFunc D_0034C268[];
extern const Vec4 effect_color_128_vec4;
extern MapSpellStateFunc D_0034C278[];
extern const Vec4 D_00355E90;

void func_001A3DD8(Spell *spell);
void func_001A3FC8(Spell *spell);
void func_001A47B0(Spell *spell);
#endif
