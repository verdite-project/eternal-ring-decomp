#include "common.h"
#include "libdev/libdev_ops.h"
#include "game/math.h"
#include "actor.h"
#include "game/libdev.h"

s32 actor_update_range_flag(ActorCtrl *slot) {
    f32 diff[4];
    ModelInstance *actor = slot->actor;

    Vector_Subtract(diff, actor->pos, game_camera.pos);
    if (actor->range_sq < diff[0] * diff[0] + diff[2] * diff[2]) {
        actor->flags |= 0x40;

        return 1;
    }

    actor->flags &= 0xFFBF;

    return 0;
}
