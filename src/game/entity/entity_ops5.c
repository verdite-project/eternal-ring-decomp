#include "common.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"
#include "entity/entity_ops.h"

/* func_0012FC38 has this body inlined */
static inline s32 entity_try_applyInline(ActorCtrl *slot, s32 mode) {
    if (Actor_TestTaggedBonesHitPlayer(slot, mode) != 0) {
        func_0012C208(slot, mode);

        return 1;
    }

    return 0;
}

s32 entity_try_apply(ActorCtrl *slot, s32 mode) {
    return entity_try_applyInline(slot, mode);
}

s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame) {
    if (entity_w30_e_has_bone_state_in_range(ctrl->actor, slot, start_frame, end_frame) != 0) {
        return entity_try_applyInline(ctrl, slot);
    }

    return 0;
}
