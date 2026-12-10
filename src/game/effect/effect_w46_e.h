/* Spell actor hit-check wrappers, vector decay scaling, and target binding helpers. */
#ifndef ER_EFFECT_EFFECT_W46_E_H
#define ER_EFFECT_EFFECT_W46_E_H

#include "common.h"
#include "actor.h"

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} EffectW46ESplitWord;

typedef struct {
    u8 pad_00[0x54]; /* 0x00 */
    f32 start_time; /* 0x54 */
} EffectW46ELifeSource;

extern s32 core_w33_i_check_spell_actor_hit(ActorCtrl *slot, Spell *spell, s32 mode);
void effect_w46_e_scale_vectors_by_life(
        EffectW46ELifeSource *source, f32 *vec_a, f32 *vec_b, f32 current_time);
#endif
