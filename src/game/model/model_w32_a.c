/* Model creature turning, head/jaw bone aiming, and target-band aim helpers (0x001397D0 - 0x00139B38). */
#include "common.h"
#include "model/model_w32_a.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_scale_velocity_and_move(ActorCtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 turn_rate);
extern f32 entity_w31_a_calc_target_yaw_diff(ActorCtrl *ctrl, f32 *from_pos);
extern f32 entity_ctrl_yaw_diff_to_target(ActorCtrl *ctrl);
extern void entity_aim_bone_clamped_deg(ModelInstance *actor, s32 bone_idx, s32 parent_idx,
        f32 *target_pos, f32 *limits_deg, f32 rate);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);

void model_w32_a_reset_turn(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkWalk)->walk_state = 0;
    ACTOR_WORK(ctrl, ActorWorkWalk)->walk_timer = 0;
}

s32 model_w32_a_step_turn_cycle(ActorCtrl *ctrl, ModelInstance *target) {
    s32 done = 0;
    s32 turn_state = ACTOR_WORK(ctrl, ActorWorkWalk)->walk_state;
    s32 turn_timer = ACTOR_WORK(ctrl, ActorWorkWalk)->walk_timer + 1;

    switch (turn_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkWalk)->target_yaw =
                model_w32_a_calc_clamped_turn_yaw(ctrl, target, (D_0035BA38 * PI) / 180.0f);
        turn_state = 1;
    /* fall through */
    case 1:
        entity_act_h_ease_angle_toward(
                &target->rot[1], ACTOR_WORK(ctrl, ActorWorkWalk)->target_yaw, 8.0f);
        if (entity_motion_op_b890(ctrl, 0xE, turn_timer, (s16)D_0035BA3C, 0, 0.3f) != 0) {
            turn_state += 1;
            turn_timer = 0;
            ctrl->velocity[0] =
                    -cosf(HALF_PI - ACTOR_WORK(ctrl, ActorWorkWalk)->target_yaw) * D_0035BA40;
            ctrl->velocity[2] =
                    -sinf(HALF_PI - ACTOR_WORK(ctrl, ActorWorkWalk)->target_yaw) * D_0035BA40;
        }

        break;
    case 2:
        entity_w31_d_scale_velocity_and_move(ctrl, D_0035BA44);
        entity_act_h_ease_angle_toward(
                &target->rot[1], ACTOR_WORK(ctrl, ActorWorkWalk)->target_yaw, 20.0f);
        if (turn_timer >= 0x19) {
            turn_state = 3;
        }

        break;
    case 3:
        entity_w31_d_scale_velocity_and_move(ctrl, D_0035BA48);
        entity_w31_d_turn_toward_target(ctrl, 15.0f);
        if (turn_timer >= 0x22) {
            turn_state = 0;
            turn_timer = 0;
            done = 1;
        }

        break;
    }

    ACTOR_WORK(ctrl, ActorWorkWalk)->walk_state = turn_state;
    ACTOR_WORK(ctrl, ActorWorkWalk)->walk_timer = turn_timer;
    model_w32_a_play_step_sfx_on_frames(ctrl, 0x19, 0x21);

    return done;
}

f32 model_w32_a_calc_clamped_turn_yaw(ActorCtrl *ctrl, ModelInstance *target, f32 step_rad) {
    f32 sign;
    f32 delta;

    if (entity_w31_a_calc_target_yaw_diff(ctrl, target->pos) < 0.0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }

    delta = entity_act_d_wrap_angle_add(entity_ctrl_yaw_diff_to_target(ctrl), sign * step_rad);

    return entity_act_d_wrap_angle_add(
            target->rot[1], (delta < DEG_TO_RAD(-60.0f))
                                    ? DEG_TO_RAD(-60.0f)
                                    : ((delta > DEG_TO_RAD(60.0f)) ? DEG_TO_RAD(60.0f) : delta));
}

void model_w32_a_aim_head(ActorCtrl *ctrl, ModelInstance *target) {
    f32 aim_pos[4];

    aim_pos[0] = ctrl->target_pos[0];
    aim_pos[1] = ctrl->target_pos[1] + D_0035BA14;
    aim_pos[2] = ctrl->target_pos[2];
    aim_pos[3] = 0.0f;
    entity_aim_bone_clamped_deg(target, 4, 3, aim_pos, D_0032FE68, D_0035BA08);
}

void model_w32_a_aim_jaw(ActorCtrl *ctrl, ModelInstance *target) {
    entity_aim_bone_clamped_deg(target, 0x10, 3, ctrl->target_pos, D_0032FE78, D_0035BA0C);
}

s32 model_w32_a_get_target_band_and_aim(ActorCtrl *ctrl) {
    s32 band = entity_ctrl_get_target_band(ctrl);

    if (band < 4) {
        ACTOR_WORK(ctrl, ActorWorkWalk)->aim_head_flag = 1;
        ACTOR_WORK(ctrl, ActorWorkWalk)->aim_sub_flag = 1;
    }

    return band;
}
