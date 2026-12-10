/* Entity facing, line-of-sight, bone state, and spell spawn helpers. */
#ifndef ER_ENTITY_ENTITY_W30_E_H
#define ER_ENTITY_ENTITY_W30_E_H

#include "common.h"
#include "actor.h"

extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
void *entity_w30_e_spawn_aimed_spell_at_offset(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx,
        f32 *spawn_pos, f32 offset_y, f32 offset_xz);
void *entity_w30_e_spawn_spell_dir(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir);
#endif
