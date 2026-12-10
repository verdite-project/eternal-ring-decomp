/* Model asset loaders and binding helpers (TP2, OMD, OP2, VMD, HMD). */
#ifndef ER_GFX_MODEL_LOAD_H
#define ER_GFX_MODEL_LOAD_H

#include "gfx/model_matrix.h"
#include "actor.h"

typedef struct {
    u16 part_count; /* 0x00 */
    u16 pad02; /* 0x02 */
    u32 total_size; /* 0x04 */
    u8 pad08[8]; /* 0x08 */
} ModelOmdHeader; /* 0x10 */

extern const char D_0035B918[];
extern const char D_003540E0[];

extern u8 *func_00103598(u8 *data, ModelInstance *model, s32 skip_alloc);
extern u8 *func_001038F8(u8 *data, ModelInstance *model, s32 skip_alloc);
extern u8 *func_00103CD8(u8 *data, ModelInstance *model);
extern u8 *func_00103EC8(u8 *data, ModelInstance *model);
#endif
