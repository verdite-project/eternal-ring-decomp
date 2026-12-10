/* Enemy debug menu runner callback (0x00157B08 - 0x00157B4F). */
#include "common.h"
#include "enemy/enemy_w46_d.h"
#include "actor.h"
#include "game/enemy.h"

void enemy_w46_d_debug_menu_run(ActorCtrl *ctrl) {
    /* retail calls the page as returning a value */
    CALL_UNPROTOTYPED(s32, enemy_debug_menu.page,
            (EnemyDebugMenu *, ActorCtrl *, ActorData *, ModelInstance *))(
            &enemy_debug_menu, ctrl, ctrl->actor->data, ctrl->actor);
    enemy_debug_menu.counter++;
}
