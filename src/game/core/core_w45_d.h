/* Triangle drop and upright cylinder collision tests writing results to scratchpad. */
#ifndef ER_CORE_CORE_W45_D_H
#define ER_CORE_CORE_W45_D_H

#include "common.h"

#define CORE_W45_D_SPR_BASE 0x70000000
#define CORE_W45_D_COLLISION ((CoreW45DCollisionResult *)CORE_W45_D_SPR_BASE)
#define CORE_W45_D_PARALLEL_EPSILON 0.00001f

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit; /* 0x10 */
    f32 distance; /* 0x14 */
} CoreW45DCollisionResult;

extern f32 D_0035B96C[];
#endif
