/* Winged flyer fall collision-action step handler (0x0013B2B0 - 0x0013B36F). */
#include "common.h"
#include "collision/collision_w47_g.h"
#include "actor.h"
#include "game/entity.h"

extern void entity_act_e_deactivate(ActorCtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_play_sfx_1c6(ActorCtrl *ctrl);
extern f32 entity_w31_d_scale_xz_velocity_and_move(ActorCtrl *ctrl, f32 scale);

void collision_w47_g_flyer_fall_step(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 next_vel_y;

    if (ctrl->step_state == 0) {
        ctrl->velocity[1] = 0.0f;
        ctrl->gravity = 0.35f;
        entity_play_sfx_1c6(ctrl);
        ctrl->step_state++;
    }

    entity_w31_d_scale_xz_velocity_and_move(ctrl, 0.95f);
    entity_motion_op_b890(ctrl, 0x14, ctrl->step_timer, 0xA, 0, 0.2f);
    entity_act_h_ease_angle_toward(actor->rot, PI, 15.0f);
    next_vel_y = ctrl->velocity[1] + ctrl->gravity;
    ctrl->velocity[1] = next_vel_y;
    if (entity_ctrl_apply_vertical_step(ctrl, next_vel_y) != 0) {
        entity_act_e_deactivate(ctrl);
    }
}
