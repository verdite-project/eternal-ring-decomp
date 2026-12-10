#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void Strafe_HopAroundTarget(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorCtrl *peer;
    f32 local[4];
    f32 side;
    u16 frame;

    ACTOR_WORK(ctrl, ActorWorkStrafe)->track_target = 1;
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 0xA, ctrl->step_timer, 0xF, 1, 0.1f) != 0) {
            ACTOR_WORK(ctrl, ActorWorkStrafe)->hops_left = entity_rand_range(0x14, 0x1E);
            ACTOR_WORK(ctrl, ActorWorkStrafe)->damping = strafe_rest_damping;
            ctrl->step_state++;
        }

        break;
    case 1:
        frame = actor->bones[0].frame_timer;
        if (frame == 0x13 || frame == 0x2F) {
            side = 0.0f;
            peer = entity_w49_c_find_nearest_peer(ctrl, 110.0f);
            if (peer != NULL) {
                Actor_WorldToLocalPos(local, actor, peer->actor->pos);
                if (local[0] < 0.0f) {
                    side = 0.25f * strafe_hop_speed;
                } else {
                    side = -strafe_hop_speed * 0.25f;
                }
            }

            entity_w31_d_turn_toward_target(ctrl, 50.0f);
            entity_w44_e_set_strafe_velocity(ctrl, side, strafe_hop_speed);
            ACTOR_WORK(ctrl, ActorWorkStrafe)->damping = strafe_hop_damping;
        } else {
            if (frame == 9 || frame == 0x22) {
                ACTOR_WORK(ctrl, ActorWorkStrafe)->hops_left--;
                ACTOR_WORK(ctrl, ActorWorkStrafe)->damping = strafe_rest_damping;
                if (ACTOR_WORK(ctrl, ActorWorkStrafe)->hops_left < 0) {
                    entity_w31_d_queue_step_handler(ctrl, enemy_act_c_hover_wait);

                    return;
                }

                if (enemy_w30_a_linked_dist_xz(ctrl) <= 500.0f) {
                    void *handler = enemy_act_c_get_linked_handler(ctrl);

                    if (handler == HomeReturn_WalkHome) {
                        entity_w31_d_queue_step_handler(ctrl, handler);

                        return;
                    }
                }

                switch (entity_ctrl_get_target_band(ctrl)) {
                case 0:
                    entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);

                    return;
                case 1:
                case 2:
                case 3:
                    if (entity_w30_e_is_target_visible(ctrl) == 0) {
                        entity_w31_d_queue_step_handler(ctrl, HomeReturn_WatchTarget);

                        return;
                    }

                    break;
                case 4:
                    if (ctrl->step_timer > 0x78 && enemy_act_c_check_linked_los(ctrl) != 0) {
                        entity_w31_d_queue_step_handler(ctrl, HomeReturn_WatchTarget);

                        return;
                    }

                    break;
                }
            }

            if (ACTOR_WORK(ctrl, ActorWorkStrafe)->damping == strafe_rest_damping) {
                entity_w31_d_turn_toward_target(ctrl, strafe_turn_rate);
            }

            ctrl->velocity[0] *= ACTOR_WORK(ctrl, ActorWorkStrafe)->damping;
            ctrl->velocity[2] *= ACTOR_WORK(ctrl, ActorWorkStrafe)->damping;
        }

        actor->pos[0] += ctrl->velocity[0];
        actor->pos[2] += ctrl->velocity[2];
        break;
    }
}
