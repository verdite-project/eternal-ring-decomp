/* Enemy flyer hover state handler. */
#ifndef ER_MAP_MAP_W43_A_H
#define ER_MAP_MAP_W43_A_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4]; /* 0x90 */
} MapW43AFlyerActor;

void map_w43_a_flyer_hover(ActorCtrl *ctrl, MapW43AFlyerActor *target);
#endif
