/* Sentry scout per-frame update callback (0x001430E0). */
#include "common.h"
#include "collision/collision_ops.h"
#include "actor.h"

extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern void entity_w44_e_set_strafe_velocity(void *ctrl, f32 vel_x, f32 vel_z);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void func_00142A68(ActorCtrl *ctrl, void *target);
extern void map_w48_b_sentry_track(ActorCtrl *ctrl, ModelInstance *actor);

void sentry_scout_update(ActorCtrl *ctrl, void *target) {
    ModelInstance *actor;
    s32 next_cooldown;

    if ((entity_w31_d_get_step_handler(ctrl) != func_00142A68) &&
            (entity_w31_d_get_step_handler(ctrl) != map_w48_b_sentry_track)) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x *= D_0035BC28;
        ACTOR_WORK(ctrl, ActorWorkCombat)->vel_z *= D_0035BC28;
    }

    entity_w44_e_set_strafe_velocity(ctrl, ACTOR_WORK(ctrl, ActorWorkCombat)->vel_x,
            ACTOR_WORK(ctrl, ActorWorkCombat)->vel_z);
    actor = ctrl->actor;
    actor->pos[0] += ctrl->velocity[0];
    actor->pos[2] += ctrl->velocity[2];
    next_cooldown = ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown - 1;
    ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown = next_cooldown;
    if (next_cooldown < 0) {
        ACTOR_WORK(ctrl, ActorWorkCombat)->cooldown = 0;
    }

    entity_act_c_step_ctrl(ctrl, target);
}
