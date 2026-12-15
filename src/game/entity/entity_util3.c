/* Entity XZ velocity impulse and vertical step helpers (0x0012D7C0 - 0x0012DA18). */
#include "common.h"
#include "entity/entity_util.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

f32 entity_ctrl_add_forward_xz_vel(ActorCtrl *ctrl, f32 speed, f32 max_speed) {
    f32 world_delta[4];
    f32 local_delta[4];
    f32 flipped[4];
    ModelInstance *actor;
    f32 *velocity;
    f32 xz_speed;

    actor = ctrl->actor;
    velocity = ctrl->velocity;
    local_delta[0] = 0.0f;
    local_delta[1] = 0.0f;
    local_delta[2] = speed;
    local_delta[3] = 0.0f;
    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(world_delta, actor->world_mat, flipped);
    Vector_Add(velocity, velocity, world_delta);
    xz_speed = sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]);
    if (max_speed < xz_speed) {
        Vector_Scale(velocity, velocity, max_speed / xz_speed);
        xz_speed = max_speed;
    }

    return xz_speed;
}

f32 entity_ctrl_add_strafe_xz_vel(
        ActorCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed) {
    f32 world_delta[4];
    f32 local_delta[4];
    f32 flipped[4];
    ModelInstance *actor;
    f32 xz_speed;
    f32 scale;

    actor = ctrl->actor;
    local_delta[0] = strafe_speed;
    local_delta[1] = 0.0f;
    local_delta[2] = forward_speed;
    local_delta[3] = 0.0f;
    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(world_delta, actor->world_mat, flipped);
    Vector_Add(ctrl->velocity, ctrl->velocity, world_delta);
    xz_speed = sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]);
    if (max_speed < xz_speed) {
        scale = max_speed / xz_speed;
        xz_speed = max_speed;
        ctrl->velocity[0] *= scale;
        ctrl->velocity[2] *= scale;
    }

    return xz_speed;
}

s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y) {
    ModelInstance *actor;
    /* Taking the counter address keeps the clear after the flag write. */
    s16 *reset = &ctrl->motion.fields.reset_flag;

    actor = ctrl->actor;
    ctrl->motion.fields.flags &= 0xFD;
    *reset = 0;
    actor->pos[1] += delta_y;
    ACTOR_WORK(ctrl, ActorWorkAim)->height_offset += delta_y;
    if (delta_y >= 0.0f) {
        if (ACTOR_WORK(ctrl, ActorWorkAim)->max_height <= actor->pos[1]) {
            actor->pos[1] = ACTOR_WORK(ctrl, ActorWorkAim)->max_height;

            return 1;
        }
    }

    return 0;
}
