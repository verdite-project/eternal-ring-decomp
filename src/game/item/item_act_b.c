/* Element badge sprite drawing helper. */
#include "common.h"
#include "sdk/eeregs.h"
#include "item/item_act_b.h"
#include "include_asm.h"
#include "game/item.h"
#include "game/gfx.h"
#include "game/ui.h"

void item_act_b_draw_element_badge(s32 elem_idx, s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 tex_offset;

    tex_offset = (elem_idx == 1) ? 3 : elem_idx;
    if (elem_idx == 3) {
        tex_offset = 1;
    }

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    func_00166410(tex_offset + 0xB, 0, 0);
    pos[0][0] = (pos_x + 0x6C0) * 16;
    pos[0][1] = (pos_y + 0x790) * 16;
    pos[1][0] = (pos_x + 0x6D0) * 16;
    pos[1][1] = (pos_y + 0x798) * 16;
    func_00178700(rgba, pos, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

INCLUDE_ASM(func_00168E28);
INCLUDE_ASM(func_00169020);

s32 item_act_b_get_stat_color(s32 value) {
    return (value > 0) ? 0 : ((value == 0) ? 1 : 2);
}
