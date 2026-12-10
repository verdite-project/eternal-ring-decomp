#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

void ModelCombat_CastAimedSpell(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 speed;

    switch (ctrl->step_state) {
    case 0:
        speed = 0.1f;
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0x1E, speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 1, 0xA, ctrl->step_timer, 0x1E, speed, 0) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        if (ctrl->step_timer == 0x1A) {
            entity_w30_e_spawn_aimed_spell_at_offset(
                    ctrl, 0x83, 2, actor->bones[10].mat[3], 0.0f, 0.0f);
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_motion_op_ba30(actor, 0xA) != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
        }

        break;
    }
}
