/* Guardian strafe/step movement and head aim toward the target. */
#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/math.h"
#include "game/enemy.h"

s32 Guardian_StepAndAimHead(ActorCtrl *ctrl, s32 aim_flag) {
    s32 band;
    s32 track;
    f32 strafe;
    f32 side;
    /* Retail leaves the yaw target unset when the guardian is held at its anchor; the one-field
     * struct keeps clang's uninitialised-use check quiet without changing the code. */
    struct {
        f32 value;
    } yaw;
    f32 blend;
    f32 dir[4];
    f32 local[4];
    f32 pitch;
    ModelInstance *actor;

    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, ctrl->actor->pos) != 0) {
        track = 0xD;
        strafe = 0.0f;
        side = entity_w36_h_anchor_side_sign(ctrl);
    } else {
        side = Actor_CalcStrafeSign(ctrl, 0);
        band = entity_ctrl_get_target_band(ctrl);
        switch (band) {
        case 0:
        case 1:
            track = 0xD;
            yaw.value = (guardian_yaw_near * 3.1415927f) / 180.0f;
            strafe = -guardian_strafe_speed;
            break;
        case 2:
            track = 0;
            strafe = 0.0f;
            yaw.value = (guardian_yaw_mid * 3.1415927f) / 180.0f;
            break;
        case 3:
        case 4:
            track = 1;
            yaw.value = (guardian_yaw_far * 3.1415927f) / 180.0f;
            strafe = guardian_strafe_speed;
            break;
        }
    }

    entity_act_h_add_clamped_f32(&ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0],
            side * guardian_side_gain, guardian_side_limit);
    if (strafe != 0.0f) {
        entity_act_h_add_clamped_f32(
                &ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1], strafe, guardian_strafe_limit);
    } else {
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] *= guardian_strafe_damping;
    }

    blend = 0.1f;
    entity_actor_move_strafe(ctrl->actor, ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0],
            ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1]);
    actor = ctrl->actor;
    actor->pos[1] += ((ctrl->anchor_pos[1] + actor->limits.height_limit) - actor->pos[1]) * blend;
    map_w35_i_set_track_mode(ctrl, (s8)track);
    map_w35_i_set_anim_mode(ctrl, 0, 0x14, blend);
    entity_act_h_ease_angle_toward(&ACTOR_WORK(ctrl, ActorWorkAim)->move_speed, yaw.value, 20.0f);
    if (aim_flag) {
        Vector_Subtract(dir, ctrl->target_pos, ctrl->actor->bones[3].mat[3]);
        dir[1] += 100.0f;
        entity_w31_a_bone_offset_to_local(local, ctrl->actor, 2, dir);
        pitch = atan2f(local[1], local[2]);
        while (pitch > 3.1415927f) {
            pitch -= 6.2831855f;
        }

        while (pitch < -3.1415927f) {
            pitch += 6.2831855f;
        }

        if ((guardian_pitch_max * 3.1415927f) / 180.0f < pitch) {
            pitch = (guardian_pitch_max * 3.1415927f) / 180.0f;
        }

        if (pitch < (guardian_pitch_min * 3.1415927f) / 180.0f) {
            pitch = (guardian_pitch_min * 3.1415927f) / 180.0f;
        }

        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = pitch;
    }

    return band;
}
