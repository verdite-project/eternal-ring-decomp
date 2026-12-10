/* Player/unit flyer behavior: return to anchor and hover attack states. */
#include "common.h"
#include "player/player_behav.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern void entity_turn_toward_pos(void *ctrl, f32 *target_pos, f32 turn_rate);
extern void *func_0012C360(void *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern f32 entity_w31_d_move_forward_xz_velocity(void *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void collision_w46_c_flyer_chase(ActorCtrl *ctrl, ModelInstance *target);

void player_flyer_return_anchor(ActorCtrl *ctrl, ModelInstance *target) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
    entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f);
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = ctrl->anchor_pos[1];
    entity_act_h_ease_angle_toward(&target->rot[0], 0.0f, 15.0f);
    entity_turn_toward_pos(ctrl, ctrl->anchor_pos, 30.0f);
    entity_w31_d_move_forward_xz_velocity(ctrl, D_0035BB8C, D_0035BB90);
    entity_w41_b_set_band_step_handler(ctrl, player_flyer_hover_attack, NULL, NULL, NULL, NULL);
}

void player_flyer_hover_attack(ActorCtrl *ctrl, ModelInstance *target) {
    f32 target_y;
    s32 next_sub;

    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
    if ((target->anim_flags == 0) || (target->bones[6].anim_id != 1)) {
        entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f);
    }

    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = ctrl->target_pos[1] - 120.0f;
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->wait_timer = 0x1E;
        ctrl->step_state += 1;
        break;
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 15.0f);
        ctrl->wait_timer -= 1;
        if ((s16)ctrl->wait_timer < 0) {
            target_y = target->pos[1];
            if ((ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] - target_y) >= 300.0f) {
                entity_w31_d_queue_step_handler(ctrl, collision_w46_c_flyer_chase);

                return;
            }

            ctrl->step_timer = 0;
            ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = target_y - 100.0f;
            ACTOR_WORK(ctrl, ActorWorkAim)->action_timer = entity_rand_range(3, 5);
            ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkAim)->action_timer != 0) {
            next_sub = ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer - 1;
            ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = next_sub;
            if (next_sub < 0) {
                func_0012C360(ctrl, 0x87, 0, target->pos, target->rot);
                ACTOR_WORK(ctrl, ActorWorkAim)->sub_timer = entity_rand_range(9, 15);
                ACTOR_WORK(ctrl, ActorWorkAim)->action_timer -= 1;
            }
        }

        if (ctrl->step_timer >= 0x79) {
            ctrl->wait_timer = entity_rand_range(0xA, 0x14);
            ctrl->step_state += 1;
        }

        break;
    case 3:
        ctrl->wait_timer -= 1;
        if ((s16)ctrl->wait_timer < 0) {
            entity_w31_d_queue_step_handler(ctrl, player_flyer_dispatch);
        }

        break;
    }

    entity_w31_d_move_forward_xz_velocity(ctrl, 0.0f, D_0035BB90);
}
