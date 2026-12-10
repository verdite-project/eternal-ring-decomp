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
extern void effect_w33_c_find_spell_target(void);
#endif
