#include "common.h"
#include "sdk/math.h"
#include "game/entity.h"

f32 Actor_CalcBoneTargetAngles(
        f32 *out_angles, ModelInstance *actor, s32 bone_idx, f32 *target_pos) {
    f32 local[4];

    entity_w31_a_world_to_bone_local(local, actor, bone_idx, target_pos);
    out_angles[0] = atan2f(-local[1], sqrtf(local[0] * local[0] + local[2] * local[2]));
    out_angles[1] = atan2f(local[0], local[2]);
    out_angles[2] = out_angles[3] = 0.0f;

    return out_angles[1];
}
