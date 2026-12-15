/* Spell projectile targeting, damage-target setup, and slot lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W29_B_H
#define ER_EFFECT_EFFECT_W29_B_H

#include "common.h"
#include "actor.h"
#include "game/libdev.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} EffectW29BSplitWord;

extern f32 D_001FF470[];
extern SpellStateFunc D_0034BB30[];
extern SpellStateFunc D_0034C0E0[];

f32 effect_w29_b_calc_launch_pitch(Spell *spell);
#endif
