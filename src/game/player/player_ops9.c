/* Player/unit combat alert-turn callback. */
#include "player/player_ops.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"

void player_combat_alert_turn(ActorCtrl *ctrl) {
    f32 speed = 0.1f;

    ACTOR_WORK(ctrl, ActorWorkLinked)->phase = 0;
    entity_act_c_blend_or_play(ctrl, 1, 0xD, ctrl->step_timer, 0x14, speed, 1);
    entity_act_c_step_blend_and_play(ctrl, 0, 0xC, ctrl->step_timer, 0xA, speed, 1);
    if (entity_w31_d_abs_turn_toward_target(ctrl, 10.0f) <= 0.2617994f) {
        entity_w41_b_set_band_step_handler(ctrl, ActorCombat_SwingAttack, ActorCombat_SwingAttack,
                entity_w37_e_combat_advance, entity_w37_e_combat_advance,
                entity_w46_b_combat_wander);
    }
}
