/* Entity radial clamping and screen-space bounds helpers. */
#ifndef ER_ENTITY_ENTITY_W47_D_H
#define ER_ENTITY_ENTITY_W47_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, ActorCtrl *ctrl, f32 *target_pos);
#endif
