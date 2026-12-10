/* Flying enemy attack, fall, and part-check behaviors (0x0013E410 - 0x0013E8C7). */
#ifndef ER_COLLISION_COLLISION_W47_H_H
#define ER_COLLISION_COLLISION_W47_H_H

#include "common.h"
#include "actor.h"
#include "game_work.h"

#define COLLISION_W47_H_SPR_BASE 0x70000000
#define COLLISION_W47_H_COLLISION ((CollisionW47HCollisionResult *)COLLISION_W47_H_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit; /* 0x10 */
    f32 distance; /* 0x14 */
} CollisionW47HCollisionResult;

extern f32 D_0035BB24;
extern f32 D_0035BB28;
extern f32 D_0035BB2C;
#endif
