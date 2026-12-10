#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/player.h"

void PerchFlyer_Update(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 frame;
    f32 speed;

    if (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0) {
        frame = actor->bones[6].frame_timer;
        entity_act_c_advance_ctrl(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->move_timer);
        if (actor->bones[6].frame_timer < frame) {
            if (ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] <= actor->pos[1]) {
                ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = (s32)(1024.0f / D_0035BBAC);
                ctrl->velocity[1] -= entity_rand_range_f32(D_0035BB94, D_0035BB98);
            } else {
                ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = (s32)(1024.0f / D_0035BBB0);
            }

            Actor_PlaySfx(ctrl, 2);
        }

        speed = ctrl->velocity[1] + D_0035BB9C;
        ctrl->velocity[1] = speed;
        if (speed > D_0035BBA4) {
            ctrl->velocity[1] = D_0035BBA4;
        }

        if (ctrl->velocity[1] < D_0035BBA0) {
            ctrl->velocity[1] = D_0035BBA0;
        }

        actor->pos[1] += ctrl->velocity[1];
    } else {
        entity_act_c_advance_ctrl(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->move_timer);
        ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0;
    }

    entity_act_h_ease_f32_clamped(
            &actor->pos[1], ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2], 0.1f, 0.5f);
    actor->bones[1].rot[2] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0];
    if (ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] != 0.0f) {
        entity_act_h_ease_angle_toward(&ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0], 0.0f, 25.0f);
    }

    if ((ctrl->unk_78 & 1) && entity_w31_d_get_step_handler(ctrl) == player_flyer_return_anchor) {
        if (!(ctrl->velocity[0] * ctrl->fly_dir[0] + ctrl->velocity[2] * ctrl->fly_dir[2] >=
                    0.0f)) {
            entity_w31_d_queue_step_handler(ctrl, collision_w46_c_flyer_turn_back);
        }
    }
}
