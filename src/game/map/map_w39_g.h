/* Enemy ambush behavior init and idle step handlers. */
#ifndef ER_MAP_MAP_W39_G_H
#define ER_MAP_MAP_W39_G_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4]; /* 0x90 */
} MapW39GActor;

void map_w39_g_init_behav(ActorCtrl *ctrl, void *on_damage);
s32 map_w39_g_idle_step(ActorCtrl *ctrl, MapW39GActor *actor);
#endif
