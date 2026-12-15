#include "common.h"
#include "actor.h"
#include "game/debug.h"
#include "game/enemy.h"
#include "game/input.h"

void EnemyDebugMenu_EditBody(EnemyDebugMenu *menu, ActorCtrl *ctrl, ActorData *data) {
    s16 radius;
    s16 height;
    u16 hp;
    u16 damage_hp;
    f32 edited_radius;
    f32 edited_height;

    radius = data->radius;
    height = data->height;
    hp = data->init_hp;
    damage_hp = data->stats[7];
    enemy_debug_body_hp = hp;
    enemy_debug_body_damage_hp = damage_hp;
    enemy_debug_body_radius = radius;
    enemy_debug_body_height = height;
    DebugTune_EditS16(enemy_debug_body_lines, 4, D_0035C1B8, 0);
    edited_radius = enemy_debug_body_radius;
    edited_height = enemy_debug_body_height;
    hp = enemy_debug_body_hp;
    damage_hp = enemy_debug_body_damage_hp;
    data->init_hp = hp;
    data->stats[7] = damage_hp;
    data->radius = edited_radius;
    ctrl->actor->radius = edited_radius;
    data->height = edited_height;
    ctrl->actor->height = edited_height;
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x4000) {
        enemy_debug_menu_set_state(menu, EnemyDebugMenu_RunMainPage);
    }
}
