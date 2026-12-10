#include "common.h"
#include "sdk/stdlib.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"

void ActorCombat_SwingAttack(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 speed;

    ACTOR_WORK(ctrl, ActorWorkAim)->phase = 1;
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
        ctrl->step_state++;
        ctrl->velocity[0] = 0.0f;
        ctrl->velocity[1] = 0.0f;
        ctrl->velocity[2] = 0.0f;
        ctrl->velocity[3] = 0.0f;
    }

    if (ctrl->step_timer < 20) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (player_combat_flag[0] != 0 && ctrl->entity_id == 6 && rand() % 100 < 11 &&
                entity_ctrl_get_target_band(ctrl) == 0) {
            entity_w31_d_queue_step_handler(ctrl, entity_w48_i_player_alert_blend);

            return;
        }
    }

    speed = 0.1f;
    entity_act_c_blend_or_play(ctrl, 0, 0xB, ctrl->step_timer, 0x14, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 1, 0xB, ctrl->step_timer, 0x14, speed, 0) != 0 &&
            actor->bones[0].frame_timer == 60) {
        Actor_PlaySfx(ctrl, 2);
        ctrl->step_state++;
    }

    if (ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0 && func_0012FC38(ctrl, 1, 50, 70) != 0) {
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
    }

    if (entity_motion_op_ba30(actor, 0xB) != 0) {
        if (entity_w47_d_clamp_pos_radius(NULL, ctrl, ctrl->target_pos) != 0) {
            entity_w31_d_queue_step_handler(ctrl, entity_w46_b_combat_face_target);
        } else {
            entity_w41_b_set_band_step_handler(ctrl, ActorCombat_SwingAttack,
                    ActorCombat_SwingAttack, entity_w37_e_combat_advance,
                    entity_w37_e_combat_advance, player_combat_alert_turn);
        }
    }
}
