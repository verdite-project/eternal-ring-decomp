/* Entity facing, line-of-sight, bone state, and spell spawn helpers. */
#ifndef ER_ENTITY_ENTITY_W30_E_H
#define ER_ENTITY_ENTITY_W30_E_H

#include "common.h"
#include "actor.h"

extern s32 entity_w36_h_clamp_pos_xz_box(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);
s32 entity_w30_e_is_point_in_front(ModelInstance *actor, f32 *point);
s32 entity_w30_e_is_target_visible(ActorCtrl *ctrl);
s32 entity_w30_e_has_bone_state_in_range(
        ModelInstance *actor, u32 tag_kind, s32 min_state, s32 max_state);
void *entity_w30_e_spawn_aimed_spell_at_offset(ActorCtrl *ctrl, u16 effect_id, s32 attack_idx,
        f32 *spawn_pos, f32 offset_y, f32 offset_xz);
void *entity_w30_e_spawn_spell_dir(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir);
#endif
