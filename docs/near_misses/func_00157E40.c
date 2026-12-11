/*
 * func_00157E40 (0x157E40): near 2 of 62.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "game/debug.h"
#include "game/enemy.h"
#include "game/input.h"

void func_00157E40(EnemyDebugMenu *menu, ActorCtrl *ctrl, ActorData *data) {
    s16 radius;
    s16 height;
    u16 hp;
    u16 damage_hp;
    f32 size;
    f32 tall;

    radius = data->radius;
    height = data->height;
    hp = data->init_hp;
    damage_hp = data->stats[7];
    enemy_debug_body_edit.hp = hp;
    enemy_debug_body_edit.damage_hp = damage_hp;
    enemy_debug_body_edit.radius = radius;
    enemy_debug_body_edit.height = height;
    DebugTune_EditS16(enemy_debug_body_lines, 4, D_0035C1B8, 0);
    size = enemy_debug_body_edit.radius;
    tall = enemy_debug_body_edit.height;
    hp = enemy_debug_body_edit.hp;
    damage_hp = enemy_debug_body_edit.damage_hp;
    data->init_hp = hp;
    data->stats[7] = damage_hp;
    data->radius = size;
    ctrl->actor->radius = size;
    data->height = tall;
    ctrl->actor->height = tall;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(menu, EnemyDebugMenu_RunMainPage);
    }
}
