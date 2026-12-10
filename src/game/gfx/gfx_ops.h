/* Stage model visibility, UV scrolling, and particle helpers. */
#ifndef ER_GFX_GFX_OPS_H
#define ER_GFX_GFX_OPS_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x5A];
    u8 flags_5a;
} GfxSubFlagObj;

typedef struct {
    u16 slot_count;
    u16 prop_count;
    u16 active_slots;
} GfxStageControl;

typedef struct {
    u8 pad_00[0x319];
    u8 trigger_flag;
} GfxWorldFlags;

extern f32 sin_cos_table[];
extern s32 D_001FF52C[];
extern s8 D_001FFAA9[];
extern s16 D_001FFB02[];
extern u32 stage_world_flags[];
extern s32 D_0024889C[];
extern const Vec4 D_00354390;
extern const Vec4 D_003543A0;
extern ModelInstance *stage_model_slots;
extern ModelInstance *stage_prop_model_slots;
extern ModelInstance *stage_actor_model_slots;
extern GfxStageControl *stage_control;

extern u8 *func_001139C8();
#endif
