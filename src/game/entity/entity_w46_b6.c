/* Combat attack step handler (0x00134F70 - 0x00135154). */
#include "common.h"
#include "entity/entity_w46_b.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"

void entity_w46_b_combat_attack_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 anim_speed;
    s16 state;

    if (model_combat_can_attack(ctrl, actor) == 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->phase = 0;
        entity_w31_d_queue_step_handler(ctrl, entity_w37_e_recover_push);

        return;
    }

    ACTOR_WORK(ctrl, ActorWorkLinked)->phase = 1;
    anim_speed = 0.1f;
    entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0xA, anim_speed, 1);
    state = ctrl->step_state;
    switch (state) {
    case 0:
        if ((entity_act_c_step_blend_and_play(ctrl, 1, 8, ctrl->step_timer, 0xF, anim_speed, 0) !=
                    0) &&
                (entity_act_c_is_anim_finished(actor, 1, 8) != 0)) {
            actor->anim_flags &= 0xFD;
            switch (entity_ctrl_get_target_band(ctrl)) {
            case 2:
            case 3:
                break;
            case 0:
                model_combat_step_push(ctrl, 0.2f);
            /* fallthrough */
            case 1:
                Actor_PlayAnim(actor, 1, 9, 0);
                Actor_PlaySfx(ctrl, 2);
                ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub = 0;
                ctrl->step_timer = 0;
                ctrl->step_state++;
                break;
            case 4:
                entity_w31_d_queue_step_handler(ctrl, entity_w37_e_recover_push);
                break;
            }
        }

        break;
    case 1:
        if ((ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub == 0) &&
                (func_0012FC38(ctrl, 0, 0xA, 0x28) != 0)) {
            ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub = state;
        }

        if (entity_act_c_is_anim_finished(actor, 1, 9) != 0) {
            entity_w41_b_set_band_step_handler(ctrl, entity_w37_e_recover_push,
                    entity_w37_e_recover_push, entity_w37_e_recover_push, entity_w37_e_recover_push,
                    entity_w37_e_recover_push);
        }

        break;
    }
}
