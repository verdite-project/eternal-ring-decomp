/* Block copy, model part lookup, and XZ aiming helpers. */
#ifndef ER_ITEM_ITEM_W44_C_H
#define ER_ITEM_ITEM_W44_C_H

#include "common.h"

typedef struct {
    u8 raw[0x40]; /* 0x00 */
} ItemW44CBlock64;

typedef struct {
    u8 pad_00[0x78]; /* 0x00 */
    u8 part_state; /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} ItemW44CModelPart; /* 0xA0 */

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    u16 part_count; /* 0x04 */
    u8 pad_06[0xDA]; /* 0x06 */
    ItemW44CModelPart *parts; /* 0xE0 */
} ItemW44CPartModel;

void item_w44_c_copy_block64(ItemW44CBlock64 *src, ItemW44CBlock64 *dst);
s32 item_w44_c_find_active_part(ItemW44CPartModel *model);
#endif
