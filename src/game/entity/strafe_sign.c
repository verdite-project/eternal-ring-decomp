#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

/* Retail inlines entity_w46_h_clamp_and_check_pos here. */
static inline s32 entity_w46_h_clamp_and_check_posInline(
        f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos) {
    f32 clamped_pos[4];
    s32 clamped;

    clamped = entity_w36_h_clamp_pos_xz_box(clamped_pos, ctrl, target_pos);

    return clamped | entity_w47_d_clamp_pos_radius(out_pos, ctrl, clamped_pos);
}

f32 Actor_CalcStrafeSign(ActorCtrl *ctrl, s32 use_bounds) {
    ModelInstance *actor;
    f32 dir[4];
    f32 sign;

    actor = ctrl->actor;
    if (use_bounds != 0 && entity_w46_h_clamp_and_check_posInline(NULL, ctrl, actor->pos) != 0) {
        Vector_Subtract(dir, ctrl->anchor_pos, actor->pos);
        sign = 1.0f;
        if (dir[0] * actor->world_mat[0][0] + dir[2] * actor->world_mat[0][2] >= 0.0f) {
            sign = -1.0f;
        }

        return sign;
    }

    if ((f64)entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos) < 0.0) {
        return 1.0f;
    }

    return -1.0f;
}
