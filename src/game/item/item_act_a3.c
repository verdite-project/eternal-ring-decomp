/* Item menu category icon and item icon drawing helpers. */
#include "common.h"
#include "sdk/eeregs.h"
#include "item/item_act_a.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/gfx.h"
#include "game/ui.h"

void item_act_a_draw_all_category_icons(s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_left;
    s32 x_right;
    s32 y_next;
    s32 y_base;
    s32 i;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    rgba[2] = 0x70;
    rgba[1] = 0x70;
    rgba[0] = 0x70;
    rgba[3] = 0x70;
    x_left = (pos_x + 0x6C0) * 16;
    x_right = (pos_x + 0x700) * 16;
    y_next = pos_y + 0x10;
    for (i = 0; i < 7; i++) {
        Texture_UploadUiPage(i + 0x2A, 0, 0);
        y_base = i * 16 + 0x790;
        pos[0][0] = x_left;
        pos[0][1] = (pos_y + y_base) * 16;
        pos[1][0] = x_right;
        pos[1][1] = (y_next + y_base) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x400788055930A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}

void item_act_a_draw_category_icon(s32 tex_offset, s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    rgba[2] = 0x70;
    rgba[1] = 0x70;
    rgba[0] = 0x70;
    rgba[3] = 0x70;
    Texture_UploadUiPage(tex_offset + 0x2A, 0, 0);
    pos[0][0] = (pos_x + 0x6C0) * 16;
    pos[0][1] = (pos_y + 0x790) * 16;
    pos[1][0] = (pos_x + 0x700) * 16;
    pos[1][1] = (pos_y + 0x7A0) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055930A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void item_act_a_draw_item_icon(s32 mode, s32 icon_idx, s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 tex_v0;

    if (mode != -1) {
        effect_emit_a_draw_element_icon(mode, pos_x, pos_y, 0x80, 0x80);
    }

    tex_v0 = (f32)icon_idx * 0.0625f;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    tex_uv[0] = 0.001f;
    tex_uv[1] = tex_v0;
    tex_uv[2] = 0.999f;
    tex_uv[3] = tex_v0 + 0.0624f;
    rgba[2] = 0x60;
    rgba[1] = 0x60;
    rgba[0] = 0x60;
    rgba[3] = 0x68;
    Texture_UploadUiPage(0x35, 0, 0);
    pos[0][0] = (pos_x + 0x6DC) * 16;
    pos[0][1] = (pos_y + 0x792) * 16;
    pos[1][0] = (pos_x + 0x75C) * 16;
    pos[1][1] = (pos_y + 0x79A) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788061D30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
