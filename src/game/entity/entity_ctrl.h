/* Entity motion triggers, effect spawners, local transforms, and targeting helpers. */
#ifndef ER_ENTITY_ENTITY_CTRL_H
#define ER_ENTITY_ENTITY_CTRL_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    s32 param_a; /* 0x10 */
    s32 param_b; /* 0x14 */
    u8 pad_18[0x18]; /* 0x18 */
    f32 scale; /* 0x30 */
} EntityEffectNode;

void *entity_ctrl_spawn_effect_at_actor(ActorCtrl *ctrl, u16 effect_id, s32 flag);
void *entity_ctrl_spawn_bone_back_fx(ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
void entity_ctrl_spawn_bone_offset_fx(ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx,
        f32 *dir, f32 offset_y, f32 offset_z);
void *entity_ctrl_spawn_bone_up_fx(ActorCtrl *ctrl, u16 effect_id, s32 flag, s32 bone_idx);
void *entity_ctrl_spawn_local_effect(
        ActorCtrl *ctrl, u16 effect_id, s32 flag, f32 *local_pos, f32 *rot);
EntityEffectNode *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
EntityEffectNode *entity_actor_spawn_local_effect(
        ModelInstance *actor, s8 effect_id, f32 *local_pos);
void entity_actor_world_to_local_delta(f32 *out_delta, ModelInstance *actor, f32 *local_delta);
f32 entity_ctrl_abs_target_angle(ActorCtrl *ctrl, f32 *pos);
f32 entity_ctrl_yaw_diff_to_target(ActorCtrl *ctrl);
f32 entity_ctrl_abs_yaw_diff_to_target(ActorCtrl *ctrl);
f32 entity_actor_yaw_turn_step(ModelInstance *actor, f32 *target_pos, f32 step);
void entity_ctrl_calc_aim_angles(ActorCtrl *ctrl, f32 *out_angles, f32 *from_pos);
f32 entity_ctrl_dist_3d_to_target(ActorCtrl *ctrl);
f32 entity_ctrl_abs_height_diff_ref(ActorCtrl *ctrl);
f32 entity_ctrl_dist_xz_to_target(ActorCtrl *ctrl);
s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);

extern f32 game_camera[];
extern f32 player_eye_height_offset[];
#endif
