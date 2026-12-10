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

s32 ui_menu_effect_probe_bounds(void *probe_pos, UiMenuProbeBounds *bounds);
#endif
