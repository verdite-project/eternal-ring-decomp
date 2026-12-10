/* Vector distance, yaw/pitch angle, and actor selection math helpers. */
#ifndef ER_MATH_VEC_MATH_H
#define ER_MATH_VEC_MATH_H

#include "common.h"
#include "core/game.h"

s32 Actor_SelectBestSlot(ActorState *actor);

extern u8 world_view_matrix[];
extern f32 D_0035B94C[];
#endif
