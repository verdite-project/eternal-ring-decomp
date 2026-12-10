/* Item menu slot reset, tab prompt drawing, and close animation helpers. */
#ifndef ER_ITEM_ITEM_ACT_D_H
#define ER_ITEM_ITEM_ACT_D_H

#include "common.h"

typedef struct {
    u8 pad_00[0x30];
    s32 unk_30;
    u8 active;
    u8 pad_35[0x4B];
} ItemActDSlot;

typedef struct {
    s32 state;
    s16 unk_04;
    s16 pad_06;
    s32 pad_08;
    void *pad_0C;
    s16 pad_10;
    s16 pad_12;
    s16 pad_14;
    s16 pad_16;
    u8 pad_18[0x08];
    s32 timer;
    s32 mode;
    u8 pad_28[0x04];
    s32 pad_2C;
    s32 pad_30;
    s32 pad_34;
    u8 pad_38[0x7C8];
} ItemActDMenuState;

typedef struct {
    s32 state;
    s32 step;
    s32 frame_count;
    s32 result;
    s16 page_index;
    s16 pad_12;
    s16 pad_14;
    s16 pad_16;
    u8 pad_18[0x78];
    s16 equip_slots[64];
} ItemActDRingMenuWork;

extern s8 D_00355170[];
extern s8 D_00355180[];
extern s8 D_00355190[];
extern s8 D_003551A8[];
extern s8 D_003551B8[];
extern s8 D_003551C8[];
extern s8 D_003551D8[];
extern s8 D_0035C2A0[];
extern ItemActDMenuState *item_tex_state;
extern ItemActDRingMenuWork ring_menu_work;
extern ItemActDSlot *D_01ADE978[];

/* retail calls it with three or four arguments and without a prototype */
extern void item_act_h_draw_text_fmt_b();
#endif
