/* Sentry scout per-frame update callback (0x001430E0). */
#include "common.h"
#include "collision/collision_ops.h"
#include "actor.h"

extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern void entity_w44_e_set_strafe_velocity(void *ctrl, f32 vel_x, f32 vel_z);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void func_00142A68(SentryScoutCtrl *ctrl, void *target);
extern void map_w48_b_sentry_track(SentryScoutCtrl *ctrl, ModelInstance *actor);

void sentry_scout_update(SentryScoutCtrl *ctrl, void *target) {
    ModelInstance *actor;
    s32 next_cooldown;

    if ((entity_w31_d_get_step_handler(ctrl) != func_00142A68) &&
            (entity_w31_d_get_step_handler(ctrl) != map_w48_b_sentry_track)) {
        ctrl->vel_x *= D_0035BC28;
        ctrl->vel_z *= D_0035BC28;
    }

    entity_w44_e_set_strafe_velocity(ctrl, ctrl->vel_x, ctrl->vel_z);
    actor = ctrl->actor;
    actor->pos[0] += ctrl->push_x;
    actor->pos[2] += ctrl->push_z;
    next_cooldown = ctrl->cooldown - 1;
    ctrl->cooldown = next_cooldown;
    if (next_cooldown < 0) {
        ctrl->cooldown = 0;
    }

    entity_act_c_step_ctrl(ctrl, target);
}
