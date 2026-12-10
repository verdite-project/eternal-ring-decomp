/* Winged/serpent collision-action helpers and wing bone motion (0x0013F068 - 0x0013F35F). */
#ifndef ER_COLLISION_COLLISION_W37_A_H
#define ER_COLLISION_COLLISION_W37_A_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x40]; /* 0x00 */
    f32 rot[4]; /* 0x40 */
} CollisionW37AKeyframe;

void collision_w37_a_fall_step(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w37_a_wing_flap_update(ActorCtrl *ctrl, ModelInstance *actor);
void collision_w37_a_free_voice(ActorCtrl *ctrl);
void collision_w37_a_alloc_voice(ActorCtrl *ctrl);
void collision_w37_a_stop_voice(ActorCtrl *ctrl, s32 stop_flag);
void collision_w37_a_set_wings_active(ActorCtrl *ctrl, s32 active);
void collision_w37_a_init_serpent(ActorCtrl *ctrl);
#endif
