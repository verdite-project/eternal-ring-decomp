/* Enemy debug menu SFX parameter editor (0x00158280 - 0x001583EF). */
#ifndef ER_ENEMY_ENEMY_W47_C_H
#define ER_ENEMY_ENEMY_W47_C_H

#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;

void enemy_w47_c_debug_menu_edit_sfx(EnemyDebugMenu *panel, ActorCtrl *ctrl);
#endif
