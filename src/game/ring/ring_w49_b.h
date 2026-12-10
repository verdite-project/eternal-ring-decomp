/* Ring burst spell particle updater. */
#ifndef ER_RING_RING_W49_B_H
#define ER_RING_RING_W49_B_H

#include "common.h"
#include "sdk/libvu0.h"
#include "core/game.h"
#include "math/vu0.h"
#include "particle.h"

typedef struct {
    u16 active; /* 0x00 */
    u16 pad_02; /* 0x02 */
    u32 timer; /* 0x04 */
    void *owner; /* 0x08 */
    u32 flags; /* 0x0C */
    s32 max_timer; /* 0x10 */
    s32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4]; /* 0x50 */
    f32 rot[4]; /* 0x60 */
    u8 pad_70[0x30]; /* 0x70 */
} __attribute__((aligned(8))) RingW49BSpell;

extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;
extern const Vec4 D_00356020;
extern const Vec4 D_003560D0;

extern void *func_00158AD8(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
void ring_w49_b_burst_spell_update(RingW49BSpell *spell);
#endif
