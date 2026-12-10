/* Spark emitter, beam emitter, and floor spell lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W31_H_H
#define ER_EFFECT_EFFECT_W31_H_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef union {
    s32 life;
    EffectSlot *particle;
} EffectW31HSpellState;

extern const Vec4 effect_scale_one_vec4;
extern const Vec4 D_00355BF0;

extern void item_w44_c_copy_block64(void *src, void *dst);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
#endif
