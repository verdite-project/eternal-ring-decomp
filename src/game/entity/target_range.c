#include "common.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"
#include "game/player.h"

static inline f32 entity_ctrl_abs_height_diff_refInline(ActorCtrl *ctrl) {
    return (f32)fabs((f64)(player_eye_height_offset[0] - ctrl->actor->pos[1]));
}

s32 Actor_CalcTargetBand(ActorCtrl *ctrl, ActorTargetRange *range) {
    ModelInstance *actor;
    f32 yaw;
    f32 angle;
    f32 dist;
    s32 band;

    if (range->max_y < entity_ctrl_abs_height_diff_refInline(ctrl)) {
        return 4;
    }

    if (range->max_angle < PI) {
        actor = ctrl->actor;
        yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
        angle = actor->rot[1] + TWO_PI;
        if (fabs((f64)entity_act_h_wrap_angle_diff(
                    yaw, angle - (f32)(s32)(angle / TWO_PI) * TWO_PI - PI)) >= range->max_angle) {
            return 4;
        }
    }

    dist = Vec_DistanceXZ(ctrl->actor->pos, ctrl->target_pos);
    for (band = 0; band < 4; band++) {
        if (dist <= range->thresholds[band]) {
            break;
        }
    }

    return band;
}
