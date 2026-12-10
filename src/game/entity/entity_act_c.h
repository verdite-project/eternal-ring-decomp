/* Entity skeletal animation playback, blending, and keyframe evaluation helpers. */
#ifndef ER_ENTITY_ENTITY_ACT_C_H
#define ER_ENTITY_ENTITY_ACT_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/entity.h"

typedef struct {
    u16 frame_time; /* 0x00 */
    u16 duration; /* 0x02 */
    u8 pad_04[0x0C]; /* 0x04 */
    sceVu0FVECTOR pos; /* 0x10 */
    sceVu0FVECTOR pos_in_tan; /* 0x20 */
    sceVu0FVECTOR pos_out_tan; /* 0x30 */
    sceVu0FVECTOR rot; /* 0x40 */
    sceVu0FVECTOR rot_in_tan; /* 0x50 */
    sceVu0FVECTOR rot_out_tan; /* 0x60 */
    u8 pad_70[0x10]; /* 0x70 */
} EntityActCKeyframe; /* 0x80 */
#endif
