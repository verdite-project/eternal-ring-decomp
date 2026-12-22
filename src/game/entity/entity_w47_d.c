/* Entity XZ radial clamping helper (0x0012BF08 - 0x0012C01C). */
#include "common.h"
#include "entity/entity_w47_d.h"
#include "actor.h"
#include "game/math.h"
#include "game/entity.h"

s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos) {
    f32 clamped_pos[4];
    ModelInstance *actor;
    s32 clamped;
    f32 dist_xz;

    actor = ctrl->actor;
    clamped = 0;
    Vector_Copy(clamped_pos, target_pos);
    if (actor->limits.clip_dist != 0.0f) {
        dist_xz = Vec_DistanceXZ(ctrl->anchor_pos, target_pos);
        if (actor->limits.clip_dist < dist_xz) {
            clamped_pos[0] = ctrl->anchor_pos[0];
            clamped_pos[2] = ctrl->anchor_pos[2];
            if (actor->limits.clip_dist > 0.0f) {
                clamped_pos[0] +=
                        (target_pos[0] - clamped_pos[0]) * actor->limits.clip_dist / dist_xz;
                clamped_pos[2] +=
                        (target_pos[2] - clamped_pos[2]) * actor->limits.clip_dist / dist_xz;
            }

            clamped = 1;
        }
    }

    if (out_pos != NULL) {
        Vector_Copy(out_pos, clamped_pos);
    }

    return clamped;
}
