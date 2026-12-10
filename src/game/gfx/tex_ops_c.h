/* Model animation completion check, part angle calculation, and active slot callbacks. */
#ifndef ER_GFX_TEX_OPS_C_H
#define ER_GFX_TEX_OPS_C_H

#include "common.h"
#include "actor.h"
#include "game_work.h"

typedef void (*TexOpsCCallback)(ModelInstance *slot);

extern ModelInstance *stage_model_slots;
extern ModelInstance *stage_prop_model_slots;
extern ModelInstance *stage_actor_model_slots;
extern TexOpsCCallback model_slot_callbacks[];

extern void Vu0_ApplyMatrixNoTranslate(f32 *dst, void *matrix, f32 *vec);
s32 tex_ops_c_is_anim_finished(ModelInstance *model);
#endif
