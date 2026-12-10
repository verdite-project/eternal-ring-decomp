/* Ring spell target checks, ground snap, and orb scale visual helpers. */
#ifndef ER_UI_UI_MENU_H
#define ER_UI_UI_MENU_H

#include "common.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "core/game.h"
#include "game/math.h"
#include "ring/ring_spell.h"
#include "actor.h"

typedef struct {
    f32 min_height; /* 0x00 */
    f32 probe_y; /* 0x04 */
    f32 out_height; /* 0x08 */
} UiMenuProbeBounds;

extern f32 sin_cos_table[];
extern const Vec4 D_00356020;
extern const Vec4 D_003560D0;
extern ModelInstance *stage_actor_model_slots;

extern s32 effect_w29_b_get_target_bounds(void *probe_pos, f32 *out_a, f32 *out_b, f32 radius);
void ui_menu_effect_clear_active_flag(Spell *spell);
s32 ui_menu_effect_check_target_flag40(Spell *spell);
s32 ui_menu_effect_check_target_flag20(Spell *spell);
s32 ui_menu_effect_probe_bounds(void *probe_pos, UiMenuProbeBounds *bounds);
s32 ui_menu_effect_has_active_sibling(Spell *spell);
u64 ui_menu_effect_check_target_flag80(Spell *spell);
void ui_menu_effect_aim_player_bones(Spell *spell);
s32 ui_menu_effect_is_above_ground(Spell *spell, f32 *out_pos);
s32 ui_menu_effect_snap_to_ground(Spell *spell, f32 *out_pos);
void ui_menu_effect_spawn_core_orb(Spell *spell);
void ui_menu_effect_pulse_core_orb(Spell *spell);
void ui_menu_effect_calc_pulse_scale(Spell *spell, f32 *out_scale);
#endif
