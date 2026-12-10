/* Sphere-cylinder collision query against upright cylindrical bounds. */
#ifndef ER_CORE_GAME_LOOP_B_H
#define ER_CORE_GAME_LOOP_B_H

#include "common.h"

#define GAME_LOOP_B_SPR_BASE 0x70000000
#define GAME_LOOP_B_COLLISION ((GameLoopBCollisionResult *)GAME_LOOP_B_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit; /* 0x10 */
    f32 distance; /* 0x14 */
} GameLoopBCollisionResult;

extern f32 D_0035B974[];
#endif
