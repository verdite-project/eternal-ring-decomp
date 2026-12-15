#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

void PatrolFlyer_Init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->wing_angle_a = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0;
    ctrl->motion.fields.flags = (ctrl->motion.fields.flags | 8) & 0xFC;
    ctrl->on_damage = collision_w47_h_fall_and_deactivate;
    ctrl->on_update = collision_act_a_wing_flap_update;
    ctrl->unk_E0 = collision_act_a_free_voice;
    collision_act_a_sync_spawn_pos(ctrl);
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = ctrl->actor->rot[1];
    ctrl->actor->bones[24].skip_anim = 1;
    ctrl->actor->bones[3].skip_anim = 1;
    ctrl->actor->bones[4].skip_anim = 1;
    ctrl->actor->bones[14].skip_anim = 1;
    ctrl->actor->bones[14].rot[0] = 0.0f;
    if (ctrl->actor->limits.clip_dist == 0.0f) {
        ctrl->actor->limits.clip_dist = 2000.0f;
    }

    if (ctrl->actor->engage_range == 0.0f) {
        ctrl->actor->engage_range = 300.0f;
    }

    if (map_zone_c_is_parent_dead(ctrl) != 0) {
        entity_act_e_deactivate(ctrl);

        return;
    }

    entity_w31_d_queue_step_handler(ctrl, PatrolFlyer_Hover);
}

void PatrolFlyer_Hover(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 local_vel[4];
    f32 delta[4];
    f32 peer_vel[4];
    f32 rise;
    ActorCtrl *peer;

    if (ctrl->step_state == 0) {
        effect_set_origin(ctrl, ctrl->anchor_pos);
        ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
        ctrl->step_state++;
    }

    if (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0) {
        ctrl->wait_timer--;
        if (ctrl->wait_timer < 0) {
            entity_w31_d_queue_step_handler(ctrl, PatrolFlyer_Engage);

            return;
        }
    } else if (collision_w36_b_should_engage_target(ctrl) != 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
        ctrl->wait_timer = entity_rand_range(1, 120);
    }

    entity_turn_toward_pos(ctrl, ctrl->anchor_pos, 4.0f);
    Actor_WorldToLocalPos(delta, actor, ctrl->anchor_pos);
    rise = entity_rand_range_f32(D_0035BB14, D_0035BB18);
    local_vel[0] = (delta[0] > 0.0f) ? rise : -rise;
    local_vel[1] = D_0035BB1C;
    local_vel[1] += (delta[1] > 0.0f) ? rise * 0.1f : -rise * 3.0f;
    local_vel[2] = (delta[2] > D_0035BB08) ? rise * 0.2f : -rise;
    if (delta[2] < 300.0f || delta[2] > 1000.0f) {
        peer = entity_w49_c_find_nearest_peer(ctrl, D_0035BB10);
        if (peer != NULL) {
            entity_actor_world_to_local_delta(peer_vel, actor, peer->velocity);
            if (peer_vel[0] * local_vel[0] >= 0.0f) {
                local_vel[0] = -local_vel[0];
            }
        }
    }

    entity_w31_d_move_local_velocity(ctrl, local_vel, 8.0f);
}
