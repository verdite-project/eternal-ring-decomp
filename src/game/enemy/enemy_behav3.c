/* Enemy strafe approach and orbit flip helpers (0x00148210 - 0x0014835F). */
#include "common.h"
#include "enemy/enemy_behav.h"
#include "actor.h"
#include "game/entity.h"
#include "sdk/math.h"

extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);

s32 enemy_update_strafe_approach(ActorCtrl *ctrl) {
    ModelInstance *actor;
    f32 yaw;

    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer += 1;
    actor = ctrl->actor;
    if (ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer != 2) {
        ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 2;
        yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] =
                (yaw - (f32)(s32)(yaw / TWO_PI) * TWO_PI) - PI;
    } else {
        entity_act_h_ease_angle_toward(
                &actor->rot[1], ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2], 20.0f);
        entity_motion_op_b890(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->track_target,
                ACTOR_WORK(ctrl, ActorWorkAim)->move_timer, 6, 0, 0.3f);
        if (sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]) <=
                D_0035BD50) {
            return 1;
        }
    }

    entity_w31_d_scale_velocity_and_move(ctrl, D_0035BD40);

    return 0;
}

void enemy_flip_orbit_dir(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkAim)->move_speed == 1.0f) {
        enemy_set_orbit_dir(ctrl, -1.0f);

        return;
    }

    enemy_set_orbit_dir(ctrl, 1.0f);
}
