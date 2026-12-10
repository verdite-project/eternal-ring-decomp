#include "common.h"
#include "actor.h"
#include "entity/entity_act_c.h"
#include "entity/entity_w31_d.h"
#include "entity/entity_w41_b.h"
#include "game/entity.h"
#include "game/map.h"

void Lurker_Strafe(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 side;
    f32 speed;

    if (ctrl->step_state == 0) {
        map_stalker_alloc_voice(ctrl);
        ctrl->step_state++;
    }

    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    if (entity_w41_b_set_band_step_handler(
                ctrl, map_lurker_action_attack, NULL, NULL, NULL, NULL) != 0) {
        return;
    }

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, ctrl->actor->pos) != 0) {
        side = entity_w36_h_anchor_side_sign(ctrl);
    } else {
        side = func_0012CE88(ctrl, 0);
    }

    speed = 0.25f;
    entity_act_c_blend_or_play(ctrl, 1, 0xA, ctrl->step_timer, 0xA, speed, 1);
    entity_act_c_blend_or_play(ctrl, 0, 0xB, ctrl->step_timer, 0xA, speed, 0);
    entity_actor_move_strafe(actor, side * D_0035BDD0, -D_0035BDD4);
    if (entity_act_c_is_anim_finished(actor, 0, 0xB) != 0) {
        entity_w41_b_set_band_step_handler(ctrl, map_lurker_action_attack, map_w49_d_lurker_spit,
                map_w49_d_lurker_spit, map_w49_d_lurker_spit, Lurker_TurnToTarget);
    }
}
