#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "entity/entity_w41_b.h"
#include "game/entity.h"
#include "game/map.h"

void Lurker_AimSpit(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 angle;
    f32 wrapped;
    f32 delta;

    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer++;
    if (ctrl->step_state == 0) {
        map_stalker_alloc_voice(ctrl);
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = 0;
        ctrl->step_state = 1;
    }

    if (entity_w41_b_set_band_step_handler(
                ctrl, map_lurker_action_attack, NULL, NULL, NULL, NULL) != 0) {
        return;
    }

    entity_act_c_blend_or_play(
            ctrl, 1, 0xA, ACTOR_WORK(ctrl, ActorWorkAim)->action_timer, 0xA, 0.25f, 1);
    switch (ctrl->step_state) {
    case 1:
        entity_act_c_blend_or_play(ctrl, 0, 0xA, ctrl->step_timer, 0xA, 0.25f, 1);
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) >= 0.08726647f) {
            ctrl->step_state = 2;
            ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0] = actor->rot[1];
            ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = 0;
            ctrl->step_timer = 0;
        } else {
            entity_w31_d_turn_toward_target(ctrl, 50.0f);
            if (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer > 120) {
                entity_w31_d_queue_step_handler(ctrl, map_w49_d_lurker_spit);
            }
        }

        break;
    case 2:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 6, 0.2f, 0) != 0) {
            angle = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
            wrapped = angle - ((s32)(angle / TWO_PI) * TWO_PI);
            delta = entity_act_h_wrap_angle_diff(
                    wrapped - PI, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0]);
            ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer++;
            if (entity_lerp_actor_yaw(ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->aim_pos[0], delta,
                        ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer, 0x14) != 0) {
                ctrl->step_state = 1;
                ctrl->step_timer = 0;
            }
        }

        break;
    }
}
