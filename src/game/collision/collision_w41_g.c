/* Boss head bone aim update (0x0013D378 - 0x0013D43B). */
#include "common.h"
#include "collision/collision_w41_g.h"
#include "actor.h"

extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern f32 entity_w31_a_calc_bone_aim_yaw_wrapped(
        ModelInstance *actor, s32 bone_idx, f32 *target_pos);
extern void *entity_w31_d_get_step_handler(CollisionW41GCtrl *ctrl);
extern void script_behav_boss_idle(CollisionW41GCtrl *ctrl);

void collision_w41_g_ease_bone_aim(CollisionW41GCtrl *ctrl, ModelInstance *actor) {
    f32 unused_vec[4];
    f32 raw_yaw;
    f32 aim_yaw;
    f32 clamped_yaw;

    if (entity_w31_d_get_step_handler(ctrl) == script_behav_boss_idle) {
        return;
    }

    raw_yaw = entity_w31_a_calc_bone_aim_yaw_wrapped(actor, 4, ctrl->target_pos) + TWO_PI;
    aim_yaw = (raw_yaw - (f32)(s32)(raw_yaw / TWO_PI) * TWO_PI) - PI;
    clamped_yaw = (aim_yaw < -0.34906587f) ? -0.34906587f
                                           : ((0.34906587f < aim_yaw) ? 0.34906587f : aim_yaw);
    entity_act_h_ease_angle_toward(&actor->bones[4].rot[1], clamped_yaw, 30.0f);
}
