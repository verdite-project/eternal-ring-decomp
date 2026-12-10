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
    u16 active; /* 0x00 */
    u16 spell_id; /* 0x02 */
    u32 timer; /* 0x04 */
    void *owner; /* 0x08 */
    EffectW46ESplitWord flags; /* 0x0C */
    u32 max_timer; /* 0x10 */
    s32 sub_timer; /* 0x14 */
    s32 state; /* 0x18 */
    u8 pad_1C[0x04]; /* 0x1C */
    ActorCtrl *target; /* 0x20 */
    u8 pad_24[0x2C]; /* 0x24 */
    f32 pos[4]; /* 0x50 */
    f32 rot[4]; /* 0x60 */
    s32 kind; /* 0x70 */
    void *meta; /* 0x74 */
    s8 active_flag; /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW46ESpell;

typedef struct {
    u8 pad_00[0x54]; /* 0x00 */
    f32 start_time; /* 0x54 */
} EffectW46ELifeSource;

extern s32 core_w33_i_check_spell_actor_hit(ActorCtrl *slot, EffectW46ESpell *spell, s32 mode);
extern ActorCtrl *func_0017C500(f32 *out_dist);
s32 effect_w46_e_check_actor_hit_a(EffectW46ESpell *spell, ActorCtrl *actor_slot);
s32 effect_w46_e_check_actor_hit_b(EffectW46ESpell *spell, ActorCtrl *actor_slot);
void effect_w46_e_scale_vectors_by_life(
        EffectW46ELifeSource *source, f32 *vec_a, f32 *vec_b, f32 current_time);
void effect_w46_e_bind_spell_target(EffectW46ESpell *spell);
#endif
