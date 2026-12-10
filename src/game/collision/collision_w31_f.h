/* Collision entity behavior callbacks and animation state helpers. */
#ifndef ER_COLLISION_COLLISION_W31_F_H
#define ER_COLLISION_COLLISION_W31_F_H

#include "common.h"
#include "actor.h"

void collision_w31_f_set_sub_mode(ActorCtrl *ctrl, s32 sub_mode);
u8 collision_w31_f_get_anim_channel(ActorCtrl *ctrl);
#endif
