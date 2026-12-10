/* Map zone C guardian aim cone check (0x00151670 - 0x001516E3). */
#include "common.h"
#include "map/map_w47_a.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"

s32 map_w47_a_is_target_in_aim_cone(ActorCtrl *ctrl) {
    f32 angles[4];
    f32 limit;

    Actor_CalcBoneTargetAngles(angles, ctrl->actor, 3, ctrl->target_pos);
    limit = (D_0035BF34 * PI) / 180.0f;
    if ((angles[0] <= limit) && (angles[1] <= limit)) {
        return 1;
    }

    return 0;
}
