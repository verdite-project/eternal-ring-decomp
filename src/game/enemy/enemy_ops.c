/* Wyvern boss hit range, hit response, and death transition helpers. */
#include "enemy/enemy_ops.h"
#include "math/vec_math.h"
#include "game/math.h"
#include "actor.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 effect_sfx_and_step_motion(ActorCtrl *ctrl, s32 unused_a, s32 unused_b);
extern void enemy_w30_a_wyvern_alert(void *ctrl);
extern void enemy_w46_d_wyvern_action_takeoff(ActorCtrl *ctrl);

s32 enemy_wyvern_check_hit_range(ActorCtrl *ctrl, f32 *target_pos) {
    if (Vec_Distance3D(ctrl->actor->bones[23].mat[3], target_pos) <= D_0035C134 ||
            Vec_Distance3D(ctrl->actor->bones[24].mat[3], target_pos) <= D_0035C134) {
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_recoil);
    }

    return 1;
}

s32 enemy_wyvern_on_hit(ActorCtrl *ctrl) {
    EnemyActionFn action_fn = ((EnemyActionFn)ACTOR_WORK(ctrl, ActorWorkWalk)->sub_handler);

    if (action_fn == enemy_wyvern_action_hover) {
        return 2;
    }

    if (action_fn == enemy_wyvern_action_idle || action_fn == enemy_wyvern_action_recoil) {
        enemy_wyvern_set_action(ctrl, enemy_w46_d_wyvern_action_takeoff);
    }

    return 1;
}

void enemy_wyvern_update_death(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkWalk)->track_target = 0;
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_recoil);
    }

    if (effect_sfx_and_step_motion(ctrl, 3, 0xB) != 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_w30_a_wyvern_alert);
    }
}
