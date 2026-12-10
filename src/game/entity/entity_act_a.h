/* Entity stage boss flag, texture scroll, VRAM shifts, and no-op hooks. */
#ifndef ER_ENTITY_ENTITY_ACT_A_H
#define ER_ENTITY_ENTITY_ACT_A_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
} EntityActATexScroll;

extern f32 sin_cos_table[];
extern u32 game_frame_counter;
extern ModelInstance *stage_model_slots;
extern ModelInstance *stage_actor_model_slots;
#endif
