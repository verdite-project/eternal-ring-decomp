#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

void Actor_AimBoneAtTarget(
        ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 height, f32 *rates) {
    f32 target[4];

    Vector_Copy(target, actor->ctrl->target_pos);
    target[1] += height;
    entity_aim_bone_euler(actor, bone_idx, parent_idx, target, rates);
}
