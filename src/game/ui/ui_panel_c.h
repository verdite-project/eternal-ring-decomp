/* Wind spell initialization, motion step, and state dispatchers. */
#ifndef ER_UI_UI_PANEL_C_H
#define ER_UI_UI_PANEL_C_H

#include "common.h"
#include "sdk/stdlib.h"
#include "actor.h"

typedef void (*UiPanelCFunc)(Spell *spell);

extern f32 sin_cos_table[];
extern UiPanelCFunc D_0034C790[];
extern UiPanelCFunc D_0034C7A0[];
extern UiPanelCFunc D_0034C7A8[];

extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 speed);
extern void effect_w33_c_find_spell_target(void);
extern void effect_w46_e_bind_spell_target(Spell *spell);
void ui_panel_c_init_wind_blade(Spell *spell);
void ui_panel_c_step_wind_blade(Spell *spell);
void ui_panel_c_init_tornado(Spell *spell);
void ui_panel_c_dispatch_tornado(Spell *spell);
void ui_panel_c_init_cyclone(Spell *spell);
void ui_panel_c_dispatch_cyclone(Spell *spell);
void ui_panel_c_init_gale(Spell *spell);
void ui_panel_c_dispatch_gale(Spell *spell);
#endif
