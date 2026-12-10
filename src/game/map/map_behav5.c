/* Map sentry idle and turn state handlers. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_lerp_actor_yaw(
        ActorCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_ctrl_abs_yaw_diff_to_target(ActorCtrl *ctrl);
extern s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w47_j_sentry_action_attack(ActorCtrl *ctrl, ModelInstance *actor);

void map_sentry_action_idle(ActorCtrl *ctrl) {
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x1E, 1, 0.15f);
    entity_w41_b_set_band_step_handler(ctrl, map_sentry_action_turn, map_sentry_action_turn,
            map_sentry_action_turn, map_sentry_action_turn, NULL);
}

void map_sentry_action_turn(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 angle;
    f32 wrapped;
    f32 delta;

    if (ctrl->step_state == 0) {
        if ((actor->engage_range == 0.0f) ||
                (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 0.08726647f)) {
            entity_w31_d_call_step_handler(ctrl, map_w47_j_sentry_action_attack);

            return;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->rot[1];
        ctrl->step_state += 1;
    }

    if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 6, 0, 0.3f) != 0) {
        angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        wrapped = angle - ((s32)(angle / TWO_PI) * TWO_PI);
        delta = entity_act_h_wrap_angle_diff(
                wrapped - PI, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer += 1;
        if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->action_timer, 0x28,
                    ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], delta) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_w47_j_sentry_action_attack);
        }
    }
}
