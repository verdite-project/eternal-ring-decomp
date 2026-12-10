/* Top and sub-category menu handlers for item/ring/magic/config navigation. */
#ifndef ER_ITEM_ITEM_ACT_E_H
#define ER_ITEM_ITEM_ACT_E_H

#include "common.h"

typedef struct {
    s32 state; /* 0x000 */
    s32 step; /* 0x004 */
    s32 frame_count; /* 0x008 */
    s32 result; /* 0x00C */
    s16 page_index; /* 0x010 */
    u8 pad_012[2]; /* 0x012 */
    s16 sub_menu_a; /* 0x014 */
    s16 sub_menu_b; /* 0x016 */
    u8 pad_018[0x78]; /* 0x018 */
    s16 equip_slots[64]; /* 0x090 */
    s16 pending_slot; /* 0x110 */
    u8 pad_112[0x42]; /* 0x112 */
} ItemActEMenuWork;

extern u8 D_001FF8AF[];
extern ItemActEMenuWork ring_menu_work;
#endif
