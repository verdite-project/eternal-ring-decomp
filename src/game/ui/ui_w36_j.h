/* Spell impact spawner and target alignment helpers (0x001B9E88 - 0x001BA037). */
#ifndef ER_UI_UI_W36_J_H
#define ER_UI_UI_W36_J_H

#include "common.h"
#include "actor.h"

typedef void (*UiW36JStateFunc)(Spell *spell);

extern f32 sin_cos_table[];
extern UiW36JStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];

extern s32 func_0017C738(Spell *spell, s32 param, f32 scale);
extern Spell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
s32 ui_w36_j_spell_spawn_impact(Spell *spell);
s32 ui_w36_j_spell_align_to_target(Spell *spell);
#endif
