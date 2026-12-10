/* Flyer chase state (0x00140E00 - 0x00140F0F). */
#include "common.h"
#include "collision/collision_w46_c.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern f32 entity_w31_d_move_strafe_xz_velocity(
        void *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
extern void *entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, void *ctrl, f32 *pos);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void player_flyer_hover_attack(void *ctrl, void *target);
extern void player_flyer_return_anchor(void *ctrl, void *target);

void collision_w46_c_flyer_chase(ActorCtrl *ctrl, ModelInstance *actor) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 1;
    entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f);
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = ctrl->target_pos[1] - 120.0f;
    entity_act_h_ease_angle_toward(&actor->rot[0], 0.0f, 15.0f);
    entity_w31_d_turn_toward_target(ctrl, 15.0f);
    entity_w31_d_move_strafe_xz_velocity(
            ctrl, ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1], D_0035BB8C, D_0035BB90);
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] *= D_0035BBB4;
    if (entity_w41_b_set_band_step_handler(ctrl, player_flyer_hover_attack, NULL, NULL, NULL,
                player_flyer_return_anchor) != 0) {
        return;
    }

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        entity_w31_d_queue_step_handler(ctrl, player_flyer_return_anchor);
    }
}
