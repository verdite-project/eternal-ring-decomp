/* Serpent/multi-part boss collision-action behaviors (0x0013F360 - 0x0013FCF7). */
#ifndef ER_COLLISION_COLLISION_ACT_B_H
#define ER_COLLISION_COLLISION_ACT_B_H

#include "common.h"
#include "actor.h"

void collision_act_b_idle_nop(ActorCtrl *ctrl);
void collision_act_b_on_die(ActorCtrl *ctrl);
void collision_act_b_on_hit(ActorCtrl *ctrl);
void collision_act_b_sync_parent_flag(ActorCtrl *ctrl);
void collision_act_b_boss_idle(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_b_boss_attack(ActorCtrl *ctrl, ModelInstance *actor);
void collision_act_b_boss_release(ActorCtrl *ctrl);
void collision_act_b_boss_sync_parts(ActorCtrl *ctrl, u16 flags);
void collision_act_b_sync_part_hp(ActorCtrl *dst, ActorCtrl *src, s32 idx);
void collision_act_b_boss_on_die(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0032FEA0[];
extern f32 D_0032FEB0[];
extern f32 D_0035BB40;
extern f32 D_0035BB50;
extern f32 D_0035BB60;
extern f32 D_0035BB64;
extern f32 D_0035BB70;
extern f32 D_0035BB74;
extern f32 D_0035BB78;
extern f32 D_0035BB7C;
extern f32 D_0035BB80;
#endif
