/* Colossus patrol and attack selection states (0x001435C8 - 0x00143710). */
#include "common.h"
#include "collision/collision_ops.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern f32 entity_ctrl_abs_target_angle(void *ctrl, f32 *pos);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_pick_step_handler(
        void *ctrl, s32 weight, void *handler_a, void *handler_b);
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w37_d_colossus_melee_attack(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_w37_d_colossus_beam_attack(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_w37_d_colossus_hover_wait(ActorCtrl *ctrl);
extern void map_w47_j_colossus_slam_attack(ActorCtrl *ctrl, ModelInstance *actor);

void colossus_patrol_step(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 next_timer;

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range(0x78, 0x1E0);
        ctrl->step_state += 1;
    /* fallthrough */
    case 1:
        if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.3f) != 0) {
            ctrl->step_state += 1;
        }

        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        entity_actor_move_forward(actor, 4.0f);
        if (entity_w41_b_set_band_step_handler(ctrl, colossus_select_attack, NULL, NULL,
                    colossus_hover_track, colossus_idle_sleep) != 0) {
            return;
        }

        break;
    default:
        break;
    }

    next_timer = ACTOR_WORK(ctrl, ActorWorkAim)->action_timer - 1;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = next_timer;
    if ((next_timer < 0) && (entity_motion_op_ba30(actor, 1) != 0)) {
        actor->anim_flags &= 0xFE;
        entity_w31_d_pick_step_handler(
                ctrl, 0x3C, map_w47_j_colossus_slam_attack, map_w37_d_colossus_hover_wait);
    }
}

void colossus_select_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    s32 threshold;

    threshold = 0x50;
    if (entity_ctrl_abs_target_angle(ctrl, actor->pos) >= DEG_TO_RAD(15.0f)) {
        threshold = 0x28;
    }

    if (entity_act_d_rand_percent() <= threshold) {
        entity_w31_d_call_step_handler(ctrl, map_w37_d_colossus_beam_attack);

        return;
    }

    entity_w31_d_call_step_handler(ctrl, map_w37_d_colossus_melee_attack);
}
