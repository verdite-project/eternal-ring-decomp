/* Stage actor stub helpers, particle pool clearing, and light color setup. */
#ifndef ER_ENTITY_ENTITY_ACT_B_H
#define ER_ENTITY_ENTITY_ACT_B_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

typedef struct {
    u32 words[0x24]; /* 0x00 */
} EntityActBEffectSlot; /* 0x90 */

extern sceVu0FMATRIX entity_color_matrix;
extern EntityActBEffectSlot memory_work_buf_primary[];
extern s32 D_0035B81C;

extern void Memory_ZeroWords(void *dst, s32 word_count);
#endif
