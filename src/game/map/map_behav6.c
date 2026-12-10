/* Map sentry callbacks and map lurker init, idle, and alert states. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"
#include "game/entity.h"
#include "game/effect.h"
#include "game/map.h"

extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void map_sentry_cleanup(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
}

void map_sentry_on_hit(ActorCtrl *ctrl) {
    if (effect_sfx_motion_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_sentry_action_idle);
    }
}

void map_sentry_on_die(ActorCtrl *ctrl, void *target) {
    if (ctrl->step_state == 0) {
        ctrl->flags &= ~1;
    }

    effect_burst_run(ctrl, target);
}

void map_lurker_init(ActorCtrl *ctrl) {
    ctrl->on_update = map_lurker_cleanup;
    ctrl->on_hit_b = ctrl->on_hit_a = map_lurker_on_hit;
    ctrl->unk_F8 = map_lurker_on_extra;
    ctrl->on_damage = map_lurker_on_die;
    entity_set_part_flag(ctrl->actor, 0xD, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xC, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 6, 9, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xE, 0x11, 2);
    if (ctrl->actor->clip_dist == 0.0f) {
        ctrl->actor->clip_dist = 1000.0f;
    }

    entity_w31_d_queue_step_handler(ctrl, map_lurker_action_idle);
}

void map_lurker_action_idle(ActorCtrl *ctrl) {
    f32 speed;

    speed = 0.2f;
    entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->step_timer, 0x1E, speed, 1);
    entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, map_lurker_action_alert,
            map_lurker_action_alert, map_lurker_action_alert, NULL);
}

void map_lurker_action_alert(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 speed;

    if (ctrl->step_state == 0) {
        func_0012F9C0(ctrl, 2);
        ctrl->step_state += 1;
    }

    speed = 0.1f;
    entity_act_c_blend_or_play(ctrl, 1, 0xC, ctrl->step_timer, 0xA, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 0, 0xC, ctrl->step_timer, 0xA, speed, 0) != 0) {
        if (entity_act_c_is_anim_finished(actor, 0, 0xC) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, func_0014A238,
                    func_00149EE8, func_00149EE8, map_lurker_action_step);
        }

        if (actor->bones[0].frame_timer >= 0xA) {
            entity_w31_d_turn_toward_target(ctrl, 20.0f);
        }
    }
}
