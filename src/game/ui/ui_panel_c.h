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

extern void effect_w33_c_find_spell_target(void);
#endif
