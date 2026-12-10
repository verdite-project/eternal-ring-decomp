/* Player combat alert blend and push handlers (0x00135610 - 0x0013573C). */
#include "common.h"
#include "entity/entity_w48_i.h"
#include "actor.h"
#include "game/entity.h"
#include "game/model.h"
#include "game/player.h"

void entity_w48_i_player_alert_blend(ActorCtrl *ctrl, ModelInstance *target) {
    if (ctrl->step_state == 0) {
        ctrl->step_state++;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
    if (entity_act_c_blend_channels(ctrl, 3, 0xF, (s16)ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
        target->anim_flags &= 0xFD;
    }

    if (player_combat_flag[0] == 0) {
        entity_w31_d_queue_step_handler(ctrl, player_combat_alert_turn);
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    }
}

void entity_w48_i_player_alert_push(ActorCtrl *ctrl, ModelInstance *target) {
    entity_act_c_blend_channels(ctrl, 3, 0xA, (s16)ctrl->step_timer, 5, 0, 0.3f);
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
    if (model_combat_apply_push(ctrl, target, 0.8f) <= 0.05f) {
        ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
        entity_w31_d_queue_step_handler(ctrl, player_combat_alert_turn);
    }
}
