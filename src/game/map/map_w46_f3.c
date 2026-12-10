/* Map W46 F enemy leap approach and velocity calculation (0x00147A28 - 0x00147D87). */
#include "common.h"
#include "map/map_w46_f.h"
#include "actor.h"

extern void enemy_set_orbit_dir(void *ctrl, f32 dir);
extern f32 entity_ctrl_abs_yaw_diff_to_target(MapW46FCtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(MapW46FCtrl *ctrl, f32 delta_y);
extern f32 entity_ctrl_dist_xz_to_target(MapW46FCtrl *ctrl);
extern s32 entity_ctrl_get_target_band(MapW46FCtrl *ctrl);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(
        MapW46FCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(MapW46FCtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(MapW46FCtrl *ctrl, f32 speed);
extern s32 entity_w48_a_calc_jump_frames(f32 start_y, f32 target_y, f32 vel_y, f32 gravity);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(MapW46FCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(MapW46FCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 map_w46_a_strafe_orbit_step(void *ctrl, f32 param);
extern void enemy_leap_slam(void *ctrl);
extern void func_00147100(void *ctrl, void *actor);

void map_w46_f_leap_approach(MapW46FCtrl *ctrl, ModelInstance *actor) {
    u16 bone_state;

    switch (ctrl->step_state) {
    case 0:
        enemy_set_orbit_dir(ctrl, 0.0f);
        ctrl->step_state += 1;
    /* fallthrough */
    case 1:
        map_w46_a_strafe_orbit_step(ctrl, 0.0f);
        if (entity_ctrl_dist_xz_to_target(ctrl) <= 500.0f) {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
            map_w46_f_calc_leap_vel(ctrl);
            func_0012F9C0(ctrl, 3);
            ctrl->part_flag = 0;
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 6, 0, 0.3f) != 0) {
            if (ctrl->part_flag == 0) {
                if (func_0012FC38(ctrl, 2, 1, 0x3E7) != 0) {
                    ctrl->part_flag = 1;
                }
            }
        }

        actor->pos[0] += ctrl->vel[0];
        actor->pos[2] += ctrl->vel[2];
        ctrl->vel[1] += ctrl->gravity;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->vel[1]) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 3:
        if (entity_motion_op_b890(ctrl, 0x10, ctrl->step_timer, (s16)D_0035BD5C, 0, 0.3f) != 0) {
            if (entity_motion_op_ba30(actor, 0x10) != 0) {
                if ((entity_ctrl_get_target_band(ctrl) < 2) &&
                        (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= DEG_TO_RAD(100.0f))) {
                    entity_w31_d_queue_step_handler(ctrl, enemy_leap_slam);
                } else {
                    entity_w31_d_queue_step_handler(ctrl, func_00147100);
                }
            } else {
                bone_state = actor->bones[0].frame_timer;
                if ((bone_state == (s32)D_0035BD74) || (bone_state == (s32)D_0035BD78)) {
                    func_0012F9C0(ctrl, 5);
                }
            }
        } else if (ctrl->step_timer == (s32)D_0035BD6C) {
            func_0012F9C0(ctrl, 4);
        }

        break;
    }
}

void map_w46_f_calc_leap_vel(MapW46FCtrl *ctrl) {
    f32 init_vel_y;
    f32 flight_frames;
    f32 *target_pos;
    ModelInstance *actor;

    init_vel_y = -D_0035BD54;
    ctrl->gravity = D_0035BD58;
    ctrl->vel[1] = init_vel_y;
    flight_frames = (f32)(entity_w48_a_calc_jump_frames(
                                  ctrl->actor->pos[1], ctrl->jump_height, init_vel_y, D_0035BD58) -
                          4);
    target_pos = ctrl->target_pos;
    actor = ctrl->actor;
    ctrl->vel[0] = (target_pos[0] - actor->pos[0]) / flight_frames;
    ctrl->vel[2] = (target_pos[2] - actor->pos[2]) / flight_frames;
}
