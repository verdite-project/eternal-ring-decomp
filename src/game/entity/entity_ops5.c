/* Entity conditional apply helper. */
#include "entity/entity_ops.h"
#include "actor.h"
#include "game/collision.h"
#include "game/entity.h"

s32 entity_try_apply(ActorCtrl *slot, s32 mode) {
    if (func_00120DA0(slot, mode) != 0) {
        func_0012C208(slot, mode);

        return 1;
    }

    return 0;
}
