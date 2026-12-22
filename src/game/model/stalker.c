#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

void Stalker_Init(ActorCtrl *ctrl) {
    ctrl->motion.fields.flags |= 8;
    ACTOR_WORK(ctrl, ActorWorkStalker)->move_speed = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkStalker)->unk_4C = 0;
    ctrl->on_hit_a = model_behav_stalk_on_damage;
    ctrl->on_hit_b = model_behav_stalk_on_damage;
    ctrl->on_update = model_behav_stalk_update;
    ctrl->push_scale = 0.2f;
    entity_w31_d_queue_step_handler(ctrl, ACTOR_VALUE_STEP(Stalker_Idle));
}

ActorStepFn Stalker_Idle(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state++;
    }

    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x3C, 1, 0.05f);
    entity_w31_d_turn_toward_target(ctrl, 50.0f);

    return entity_w41_b_set_band_step_handler(ctrl, Stalker_MeleeAttack, model_behav_stalk_approach,
            model_behav_stalk_wait, model_behav_stalk_retreat, NULL);
}

void Stalker_MeleeAttack(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkStalker)->hit_flag = 0;
        ctrl->step_state++;
    }

    Stalker_KeepDistance(ctrl, 210.0f);
    if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
        if (actor->bones[0].frame_timer == 0x23) {
            Actor_PlaySfx(ctrl, 2);
        }

        if (ACTOR_WORK(ctrl, ActorWorkStalker)->hit_flag == 0 &&
                func_0012FC38(ctrl, 0, 0x1E, 0x55) != 0) {
            ACTOR_WORK(ctrl, ActorWorkStalker)->hit_flag = 1;
        }

        if (entity_motion_op_ba30(actor, 9) != 0) {
            if (entity_w41_b_set_band_step_handler(ctrl, NULL, model_behav_stalk_approach,
                        model_behav_stalk_wait, model_behav_stalk_retreat,
                        ACTOR_VALUE_STEP(Stalker_Idle)) != NULL) {
                return;
            }

            entity_w31_d_pick_step_handler(
                    ctrl, 0x3C, model_behav_stalk_approach, Stalker_MeleeAttack);
        }
    }
}
