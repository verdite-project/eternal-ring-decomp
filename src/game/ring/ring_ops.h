/* Ring, item, and magic menu management and icon texture upload helpers. */
#ifndef ER_RING_RING_OPS_H
#define ER_RING_RING_OPS_H

#include "common.h"
#include "core/game.h"

typedef struct {
    s8 active; /* 0x00 */
    s8 kind; /* 0x01 */
    u8 pad_02; /* 0x02 */
    s8 mode; /* 0x03 */
    s32 param; /* 0x04 */
    f32 scale; /* 0x08 */
    s16 item_id; /* 0x0C */
    u8 pad_0E[2]; /* 0x0E */
    f32 pos_x; /* 0x10 */
    f32 pos_y; /* 0x14 */
    f32 pos_z; /* 0x18 */
    u8 pad_1C[16]; /* 0x1C */
    s32 msg_id; /* 0x2C */
    u8 pad_30[8]; /* 0x30 */
    s16 duration; /* 0x38 */
    u8 pad_3A[70]; /* 0x3A */
} RingPromptSlot;

typedef struct {
    s8 active; /* 0x00 */
    s8 kind; /* 0x01 */
    s16 item_id; /* 0x02 */
    u8 count; /* 0x04 */
    u8 pad_05[11]; /* 0x05 */
} RingShopSlot;

extern RingPromptSlot se_voice_slots[64];
extern u32 ring_icon_flags[];
extern u32 item_icon_flags[];
extern u32 ring_owned_counts[];
extern u32 magic_level_table[];
extern s8 D_00344A60[];
extern RingShopSlot shop_inventory_slots[][64];
extern u8 D_00348140[];
extern const s8 D_0035C1D8[];
extern const s8 D_0035C1E0[];
extern const s8 D_0035C1E8[];
extern u8 *stage_asset_buf_a;
extern u8 *item_info_table;
extern u8 *magic_info_table;
extern u8 *ring_info_table;
#endif
