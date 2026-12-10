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
#endif
