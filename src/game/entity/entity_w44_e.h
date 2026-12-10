/* Entity aimed bone effect, local velocity transforms, and fall death. */
#ifndef ER_ENTITY_ENTITY_W44_E_H
#define ER_ENTITY_ENTITY_W44_E_H

#include "common.h"
#include "actor.h"

extern void func_00113C30(ModelInstance *actor, s32 bone_idx, f32 *out_pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
void *entity_w44_e_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
#endif
