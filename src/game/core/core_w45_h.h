/* Point-capsule collision test against scratchpad collision result. */
#ifndef ER_CORE_CORE_W45_H_H
#define ER_CORE_CORE_W45_H_H

#include "common.h"

#define CORE_W45_H_SPR_BASE 0x70000000
#define CORE_W45_H_COLLISION ((CoreW45HCollisionResult *)CORE_W45_H_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit; /* 0x10 */
    f32 distance; /* 0x14 */
} CoreW45HCollisionResult;
#endif
