/* Drake head/neck bone-aiming update (0x0014FA18 - 0x0014FBA0). */
#ifndef ER_MAP_MAP_W38_J_H
#define ER_MAP_MAP_W38_J_H

#include "common.h"
#include "actor.h"

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min; /* 0x08 */
    f32 yaw_max; /* 0x0C */
} MapW38JAimLimits;

void map_w38_j_drake_update(ActorCtrl *ctrl, ModelInstance *actor);

extern MapW38JAimLimits D_00330000[];
extern f32 D_00330050[];
extern f32 D_00330068[];
extern f32 D_0035BF0C;
#endif
