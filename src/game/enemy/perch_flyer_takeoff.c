#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/player.h"

void PerchFlyer_TakeOff(ActorCtrl *ctrl, ModelInstance *target) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = target->pos[1] - 200.0f;
        entity_w44_e_set_forward_velocity(ctrl, -D_0035BB90);
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = target->rot[1];
        ctrl->step_state++;
    }

    entity_w31_d_scale_velocity_and_move(ctrl, 0.9999f);
    entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f);
    entity_act_h_ease_angle_toward(target->rot, -0.7853982f, 20.0f);
    if (entity_lerp_actor_yaw(
                ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], PI, ctrl->step_timer, 30) != 0) {
        entity_w31_d_queue_step_handler(ctrl, player_flyer_dispatch);
    }
}
