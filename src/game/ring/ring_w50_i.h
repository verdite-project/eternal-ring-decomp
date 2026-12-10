/* Ring spell cast flash effect spawner. */
#ifndef ER_RING_RING_W50_I_H
#define ER_RING_RING_W50_I_H

#include "common.h"
#include "sdk/libvu0.h"
#include "game/math.h"
#include "particle.h"
#include "actor.h"

typedef struct {
    u32 pad_0 : 20;
    u32 flag_20 : 1;
} RingW50IParticleFlags;

extern const Vec4 effect_color_128_vec4;
extern const Vec4 D_00355D80;

void ring_w50_i_spawn_cast_flash(Spell *spell);
#endif
