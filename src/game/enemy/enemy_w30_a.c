/* Enemy linked distance, empty stubs, target-band dispatch, and wyvern init entry (0x00155BA0 - 0x00155CA7). */
#include "common.h"
#include "enemy/enemy_w30_a.h"
#include "game/enemy.h"
#include "game/math.h"
#include "actor.h"
#include "game/entity.h"

f32 enemy_w30_a_linked_dist_xz(ActorCtrl *ctrl) {
    ActorCtrl *linked = ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl;

    if (linked == NULL) {
        return 0.0f;
    }

    return Vec_DistanceXZ(ctrl->actor->pos, linked->actor->pos);
}

void enemy_w30_a_nop_a(void) {}

void enemy_w30_a_nop_b(void) {}

s32 enemy_w30_a_dispatch_by_band(ActorCtrl *ctrl, void *mid_handler, void *far_handler) {
    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
        return entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);
    case 1:
    case 2:
    case 3:
        return entity_w31_d_queue_step_handler(ctrl, mid_handler);
    case 4:
        return entity_w31_d_queue_step_handler(ctrl, far_handler);
    default:
        return 0;
    }
}

void enemy_w30_a_enter_wyvern_init(ActorCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, func_00155CA8);
}
