/* Static animation pack binding helper. */
#ifndef ER_CORE_CORE_W28_A_H
#define ER_CORE_CORE_W28_A_H

#include "common.h"
#include "actor.h"

typedef struct {
    u32 anim_count; /* 0x00 */
    u32 pad_04[3]; /* 0x04 */
} CoreW28AAnimPackHeader; /* 0x10 */

typedef struct {
    u32 offset; /* 0x00 */
    u32 pad_04[3]; /* 0x04 */
} CoreW28AAnimPackEntry; /* 0x10 */

extern AnimBank D_002044E0;

u8 *core_w28_a_bind_anim_pack_static(u8 *data, ModelInstance *model);
#endif
