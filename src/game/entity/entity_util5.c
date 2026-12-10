/* Entity clamped degree bone aiming wrapper (0x0012DF30 - 0x0012DF90). */
#include "common.h"
#include "entity/entity_util.h"
#include "actor.h"
#include "game/entity.h"

void entity_aim_bone_clamped_deg(ModelInstance *actor, s32 bone_idx, s32 parent_idx,
        f32 *target_pos, f32 *limits_deg, f32 rate) {
    AimLimits limits_rad;
    f32 *limit;
    s32 i;

    /* the four limits in member order, as the degree table lists them */
    limit = &limits_rad.pitch_min;
    for (i = 0; i < 4; i++) {
        limit[i] = (limits_deg[i] * PI) / 180.0f;
    }

    Bone_AimAtPoint(actor, bone_idx, parent_idx, target_pos, &limits_rad, rate);
}
