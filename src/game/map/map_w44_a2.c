/* Winged map object strafe and direction helpers (0x0014D3D0 - 0x0014D5EC). */
#include "common.h"
#include "map/map_w44_a.h"
#include "actor.h"

extern void Vector_Subtract(void *out, void *lhs, void *rhs);
extern s32 entity_act_c_blend_or_play(
        MapW44AWingCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
extern void entity_actor_move_strafe(ModelInstance *actor, f32 strafe_speed, f32 forward_speed);
extern f32 entity_w31_a_calc_target_yaw_diff(MapW44AWingCtrl *ctrl, f32 *pos);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern void func_0012CB70(f32 *out, ModelInstance *actor, f32 *pos);
extern f32 func_0012CE88(MapW44AWingCtrl *ctrl, s32 param);
extern s32 entity_w46_h_clamp_and_check_pos(f32 *out, MapW44AWingCtrl *ctrl, f32 *pos);

void map_w44_a_wing_play_idle(MapW44AWingCtrl *ctrl) {
    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->phase_timer, 0x14, 0.2f, 1);
}

void map_w44_a_wing_nop(void) {}

void map_w44_a_wing_strafe_step(MapW44AWingCtrl *ctrl, ModelInstance *actor) {
    f32 offset_vec[4];
    f32 z_diff;
    f32 target_pitch;
    f32 forward_speed;

    entity_act_c_blend_or_play(ctrl, 1, 0, ctrl->phase_timer, 0x14, 0.2f, 1);
    entity_w31_d_turn_toward_target(ctrl, 40.0f);
    func_0012CB70(offset_vec, actor, ctrl->target_pos);
    z_diff = offset_vec[2] - ctrl->hover_dist;
    target_pitch =
            (((z_diff > 200.0f) ? D_0035BE40 : ((z_diff < -200.0f) ? D_0035BE44 : D_0035BE48)) *
                    PI) /
            180.0f;
    forward_speed = 0.0f;
    entity_act_h_ease_f32_clamped(&forward_speed, z_diff, 0.1f, D_0035BE54);
    entity_actor_move_strafe(actor, func_0012CE88(ctrl, 1) * D_0035BE58, forward_speed);
    entity_act_h_ease_angle_toward(&ctrl->wing_pitch, target_pitch, 10.0f);
}

f32 map_w44_a_wing_calc_strafe_sign(MapW44AWingCtrl *ctrl, ModelInstance *actor) {
    f32 dir[4];
    f32 sign;

    if (entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        Vector_Subtract(dir, ctrl->origin_pos, actor->pos);
        sign = 1.0f;
        if (((dir[0] * actor->world_mat[0][0]) + (dir[2] * actor->world_mat[0][2])) >= 0.0f) {
            sign = -1.0f;
        }

        return sign;
    }

    if ((f64)entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos) < 0.0) {
        return 1.0f;
    }

    return -1.0f;
}
