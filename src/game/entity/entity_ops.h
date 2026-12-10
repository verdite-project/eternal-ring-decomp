/* Entity motion, SFX, voice, and debug parameter tuning helpers. */
#ifndef ER_ENTITY_ENTITY_OPS_H
#define ER_ENTITY_ENTITY_OPS_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad00[4]; /* 0x00 */
    f32 *target; /* 0x04 */
    f32 step; /* 0x08 */
    f32 min_val; /* 0x0C */
    f32 max_val; /* 0x10 */
} TunerF32Field;

void debug_tune_f32_default(TunerF32Field *entries, s32 count);
s32 entity_motion_op_b6b0(ActorCtrl *slot, s32 anim_id, s32 blend, f32 blend_speed);
u8 entity_alloc_voice(ActorCtrl *slot, s32 index, s32 param_a, s32 param_b);
void func_0012EEB0(f32 *out);
void func_0012F418(TunerF32Field *entries, s32 count, void *unused, s32 wrap);
s32 func_0012C208(ActorCtrl *slot, s32 mode);

extern s32 D_0035B9A0[];
#endif
