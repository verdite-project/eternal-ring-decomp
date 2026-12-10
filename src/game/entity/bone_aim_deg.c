#include "common.h"
#include "game/entity.h"

void Bone_AimAtPointDeg(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        f32 *limits_deg, f32 rate, f32 pitch_offset) {
    sceVu0FMATRIX basis;
    sceVu0FMATRIX reserved; /* never used; retail reserves its frame space */
    AimLimits limits_rad;
    f32 *limit;
    s32 i;

    (void)reserved;
    /* the four limits in member order, as the degree table lists them */
    limit = &limits_rad.pitch_min;
    for (i = 0; i < 4; i++) {
        limit[i] = (limits_deg[i] * PI) / 180.0f;
    }

    entity_w31_d_build_aim_basisInline(basis, &actor->bones[parent_idx],
            actor->bones[bone_idx].local_pos, target_pos, &limits_rad);
    entity_act_h_rot_matrix_x(basis, basis, (pitch_offset * PI) / 180.0f);
    Bone_EaseRotTowardMatrix(actor->bones[bone_idx].rot, basis, rate);
}
