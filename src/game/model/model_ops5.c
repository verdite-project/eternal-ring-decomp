/* Model combat arena boundary push helper. */
#include "common.h"
#include "model/model_ops.h"
#include "actor.h"
#include "game/math.h"
#include "game/model.h"

// match: caller declares s32 effect_id to match callsite argument promotion
extern void entity_w31_a_spawn_bone_spell_simple(
        s32 effect_id, ModelInstance *actor, s32 bone_idx, f32 *offset);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);

void model_combat_arena_push(ActorCtrl *ctrl, s32 bone_idx, f32 *offset) {
    s32 inside = (Vec_DistanceXZ(arena_center_pos, ctrl->actor->pos) <= 1750.0f);

    if (inside != 0) {
        entity_w31_a_spawn_bone_spell_simple(0x17, ctrl->actor, bone_idx, offset);
        func_0012F9C0(ctrl, 7);
    } else {
        func_0012F9C0(ctrl, 6);
    }
}
