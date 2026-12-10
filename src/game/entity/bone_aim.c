#include "common.h"
#include "game/entity.h"
#include "game/math.h"

void Bone_AimAtPoint(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        AimLimits *limits, f32 rate) {
    sceVu0FMATRIX basis;

    entity_w31_d_build_aim_basisInline(
            basis, &actor->bones[parent_idx], actor->bones[bone_idx].local_pos, target_pos, limits);
    Bone_EaseRotTowardMatrix(actor->bones[bone_idx].rot, basis, rate);
}
