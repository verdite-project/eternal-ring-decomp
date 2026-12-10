/* Map object effect node cleanup helper (0x0014E2C8 - 0x0014E2E8). */
#include "common.h"
#include "map/map_w30_c.h"
#include "actor.h"
#include "game/map.h"

void map_w30_c_clear_effect(ActorCtrl *ctrl) {
    MapW30CEffect *effect = ACTOR_WORK(ctrl, ActorWorkEffect)->effect;

    if (effect != NULL) {
        ACTOR_WORK(ctrl, ActorWorkEffect)->effect = NULL;
        effect->stop_flag = 1;
    }
}
