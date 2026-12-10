/* Player/unit idle effect, bone aim turn, alert scan, and combat step handlers. */
#ifndef ER_ENTITY_ENTITY_W46_B_H
#define ER_ENTITY_ENTITY_W46_B_H

#include "common.h"
#include "actor.h"
#include "game/entity.h"

extern u8 player_combat_flag[];

extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
// match: 12 of 39 repo declarations use s32 return
#endif
