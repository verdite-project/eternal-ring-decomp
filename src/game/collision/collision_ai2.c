/* Hover entity update, voice free, hit, alert rise, and death callbacks (0x00144930 - 0x00144B27). */
#include "common.h"
#include "collision/collision_ai.h"
#include "actor.h"

extern s32 effect_burst_run(void *ctrl, void *target);
extern s32 effect_motion_mask_primary(void *ctrl, s32 anim_base);
extern s32 effect_sfx_motion_primary(void *ctrl, s32 anim_base);
// match: entity_ops.h omits trailing f32 volume parameter passed implicitly in $f12
extern u8 entity_alloc_voice(void *slot, s32 index, s32 param_a, f32 *pos, f32 volume);
extern void entity_free_voice(void *slot, s32 stop_flag);
extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern s32 func_0012F9C0(void *ctrl, s32 channel);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void func_00144520(ActorCtrl *ctrl, ModelInstance *actor);

void hover_entity_update(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
    actor->rot[0] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[1];
    actor->bones[1].rot[2] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[2];
    if ((ctrl->active != 0) && (entity_w31_d_get_step_handler(ctrl) != ctrl->on_damage)) {
        entity_alloc_voice(ctrl, 4, 0x7F, ctrl->actor->pos, 2000.0f);
        func_00144DE0(ctrl, actor);
    }
}

void hover_entity_free_voice(ActorCtrl *ctrl) {
    entity_free_voice(ctrl, 1);
}

void hover_entity_on_hit(ActorCtrl *ctrl, ModelInstance *actor) {
    ctrl->velocity[1] += 0.1f;
    if (effect_sfx_motion_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, func_00144520);
    }

    ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed *= 0.999f;
    hover_entity_apply_velocity(ctrl, actor);
}

void hover_entity_on_alert_rise(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 next_vel;

    if (ctrl->step_state == 0) {
        func_0012F9C0(ctrl, 2);
        ACTOR_WORK(ctrl, ActorWorkAnchor)->prev_dist = 0.0f;
    }

    if (effect_motion_mask_primary(ctrl, 8) != 0) {
        entity_w31_d_queue_step_handler(ctrl, func_00144520);
    }

    ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed *= 0.999f;
    hover_entity_apply_velocity(ctrl, actor);
    next_vel = ACTOR_WORK(ctrl, ActorWorkAnchor)->prev_dist + 0.2f;
    ACTOR_WORK(ctrl, ActorWorkAnchor)->prev_dist = next_vel;
    actor->pos[1] += next_vel;
}

void hover_entity_on_death(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        hover_entity_release_trail_fx(ctrl);
    }

    effect_burst_run(ctrl, actor);
}
