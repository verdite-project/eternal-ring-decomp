/* Model animation completion check, part angle calculation, and active slot callbacks. */
#ifndef ER_GFX_TEX_OPS_C_H
#define ER_GFX_TEX_OPS_C_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    u32 duration; /* 0x0C */
} TexOpsCAnimHeader;

typedef struct {
    TexOpsCAnimHeader *headers[32]; /* 0x000 */
    u8 pad_80[0x81]; /* 0x080 */
    u8 active_slot; /* 0x101 */
    u16 frame_timer; /* 0x102 */
} TexOpsCAnimState;

typedef struct {
    u16 slot_count; /* 0x00 */
    u16 prop_count; /* 0x02 */
    u16 active_slots; /* 0x04 */
} TexOpsCStageControl;

typedef void (*TexOpsCCallback)(ModelInstance *slot);

extern f32 D_00358CB8;
extern f32 D_00358CBC;
extern f32 D_00358CC0;
extern ModelInstance *stage_model_slots;
extern ModelInstance *stage_prop_model_slots;
extern ModelInstance *stage_actor_model_slots;
extern TexOpsCStageControl *stage_control;
extern TexOpsCCallback model_slot_callbacks[];

extern void Vu0_ApplyMatrixNoTranslate(f32 *dst, void *matrix, f32 *vec);
extern f32 atan2f(f32 y, f32 x);
extern void *memset(void *dst, s32 fill, u32 size);
extern f32 sqrtf(f32 value);
extern s32 func_00114450(s32 entity, s32 param);
s32 tex_ops_c_is_anim_finished(ModelInstance *model);
void tex_ops_c_calc_part_angles(ModelInstance *model, s32 part_id, f32 *out_angles);
void tex_ops_c_nop(void);
void tex_ops_c_run_active_callbacks(void);
#endif
