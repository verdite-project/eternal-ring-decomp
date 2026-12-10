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

EntityEffectNode *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
EntityEffectNode *entity_actor_spawn_local_effect(
        ModelInstance *actor, s8 effect_id, f32 *local_pos);
void entity_actor_world_to_local_delta(f32 *out_delta, ModelInstance *actor, f32 *local_delta);
f32 entity_actor_yaw_turn_step(ModelInstance *actor, f32 *target_pos, f32 step);
s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);

extern f32 player_eye_height_offset[];
#endif
