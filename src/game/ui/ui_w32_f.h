/* Spell initialization and state dispatchers (0x001B5298 - 0x001B5334, 0x001B5568 - 0x001B55E8). */
#ifndef ER_UI_UI_W32_F_H
#define ER_UI_UI_W32_F_H

#include "common.h"
#include "game/math.h"
#include "actor.h"

typedef void (*UiW32FStateFunc)(Spell *spell);

extern UiW32FStateFunc D_0034C848[];

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 radius);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void ui_w32_f_spell_a_init(Spell *spell);
void ui_w32_f_spell_a_update(Spell *spell);
void ui_w32_f_spell_b_init(Spell *spell);
#endif
