/* Spell release, shield dispatcher, flame orb, and bolt initialization helpers. */
#ifndef ER_UI_UI_PANEL_A_H
#define ER_UI_UI_PANEL_A_H

#include "common.h"
#include "sdk/stdlib.h"
#include "particle.h"
#include "actor.h"

typedef void (*UiPanelAFunc)(Spell *spell);

extern f32 sin_cos_table[];
extern UiPanelAFunc D_0034C850[];

extern void item_w44_c_copy_block64(s32 *params, void *dst);
extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 speed);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(Spell *spell);
extern void effect_w29_b_set_spell_faction(Spell *spell, s32 param);
void ui_panel_a_release_effect(Spell *spell);
void ui_panel_a_update_shield_b(Spell *spell);
void ui_panel_a_init_flame_orb(Spell *spell);
void ui_panel_a_step_flame_orb(Spell *spell);
void ui_panel_a_init_bolt(Spell *spell);
#endif
