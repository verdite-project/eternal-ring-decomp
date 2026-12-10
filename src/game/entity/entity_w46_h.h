/* Entity masked range steppers, position clamp check, and spell spawner wrappers. */
#ifndef ER_ENTITY_ENTITY_W46_H_H
#define ER_ENTITY_ENTITY_W46_H_H

#include "common.h"
#include "actor.h"

extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern Spell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
Spell *entity_w46_h_spawn_spell_params(f32 *pos, s32 max_timer, s32 sub_timer, f32 move_speed);
#endif
