/* Map creature swoop and idle behavior state machine (0x00151800 - 0x00151CFC). */
#include "common.h"
#include "map/map_w30_d.h"
#include "actor.h"
#include "game/effect.h"
#include "game/entity.h"

extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 speed);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
extern void *entity_ctrl_spawn_bone_back_fx(ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void effect_behav_init_slot(ActorCtrl *ctrl, ModelInstance *actor, s32 slot_idx);
extern void effect_behav_emerge_step(ActorCtrl *ctrl, ModelInstance *actor);
extern void effect_behav_raise_head(ActorCtrl *ctrl, ModelInstance *actor);
extern void effect_behav_primary_update(ActorCtrl *ctrl, ModelInstance *actor);
extern void effect_behav_retract_step(ActorCtrl *ctrl, ModelInstance *actor);

void map_w30_d_enter(ActorCtrl *ctrl) {
    entity_w31_d_queue_step_handler(ctrl, map_w30_d_init);
}

void map_w30_d_init(ActorCtrl *ctrl, ModelInstance *init_arg) {
    func_0012B0D0(init_arg);
    ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 2, 0xC, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xD, 0x12, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x13, 0x20, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x24, 0x26, 1);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0, 1, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x28, 0x32, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x34, 0x3E, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x21, 0x23, 4);
    ctrl->actor->bones[51].skip_anim = 1;
    ctrl->actor->bones[39].skip_anim = 1;
    ctrl->on_update = effect_behav_primary_update;
    ctrl->on_damage = effect_behav_retract_step;
    ctrl->flags |= 0xA;
    ACTOR_ACTION_BITS(ctrl) &= ~((u64)1 << 50);
    ctrl->push_scale = D_0035BF94;
    effect_behav_init_slot(ctrl, init_arg, 1);
    entity_act_c_blend_channels(ctrl, 3, 0, 1, 1, 1, 1.0f);
    entity_w31_d_call_step_handler(ctrl, map_w30_d_idle_choose);
}

void map_w30_d_dive_reset(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        // match: retail passes ctrl in $a0 before effect_behav_rand_slot
        effect_behav_init_slot(ctrl, actor, ((s32 (*)(ActorCtrl *))effect_behav_rand_slot)(ctrl));
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
        entity_act_c_blend_channels(ctrl, 3, 0xB, 1, 1, 0, 1.0f);
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        if (entity_motion_op_ba30(actor, 0xB) != 0) {
            entity_act_c_blend_channels(ctrl, 3, 0, 1, 1, 1, 1.0f);
            entity_w31_d_queue_step_handler(ctrl, map_w30_d_idle_choose);
        } else {
            ACTOR_WORK(ctrl, ActorWorkAim)->phase = 1;
            effect_behav_init_slot(ctrl, actor, ACTOR_WORK(ctrl, ActorWorkAim)->move_timer);
        }

        break;
    }
}

void map_w30_d_idle_choose(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        ctrl->wait_timer = entity_rand_range(0x1E, 0x3C);
        ctrl->step_state++;
        break;
    case 1:
        if (entity_act_c_is_anim_finished(actor, 0, 0) != 0) {
            if (entity_act_d_rand_percent() >= 0x33) {
                entity_w31_d_call_step_handler(ctrl, effect_behav_emerge_step);
            } else {
                entity_w31_d_call_step_handler(ctrl, map_w30_d_swoop_step);
            }
        }

        break;
    }
}

void map_w30_d_swoop_step(ActorCtrl *ctrl, ModelInstance *actor) {
    s16 state = ctrl->step_state;
    u16 bone_state;

    switch (state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
        if (entity_act_c_blend_channels(ctrl, 5, 8, ctrl->step_timer, 0x32, 0, 0.1f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        if (actor->bones[0].frame_timer >= 0xAU) {
            ACTOR_WORK(ctrl, ActorWorkAim)->track_target = state;
            bone_state = actor->bones[0].frame_timer;
            if (bone_state == 0x19 || bone_state == 0x1E || bone_state == 0x2D) {
                entity_ctrl_spawn_bone_back_fx(ctrl, 0xA3, 0, 0x23);
            }
        }

        if (entity_act_c_is_anim_finished(actor, 0, 8) != 0 && ctrl->step_timer >= 0x79) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_act_c_blend_channels(ctrl, 5, 0, ctrl->step_timer, 0x3C, 1, 0.1f) != 0) {
            entity_w31_d_queue_step_handler(ctrl, effect_behav_raise_head);
        }

        break;
    }

    if (ACTOR_WORK(ctrl, ActorWorkAim)->track_target != 0) {
        if (actor->bones[40].frame_timer < 0x2DU) {
            entity_w31_d_turn_toward_target(ctrl, D_0035BFD4);
        } else {
            entity_w31_d_turn_toward_target(ctrl, D_0035BFD8);
        }
    }
}
