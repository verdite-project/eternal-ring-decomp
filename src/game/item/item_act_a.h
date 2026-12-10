/* Item menu tier lookup, icon/label drawing, and cursor target helpers. */
#ifndef ER_ITEM_ITEM_ACT_A_H
#define ER_ITEM_ITEM_ACT_A_H

#include "common.h"

typedef struct {
    s32 start_x; /* 0x00 */
    s32 start_y; /* 0x04 */
    s32 target_x; /* 0x08 */
    s32 target_y; /* 0x0C */
    s32 cur_x; /* 0x10 */
    s32 cur_y; /* 0x14 */
    s32 step; /* 0x18 */
    s32 duration; /* 0x1C */
} ItemActACursorInterp;

typedef struct {
    u8 pad_00[0x08];
    s16 pos_x;
    s16 pos_y;
    u8 pad_0C[0x2BC];
} ItemActAMenuSlot;

extern ItemActAMenuSlot effect_config_menus[];
extern s32 D_0035C504;
extern s32 D_0035C508;
extern ItemActACursorInterp item_cursor_interp;

extern void func_00110748(s32 param0, s32 param1, s32 param2, s32 param3, s32 param4, s32 param5);
extern void func_00166410(s32 tex_id, s32 param1, s32 param2);
extern void func_00178700(s32 *rgba, s32 *pos, u64 tex0, f32 *tex_uv, s32 prim_z, s32 count);
#endif
