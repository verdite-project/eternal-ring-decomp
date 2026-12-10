/* Peer avoidance steering helper (0x0013B438 - 0x0013B5AF). */
#include "common.h"
#include "collision/collision_w47_g.h"
#include "actor.h"
#include "game/entity.h"

extern ActorCtrl *script_behav_find_front_peer(ActorCtrl *ctrl, ActorCtrl *node, f32 *best_dist);

s32 collision_w47_g_steer_from_front_peer(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorCtrl *peer_root;
    ActorCtrl *front_peer;
    f32 best_dist;
    f32 raw_yaw;
    f32 delta_yaw;
    f32 max_turn;
    f32 clamped_rate;

    if ((peer_root = func_001313A8(ctrl)) == NULL) {
        return 0;
    }

    best_dist = 500.0f;
    if ((front_peer = script_behav_find_front_peer(ctrl, peer_root, &best_dist)) == NULL) {
        return 0;
    }

    raw_yaw = entity_calc_xz_yaw(actor->pos, front_peer->actor->pos) + TWO_PI;
    delta_yaw = entity_act_h_wrap_angle_diff(
            (raw_yaw - (f32)(s32)(raw_yaw / TWO_PI) * TWO_PI) - PI, actor->rot[1]);
    ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x += (delta_yaw >= 0.0f)
                                                        ? (-((D_0035BA84 * PI) / 180.0f) * 4.0f)
                                                        : (((D_0035BA84 * PI) / 180.0f) * 4.0f);
    max_turn = (D_0035BA7C * PI) / 180.0f;
    clamped_rate = ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x;
    if (clamped_rate < -max_turn) {
        clamped_rate = -max_turn;
    } else if (max_turn < clamped_rate) {
        clamped_rate = max_turn;
    }

    ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x = clamped_rate;

    return 1;
}
