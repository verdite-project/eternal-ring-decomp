/* Entity spatial targeting, bone aiming, movement, state, and RNG helpers. */
#ifndef ER_ENTITY_ENTITY_UTIL_H
#define ER_ENTITY_ENTITY_UTIL_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*EntityUtilStepFn)(ActorCtrl *ctrl, ModelInstance *actor);

typedef struct {
    f32 max_y; /* 0x00 */
    f32 max_angle; /* 0x04 */
    f32 thresholds[4]; /* 0x08 */
} EntityTargetRange;

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min; /* 0x08 */
    f32 yaw_max; /* 0x0C */
} EntityAimLimits;

typedef struct {
    f32 rate_x; /* 0x00 */
    f32 rate_y; /* 0x04 */
    f32 rate_z; /* 0x08 */
} EntityTurnRates;

s32 entity_get_bone_target_band(ModelInstance *actor, s32 bone_idx, EntityTargetRange *range);
f32 entity_set_velocity_toward(ActorCtrl *ctrl, f32 *target_pos, f32 speed);
f32 entity_ctrl_add_local_velocity(ActorCtrl *ctrl, f32 *local_delta, f32 max_speed);
f32 entity_ctrl_add_forward_xz_vel(ActorCtrl *ctrl, f32 speed, f32 max_speed);
f32 entity_ctrl_add_strafe_xz_vel(
        ActorCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
s32 entity_ctrl_apply_vertical_step(ActorCtrl *ctrl, f32 delta_y);
s32 entity_lerp_actor_yaw(ActorCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
void entity_turn_toward_pos(ActorCtrl *ctrl, f32 *target_pos, f32 turn_rate);
void entity_aim_bone_euler(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        EntityTurnRates *rates);
void entity_aim_bone_clamped_deg(ModelInstance *actor, s32 bone_idx, s32 parent_idx,
        f32 *target_pos, f32 *limits_deg, f32 rate);
void entity_calc_aim_euler(f32 *out_euler, Bone *parent_bone, f32 *local_offset, f32 *target_pos,
        EntityAimLimits *limits);
void entity_set_step_state(ActorCtrl *ctrl, EntityUtilStepFn handler, s16 wait_limit);
s32 entity_set_step_handler(ActorCtrl *ctrl, EntityUtilStepFn handler, s32 call_now);
ActorCtrl *entity_find_nearest_peer_node(ActorCtrl *ctrl, ActorCtrl *node, f32 *best_dist);

extern f32 game_camera[];
extern sceVu0FVECTOR D_0032F530;
#endif
