#include "common.h"
#include "actor.h"
#include "include_asm.h"
#include "game/enemy.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/player.h"
#include "sdk/stdlib.h"

void PatrolFlyer_Engage(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 forward[4];
    f32 local_vel[4];
    f32 speed;
    s8 anim;

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->phase = 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = -1;
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = entity_rand_range(120, 240);
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state++;
    }

    if (entity_w47_d_clamp_pos_radius(NULL, ctrl, ctrl->target_pos) != 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer++;
        if (ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer <
                ACTOR_WORK(ctrl, ActorWorkAim)->action_timer) {
            entity_w31_d_queue_step_handler(ctrl, PatrolFlyer_Hover);

            return;
        }
    } else {
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
    }

    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
        if (actor->pos[1] < ctrl->target_pos[1] + 150.0f &&
                entity_ctrl_abs_height_diff_ref(ctrl) <= 150.0f) {
            entity_w31_d_queue_step_handler(ctrl, collision_w47_h_flyer_attack);
        }

    /* fallthrough */
    case 1:
    case 2:
        anim = 1;
        break;
    case 3:
    case 4:
        anim = 0;
        break;
    }

    if (anim != ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = anim;
        ctrl->step_timer = 0;
    }

    if (entity_motion_op_b890(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag, ctrl->step_timer,
                0x14, 0, 0.1f) != 0) {
        actor->anim_flags &= 0xFE;
    }

    if (entity_ctrl_get_target_band(ctrl) == 0 && player_combat_flag[0] != 0 && rand() % 100 < 6) {
        ctrl->velocity[1] -= 4.0f;
    }

    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    entity_actor_calc_forward_delta(forward, actor, 1.0f);
    if (forward[0] * ctrl->velocity[0] + forward[2] * ctrl->velocity[2] < 0.0f) {
        ctrl->velocity[0] *= 0.95;
        ctrl->velocity[2] *= 0.95;
    }

    speed = entity_rand_range_f32(0.1f, 0.35f);
    local_vel[0] = PatrolFlyer_PickStrafeSpeed(ctrl, actor, speed);
    local_vel[1] = D_0035BB1C;
    local_vel[1] +=
            (ctrl->target_pos[1] - 20.0f <= actor->pos[1]) ? (f64)(-speed * 3.0f) : speed * 0.2;
    local_vel[2] = (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer == 0) ? speed : 0.0f;
    entity_w31_d_move_local_velocity(ctrl, local_vel, 8.0f);
}

f32 PatrolFlyer_PickStrafeSpeed(ActorCtrl *ctrl, ModelInstance *actor, f32 speed) {
    f32 peer_vel[4];
    f32 own_vel[4];
    f32 dir;
    f32 yaw_diff;
    f64 abs_diff;
    ActorCtrl *peer;

    yaw_diff = entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos);
    dir = speed;
    if (!(yaw_diff >= 0.0f)) {
        dir = -dir;
    }

    abs_diff = (f64)yaw_diff;
    if (abs_diff < 0.0) {
        abs_diff = -abs_diff;
    }

    if (abs_diff <= 0.2617993950843811) {
        peer = entity_w49_c_find_nearest_peer(ctrl, D_0035BB10);
        if (peer != NULL) {
            entity_actor_world_to_local_delta(peer_vel, actor, peer->velocity);
            if (peer_vel[0] * speed >= 0.0f) {
                dir = -dir;
            }
        } else {
            entity_actor_world_to_local_delta(own_vel, actor, ctrl->velocity);
            if (own_vel[0] * speed <= 0.0f) {
                dir = -dir;
            }
        }
    }

    return dir;
}
