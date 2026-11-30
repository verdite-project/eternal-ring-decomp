/* Top and sub-category menu handlers for item/ring/magic/config navigation. */
#ifndef ER_ITEM_ITEM_ACT_E_H
#define ER_ITEM_ITEM_ACT_E_H

#include "common.h"

typedef struct {
    s32 state;              /* 0x000 */
    s32 step;               /* 0x004 */
    s32 frame_count;        /* 0x008 */
    s32 result;             /* 0x00C */
    s16 page_index;         /* 0x010 */
    u8 pad_012[2];          /* 0x012 */
    s16 sub_menu_a;         /* 0x014 */
    s16 sub_menu_b;         /* 0x016 */
    u8 pad_018[0x78];       /* 0x018 */
    s16 equip_slots[64];    /* 0x090 */
    s16 pending_slot;       /* 0x110 */
    u8 pad_112[0x42];       /* 0x112 */
} ItemActEMenuWork;

extern u8 D_001FF8AF[];
extern ItemActEMenuWork ring_menu_work;

extern void func_00166CD0(void);
extern void func_00169020(s32 pos_x, s32 pos_y);
extern void func_00169FC8(s32 pos_x, s32 pos_y);
extern void func_0016A808(s32 pos_x, s32 pos_y, s32 width, s32 height);
extern s32 func_0016B6F0(s32 menu_id, s32 mode);

extern void effect_emit_a_close_menu(s32 menu_id);
extern void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration);
extern void ring_clear_menu_selection(void);

void item_act_e_menu_top(void);
void item_act_e_menu_sub(void);

#endif
