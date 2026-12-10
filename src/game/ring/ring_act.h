/* Ring spell action handlers, target steering, and arc spawn helpers. */
#ifndef ER_RING_RING_ACT_H
#define ER_RING_RING_ACT_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "actor.h"
#include "game/math.h"

typedef struct {
    u32 pad_00;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
} RingActSteerPoint;

typedef void (*RingActStateFunc)(Spell *spell);

extern f32 sin_cos_table[];
extern s32 D_001FF530[];
extern s16 D_001FF8B8[];
extern RingActStateFunc D_0034C2F0[];
extern RingActStateFunc D_0034C300[];

void ring_act_steer_target(Spell *spell, RingActSteerPoint *point);
#endif
