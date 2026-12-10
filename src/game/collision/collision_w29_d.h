/* Boss entity collision and AI behavior helpers (0x0013C9A8 - 0x0013CE27, 0x0013D068 - 0x0013D087). */
#ifndef ER_COLLISION_COLLISION_W29_D_H
#define ER_COLLISION_COLLISION_W29_D_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 target_pos[4]; /* 0x00 */
    f32 origin_pos[4]; /* 0x10 */
} CollisionW29DHitSpan;

void collision_w29_d_boss_patrol(ActorCtrl *ctrl);
void collision_w29_d_boss_attack(ActorCtrl *ctrl);
void collision_w29_d_boss_attack_recover(ActorCtrl *ctrl);
void collision_w29_d_update(ActorCtrl *ctrl, ModelInstance *actor);
s32 collision_w29_d_on_sight(ActorCtrl *ctrl);
void collision_w29_d_on_alert(ActorCtrl *ctrl);
s32 collision_w29_d_check_guard(
        ActorCtrl *ctrl, ModelInstance *actor, CollisionW29DHitSpan *hit_span);
void collision_w29_d_on_hit(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w29_d_on_damage(ActorCtrl *ctrl);
void collision_w29_d_sub_step_1(ActorCtrl *ctrl, ModelInstance *actor);
void func_0013CF78(ActorCtrl *ctrl, ModelInstance *actor);
void func_0013D088(ActorCtrl *ctrl, ModelInstance *actor);
#endif
