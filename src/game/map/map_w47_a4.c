/* Map zone C guardian aim cone check (0x00151670 - 0x001516E3). */
#include "common.h"
#include "map/map_w47_a.h"
#include "actor.h"

// match: preserves retail register allocation for limit calculation
extern f32 func_0012CC68(f32 *out_angles, ModelInstance *actor, s32 bone_idx, f32 *target_pos);

s32 map_w47_a_is_target_in_aim_cone(MapW47ACtrl *ctrl) {
    f32 angles[4];
    f32 limit;

    func_0012CC68(angles, ctrl->actor, 3, ctrl->target_pos);
    limit = (D_0035BF34 * PI) / 180.0f;
    if ((angles[0] <= limit) && (angles[1] <= limit)) {
        return 1;
    }

    return 0;
}
