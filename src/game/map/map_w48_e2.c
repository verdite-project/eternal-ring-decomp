/* Flyer map entity evade check callback (0x0014EEF0 - 0x0014F160). */
#include "common.h"
#include "map/map_w48_e.h"
#include "math/vu0.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "actor.h"

extern void entity_actor_world_to_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
/* retail calls it without a prototype (with the prototype the call compiles differently) */
extern f32 entity_ctrl_add_strafe_xz_vel();
extern f32 entity_ctrl_dist_xz_to_target(void *ctrl);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void func_0012CB70(f32 *out, void *actor, f32 *pos);
extern void map_w41_h_flyer_hover(void *ctrl);
extern void mapobj_flyer_land_or_recover(void *ctrl);
extern s32 mapobj_flyer_play_anim_a(void *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
extern void mapobj_flyer_set_goal_pos(void *ctrl, f32 pos_x, f32 pos_y, f32 pos_z);

void map_w48_e_flyer_evade_check(
        ActorCtrl *ctrl, MapW48ECollider *collider, MapW48EHitInfo *hit_info) {
    f32 local_pos[4];
    f32 delta[4];
    f32 local_offset[4];
    f32 goal_pos[4];
    sceVu0FMATRIX rot_mat;
    f64 abs_x;
    f32 roll_angle;
    f32 strafe_speed;

    if (entity_w31_d_get_step_handler(ctrl) != map_w41_h_flyer_hover) {
        return;
    }

    if (collider->owner == ctrl) {
        return;
    }

    func_0012CB70(local_pos, ctrl->actor, collider->pos);
    abs_x = (f64)local_pos[0];
    if (abs_x < 0.0) {
        abs_x = -abs_x;
    }

    if (abs_x > 300.0) {
        return;
    }

    if ((local_pos[1] > 100.0f) || (local_pos[1] < -100.0f)) {
        return;
    }

    if ((local_pos[2] > 800.0f) || (local_pos[2] <= 0.0f)) {
        return;
    }

    if (entity_ctrl_dist_xz_to_target(ctrl) <= 400.0f) {
        return;
    }

    Vector_Subtract(delta, collider->pos, hit_info->pos);
    entity_actor_world_to_local_delta(delta, ctrl->actor, delta);
    if (local_pos[0] >= 0.0f) {
        roll_angle = 0.69813174f;
        strafe_speed = -D_0035BEE4;
    } else {
        strafe_speed = D_0035BEE4;
        roll_angle = -0.69813174f;
    }

    ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = roll_angle;
    entity_ctrl_add_strafe_xz_vel(ctrl, strafe_speed, 0, D_0035BEE4);
    sceVu0RotMatrixZ(rot_mat, identity_matrix, roll_angle);
    Matrix_Multiply(rot_mat, rot_mat, ctrl->actor->world_mat);
    local_offset[1] = -300.0f;
    local_offset[2] = 200.0f;
    local_offset[0] = 0.0f;
    local_offset[3] = 0.0f;
    Vector_ApplyMatrix(goal_pos, rot_mat, local_offset);
    Vector_Add(goal_pos, ctrl->actor->pos, goal_pos);
    mapobj_flyer_set_goal_pos(ctrl, goal_pos[0], goal_pos[1], goal_pos[2]);
    mapobj_flyer_play_anim_a(ctrl, 0xB, 0xF, 0, 0.1f);
    entity_w31_d_queue_step_handler(ctrl, mapobj_flyer_land_or_recover);
}
