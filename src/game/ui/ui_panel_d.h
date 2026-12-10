/* Ring spell meteor, spark burst, pillar dispatcher, and core orb effect handlers. */
#ifndef ER_UI_UI_PANEL_D_H
#define ER_UI_UI_PANEL_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "particle.h"
#include "actor.h"

typedef void (*UiPanelDFunc)(Spell *spell);

extern f32 sin_cos_table[];
extern UiPanelDFunc D_0034C830[];
extern const Vec4 D_00356020;
extern const Vec4 D_003560D0;
extern u32 game_frame_counter;

extern void item_w44_c_copy_block64(s32 *params, void *dst);
extern void effect_w45_a_offset_pos_by_rot(Spell *spell, f32 speed);
extern void effect_w29_b_set_spell_faction(Spell *spell, s32 param);
extern void func_001B9AF8(Spell *spell);
extern void ui_menu_effect_pulse_core_orb(Spell *spell);
extern void ui_menu_effect_spawn_core_orb(Spell *spell);
void ui_panel_d_init_meteor(Spell *spell);
void ui_panel_d_advance_pos(Spell *spell);
void ui_panel_d_init_spark_burst(Spell *spell);
void ui_panel_d_init_pillar(Spell *spell);
void ui_panel_d_update_pillar(Spell *spell);
void ui_panel_d_init_core_orb(Spell *spell);
void ui_panel_d_update_core_orb(Spell *spell);
#endif
