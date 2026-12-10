/* Ground trail and burst particle spell effect initializers. */
#ifndef ER_EFFECT_EFFECT_W36_A_H
#define ER_EFFECT_EFFECT_W36_A_H

#include "common.h"
#include "particle.h"

typedef struct {
    u16 active; /* 0x00 */
    u16 spell_id; /* 0x02 */
    u32 timer; /* 0x04 */
    void *owner; /* 0x08 */
    u32 flags; /* 0x0C */
    u32 max_timer; /* 0x10 */
    u32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 spread; /* 0x30 */
    u8 pad_34[0x44]; /* 0x34 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW36ASpell;

extern ParticleParams effect_particle_params;
extern ParticleExtra effect_particle_extra;

void effect_w36_a_trail_init(EffectW36ASpell *spell);
void effect_w36_a_burst_init(EffectW36ASpell *spell);
#endif
