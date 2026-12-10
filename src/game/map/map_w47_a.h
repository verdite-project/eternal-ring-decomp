/* Map zone C guardian aiming, initialization, attack A, and splash FX helpers. */
#ifndef ER_MAP_MAP_W47_A_H
#define ER_MAP_MAP_W47_A_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min; /* 0x08 */
    f32 yaw_max; /* 0x0C */
} MapW47AAimLimits;

extern MapW47AAimLimits D_00330190[];
extern f32 D_003301F0[];
extern f32 D_0035BF28;
extern f32 D_0035BF34;
extern f32 D_0035BF68;
extern f32 D_0035BF6C;
extern f32 D_0035BF70;
#endif
