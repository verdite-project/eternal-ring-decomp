/* Enemy debug menu runner callback (0x00157B08 - 0x00157B4F). */
#include "common.h"
#include "enemy/enemy_w46_d.h"
#include "actor.h"
#include "game/enemy.h"

void enemy_w46_d_debug_menu_run(ActorCtrl *ctrl) {
    enemy_debug_menu.handler(&enemy_debug_menu, ctrl, ((s32)ctrl->actor->data), ctrl->actor);
    enemy_debug_menu.counter++;
}
