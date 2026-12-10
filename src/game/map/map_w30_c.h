/* Map object and flyer entity lifecycle and effect cleanup helpers. */
#ifndef ER_MAP_MAP_W30_C_H
#define ER_MAP_MAP_W30_C_H

#include "common.h"
#include "actor.h"

typedef struct MapW30CEffect {
    u8 pad_00[0x10]; /* 0x00 */
    s32 stop_flag; /* 0x10 */
} MapW30CEffect;

void map_w30_c_flyer_idle_setup(ActorCtrl *ctrl, ModelInstance *actor);
#endif
