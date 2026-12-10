/* Item preview panel rendering helper. */
#ifndef ER_ITEM_ITEM_W28_I_H
#define ER_ITEM_ITEM_W28_I_H

#include "common.h"

typedef struct {
    u8 pad_00[0x2200]; /* 0x0000 */
    u8 desc_buf[0x8000]; /* 0x2200 */
} ItemW28IMenuBuffer;

extern f32 D_0035A104;
extern f32 D_0035A108;
extern u8 *item_info_table;
extern u8 *spell_entry_table;
extern u8 *magic_info_table;
extern u8 *ring_info_table;
extern ItemW28IMenuBuffer *ring_menu_buffer;

extern void func_00110748(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void func_00167B20(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
extern void func_00178700(
        s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern s32 item_act_g_poll_cd_read(void);
extern void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void ring_upload_64x64_texture(s32 tex_vram, void *tex_data);
void item_w28_i_draw_item_preview(s32 category, s32 item_id, s32 pos_x, s32 pos_y);
#endif
