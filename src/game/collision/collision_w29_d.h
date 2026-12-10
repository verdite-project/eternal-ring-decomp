/* Boss entity collision and AI behavior helpers (0x0013C9A8 - 0x0013CE27, 0x0013D068 - 0x0013D087). */
#ifndef ER_COLLISION_COLLISION_W29_D_H
#define ER_COLLISION_COLLISION_W29_D_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 target_pos[4]; /* 0x00 */
    f32 origin_pos[4]; /* 0x10 */
} CollisionW29DHitSpan;

s32 collision_w29_d_check_guard(
        ActorCtrl *ctrl, ModelInstance *actor, CollisionW29DHitSpan *hit_span);
#endif
