/* Winged flyer hover collision-action step handler (0x0013AD40 - 0x0013AE9C). */
#ifndef ER_COLLISION_COLLISION_W41_F_H
#define ER_COLLISION_COLLISION_W41_F_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x147]; /* 0x000 */
    u8 anim_flags; /* 0x147 */
} CollisionW41FActor;

void collision_w41_f_flyer_hover_step(ActorCtrl *ctrl, CollisionW41FActor *actor);
#endif
