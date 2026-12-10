/* Entity movement velocity, turning, aim basis, angle clamping, and step handler helpers. */
#ifndef ER_ENTITY_ENTITY_W31_D_H
#define ER_ENTITY_ENTITY_W31_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef void (*EntityW31DStepFn)(ActorCtrl *ctrl, void *actor);

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min; /* 0x08 */
    f32 yaw_max; /* 0x0C */
} EntityW31DAimLimits;

f32 entity_w31_d_move_local_velocity(ActorCtrl *ctrl, f32 *local_delta, f32 max_speed);
f32 entity_w31_d_move_forward_xz_velocity(ActorCtrl *ctrl, f32 speed, f32 max_speed);
f32 entity_w31_d_move_strafe_xz_velocity(
        ActorCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
f32 entity_w31_d_scale_velocity_and_move(ActorCtrl *ctrl, f32 scale);
f32 entity_w31_d_scale_xz_velocity_and_move(ActorCtrl *ctrl, f32 scale);
f32 entity_w31_d_abs_turn_toward_pos(ActorCtrl *ctrl, f32 *target_pos, f32 turn_rate);
f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 turn_rate);
f32 entity_w31_d_abs_turn_toward_target(ActorCtrl *ctrl, f32 turn_rate);
void entity_w31_d_build_aim_basis(sceVu0FMATRIX out_basis, void *parent_bone, f32 *local_offset,
        f32 *target_pos, EntityW31DAimLimits *limits);
s32 entity_w31_d_call_step_handler(ActorCtrl *ctrl, EntityW31DStepFn handler);
s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, EntityW31DStepFn handler);
EntityW31DStepFn entity_w31_d_pick_step_handler(
        ActorCtrl *ctrl, s32 chance, EntityW31DStepFn handler_a, EntityW31DStepFn handler_b);
EntityW31DStepFn entity_w31_d_get_step_handler(ActorCtrl *ctrl);

extern sceVu0FVECTOR D_0032F530;
#endif
