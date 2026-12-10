#include "common.h"
#include "game/entity.h"

void Bone_EaseRotTowardMatrix(f32 *angles, sceVu0FMATRIX mat, f32 rate) {
    sceVu0FVECTOR target;
    s32 i;

    entity_get_target_vec(target, mat);
    for (i = 0; i < 3; i++) {
        entity_act_h_ease_angle_toward(&angles[i], target[i], rate);
    }
}
