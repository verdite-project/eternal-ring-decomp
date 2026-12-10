/* HUD digit UV lookup and quick-item bar close helpers. */
#ifndef ER_ITEM_ITEM_ACT_F_H
#define ER_ITEM_ITEM_ACT_F_H

#include "common.h"

typedef struct {
    s32 timer; /* 0x00 */
    s32 item_id; /* 0x04 */
    u8 pad_08[0x18]; /* 0x08 */
} ItemActFQuickBar;

extern u8 D_001FFAF1[];
extern ItemActFQuickBar D_003496C0;
#endif
