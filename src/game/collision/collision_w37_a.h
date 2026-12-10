/* Winged/serpent collision-action helpers and wing bone motion (0x0013F068 - 0x0013F35F). */
#ifndef ER_COLLISION_COLLISION_W37_A_H
#define ER_COLLISION_COLLISION_W37_A_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x40]; /* 0x00 */
    f32 rot[4]; /* 0x40 */
} CollisionW37AKeyframe;
#endif
