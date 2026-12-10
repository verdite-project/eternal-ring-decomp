/* Spawn position sync, active track scan, and steering approach (0x0013E8C8 - 0x0013EB27). */
#include "common.h"
#include "collision/collision_act_a.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "sdk/math.h"

extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 entity_id);

void collision_act_a_sync_spawn_pos(ActorCtrl *ctrl) {
    ActorCtrl *parent;

    parent = ctrl->parent;
    if ((parent != NULL) && (entity_w41_b_has_entity_id(parent, 0x11) != 0)) {
        Vector_Copy(ctrl->actor->pos, parent->anchor_pos);
    }

    Vector_Copy(ctrl->anchor_pos, ctrl->actor->pos);
}

s32 collision_act_a_has_active_track(ActorCtrl *ctrl) {
    if (ctrl == NULL) {
        return 0;
    }

    if ((entity_w41_b_has_entity_id(ctrl, 0xF) != 0) &&
            (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0)) {
        return 1;
    }

    if (collision_act_a_has_active_track(ctrl->child) != 0) {
        return 1;
    }

    return collision_act_a_has_active_track(ctrl->sibling) != 0;
}

void collision_act_a_steer_approach(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 aim_vec[4];
    f32 delta[4];
    f32 half_pi;
    f32 target_yaw;
    f32 step_scale;
    f32 vel_y;
    f32 xz_speed;

    half_pi = HALF_PI;
    aim_vec[0] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0];
    aim_vec[1] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1];
    aim_vec[2] = ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2];
    aim_vec[3] = 0.0f;
    target_yaw = entity_calc_xz_yaw(actor->pos, aim_vec);
    entity_act_h_ease_angle_toward(
            &ACTOR_WORK(ctrl, ActorWorkAim)->move_speed, target_yaw, D_0035BB0C);
    step_scale = entity_rand_range_f32(D_0035BB14, D_0035BB18);
    delta[0] = cosf(half_pi - ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
    vel_y = 0.2f;
    if (ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] <=
            (actor->pos[1] + ctrl->velocity[1] + D_0035BB1C)) {
        vel_y = -1.0f;
    }

    delta[1] = vel_y;
    delta[2] = sinf(half_pi - ACTOR_WORK(ctrl, ActorWorkAim)->move_speed);
    Vector_Scale(delta, delta, step_scale);
    delta[1] += D_0035BB1C;
    Vector_Add(ctrl->velocity, ctrl->velocity, delta);
    xz_speed = sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]);
    if (D_0035BB20 < xz_speed) {
        Vector_Scale(ctrl->velocity, ctrl->velocity, D_0035BB20 / xz_speed);
    }

    Vector_Add(actor->pos, actor->pos, ctrl->velocity);
}
