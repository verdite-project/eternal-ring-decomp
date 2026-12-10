/* Ring spell bolt initialization and state dispatchers (0x001B2230 - 0x001B3498). */
#ifndef ER_UI_UI_PANEL_B_H
#define ER_UI_UI_PANEL_B_H

#include "common.h"
#include "actor.h"

typedef void (*UiPanelBFunc)(Spell *spell);

extern UiPanelBFunc D_0034C7B8[];
extern UiPanelBFunc D_0034C810[];
extern UiPanelBFunc D_0034C820[];

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 speed);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void ui_panel_b_bolt_a_init(Spell *spell);
void ui_panel_b_bolt_a_update(Spell *spell);
void ui_panel_b_bolt_b_init(Spell *spell);
void ui_panel_b_bolt_b_update(Spell *spell);
void ui_panel_b_bolt_c_init(Spell *spell);
void ui_panel_b_bolt_c_update(Spell *spell);
#endif
