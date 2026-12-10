/* Effect burst, push, and SFX motion helpers. */
#include "effect/effect_ops.h"
#include "entity/entity_ops.h"
#include "actor.h"
#include "game/effect.h"
#include "game/entity.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern void entity_act_e_deactivate(ActorCtrl *ctrl);

s32 effect_get_burst_count(void) {
    return 2;
}

void effect_burst_trigger(ActorCtrl *ctrl, void *target) {
    effect_burst_run(ctrl, target);
}

s32 effect_burst_run(ActorCtrl *ctrl, void *target) {
    return effect_burst_step(ctrl, target, 2);
}

s32 effect_burst_step(ActorCtrl *ctrl, void *target, s32 anim_id) {
    s16 state;
    s32 i;

    ctrl->push_scale = 0.9f;
    state = ctrl->step_state;
    ctrl->flags &= 0xF7;
    switch (state) {
    case 0:
        entity_free_voice(ctrl, 0);
        entity_play_sfx_1c6(ctrl);
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        for (i = 0; i < 7; i++) {
            entity_act_c_blend_or_play(ctrl, i, anim_id & 0xFF, ctrl->step_timer, 0xA, 0.3f, 0);
        }

        if (ctrl->step_timer >= 0x15 && entity_motion_op_ba30(target, anim_id) != 0) {
            entity_act_e_deactivate(ctrl);

            return 1;
        }

        return 0;
    default:
        return 1;
    }
}

s32 effect_push_step_primary(ActorCtrl *ctrl, s32 anim_base) {
    return effect_push_and_step_motion(ctrl, anim_base, 1);
}

s32 effect_sfx_motion_primary(ActorCtrl *ctrl, s32 anim_base) {
    return effect_sfx_and_step_motion(ctrl, anim_base, 1);
}

s32 effect_motion_mask_primary(ActorCtrl *ctrl, s32 anim_base) {
    return func_001500C8(ctrl, anim_base, 1);
}

s32 effect_push_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask) {
    ModelInstance *actor = ctrl->actor;
    f32 speed;

    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = 10.0f;
        entity_dir_xz_from_player(ctrl->velocity, actor->pos);
    } else {
        speed = ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] * 0.9f;
        ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = speed;
        if (speed >= 0.01f) {
            actor->pos[0] += speed * ctrl->velocity[0];
            actor->pos[1] += ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] * ctrl->velocity[1];
            actor->pos[2] += ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] * ctrl->velocity[2];
        }
    }

    return effect_sfx_and_step_motion(ctrl, anim_base, part_mask);
}

s32 effect_sfx_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask) {
    if (ctrl->step_state == 0) {
        entity_play_sfx_1c4(ctrl);
    }

    return func_001500C8(ctrl, anim_base, part_mask);
}
