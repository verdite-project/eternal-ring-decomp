/* Sentry scout master-tracking strafe state (0x00142F88). */
#include "common.h"
#include "map/map_w48_b.h"
#include "actor.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void func_0012CB70(f32 *out, ModelInstance *actor, f32 *pos);
extern void func_00142A68(void *ctrl, void *target);

void map_w48_b_sentry_track(MapW48BSentryCtrl *ctrl, ModelInstance *actor) {
    f32 local_pos[4];
    f32 dir_x;
    f32 next_x;
    f32 dir_z;
    f32 next_z;

    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x14, 1, 0.1f);
    func_0012CB70(local_pos, actor, ctrl->master->actor->pos);
    dir_x = -1.0f;
    if (local_pos[0] >= 0.0f) {
        dir_x = 1.0f;
    }

    next_x = ctrl->vel_x + (dir_x * D_0035BC18);
    ctrl->vel_x = next_x;
    ctrl->vel_x =
            (next_x < -D_0035BC38) ? -D_0035BC38 : ((next_x > D_0035BC38) ? D_0035BC38 : next_x);
    dir_z = -1.0f;
    if (local_pos[2] >= D_0035BC40) {
        dir_z = 1.0f;
    }

    next_z = ctrl->vel_z + (dir_z * D_0035BC1C);
    ctrl->vel_z = next_z;
    ctrl->vel_z =
            (next_z < -D_0035BC3C) ? -D_0035BC3C : ((next_z > D_0035BC3C) ? D_0035BC3C : next_z);
    entity_w41_b_set_band_step_handler(ctrl, func_00142A68, func_00142A68, NULL, NULL, NULL);
}
