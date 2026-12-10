/* Entity radial clamping and screen-space bounds helpers. */
#ifndef ER_ENTITY_ENTITY_W47_D_H
#define ER_ENTITY_ENTITY_W47_D_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    ModelInstance *actor; /* 0x000 */
    u8 pad_04[0x7C]; /* 0x004 */
    sceVu0FVECTOR anchor_pos; /* 0x080 */
} EntityW47DCtrl;

extern void Vector_Copy(void *dst, void *src);
s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, EntityW47DCtrl *ctrl, f32 *target_pos);
#endif
