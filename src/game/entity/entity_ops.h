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

typedef struct {
    u8 pad00[0x1A4]; /* 0x000 */
    s16 sfx_ids[32]; /* 0x1A4 */
} EntityActorData;

void debug_tune_f32_default(TunerF32Field *entries, s32 count);
s32 entity_motion_op_b540(ModelInstance *actor, s32 anim_id, s32 flags);
s32 entity_motion_op_b5f8(ModelInstance *actor, s32 anim_id, s32 blend, s32 loop);
s32 entity_motion_slot_b5f8(ModelInstance *actor, s32 idx, s32 blend);
s32 entity_motion_primary_b5f8(ModelInstance *actor, s32 blend);
s32 entity_motion_op_b6b0(ActorCtrl *slot, s32 anim_id, s32 blend, f32 blend_speed);
s32 entity_motion_op_b890(
        ActorCtrl *slot, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 blend_speed);
s32 entity_motion_op_b930(
        ActorCtrl *slot, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 blend_speed);
s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
s32 entity_motion_op_bae0(ModelInstance *actor, s32 anim_id, f32 blend_speed);
void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag);
s32 entity_play_sfx(ActorCtrl *slot, s32 sfx_id, s32 param_lo, s32 param_hi, f32 volume);
s32 entity_play_sfx_1c4(ActorCtrl *slot);
s32 entity_play_sfx_1c6(ActorCtrl *slot);
u8 entity_alloc_voice(ActorCtrl *slot, s32 index, s32 param_a, s32 param_b);
void entity_free_voice(ActorCtrl *slot, s32 stop_flag);
s32 entity_try_apply(ActorCtrl *slot, s32 mode);
void func_0012EEB0(f32 *out);
void func_0012F418(TunerF32Field *entries, s32 count, void *unused, s32 wrap);
s32 func_00120DA0(ActorCtrl *slot, s32 mode);
s32 func_0012C208(ActorCtrl *slot, s32 mode);

extern s32 D_0035B9A0[];
#endif
