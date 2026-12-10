/* Item menu tier lookup, icon/label drawing, and cursor target helpers. */
#ifndef ER_ITEM_ITEM_ACT_A_H
#define ER_ITEM_ITEM_ACT_A_H

#include "common.h"

typedef struct {
    u8 pad_00[0x08];
    s16 pos_x;
    s16 pos_y;
    u8 pad_0C[0x2BC];
} ItemActAMenuSlot;

extern ItemActAMenuSlot effect_config_menus[];
#endif
