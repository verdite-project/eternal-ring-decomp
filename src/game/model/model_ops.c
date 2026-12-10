/* Model combat damage reaction, sight check, and push helpers. */
#include "common.h"
#include "model/model_ops.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/math.h"

// match: caller passes 0 (NULL) as s32 for optional f32 * out-vector
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern f32 entity_ctrl_abs_target_angle(ActorCtrl *ctrl, f32 *pos);
extern f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_abs_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void entity_w48_i_player_alert_push(ActorCtrl *ctrl, ModelInstance *target);

s32 model_combat_on_damage(ActorCtrl *ctrl, ModelDamageInfo *damage) {
    f32 push_dir[4];

    if (ACTOR_WORK(ctrl, ActorWorkAim)->track_target == 0) {
        return 1;
    }

    if (entity_ctrl_abs_target_angle(ctrl, ctrl->actor->pos) > 572.95776f) {
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;

        return 1;
    }

    if (entity_w31_d_get_step_handler(ctrl) == entity_w48_i_player_alert_push) {
        return 0;
    }

    Vector_Subtract(push_dir, damage->hit_pos, damage->attacker_pos);
    push_dir[1] = 0.0f;
    Vector_Scale(ctrl->velocity, push_dir, 3.0f);
    func_0012F9C0(ctrl, 3);
    entity_w31_d_queue_step_handler(ctrl, entity_w48_i_player_alert_push);

    return 2;
}

s32 model_combat_can_attack(ActorCtrl *ctrl, ModelInstance *target) {
    f32 delta[4];
    f32 yaw_diff;
    f32 *target_pos;

    yaw_diff = entity_w31_d_abs_turn_toward_target(ctrl, 15.0f);
    entity_w31_d_move_forward_xz_velocity(ctrl, 0.4f, 8.0f);
    if ((entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->target_pos) != 0) &&
            (entity_w47_d_clamp_pos_radius(0, ctrl, target->pos) != 0)) {
        return 0;
    }

    if (yaw_diff > 0.5235988f) {
        return 0;
    }

    target_pos = ctrl->target_pos;
    delta[0] = target_pos[0] - target->pos[0];
    delta[2] = target_pos[2] - target->pos[2];

    return (delta[0] * ctrl->velocity[0] + delta[2] * ctrl->velocity[2]) >= 0.0f;
}

f32 model_combat_apply_push(ActorCtrl *ctrl, ModelInstance *target, f32 scale) {
    f32 push_len = model_combat_step_push(ctrl, scale);

    Vector_Add(target->pos, target->pos, ctrl->velocity);

    return push_len;
}

f32 model_combat_step_push(ActorCtrl *ctrl, f32 scale) {
    Vector_Scale(ctrl->velocity, ctrl->velocity, scale);

    return sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]);
}
