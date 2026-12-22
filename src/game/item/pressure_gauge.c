#include "common.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ui.h"

void Menu_DrawPressureGauge(s32 level, s32 pos_x, s32 pos_y, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;
    s32 x;
    f32 u;
    s32 cell_width = 8;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    Texture_UploadUiPage(0x3B, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = alpha;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 256) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x4007880561312640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    Texture_UploadUiPage(0x3A, 0, 0);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = alpha;
    for (i = 0; i < level + 1; i++) {
        u = i * 0.0625f;
        tex_uv[0] = u;
        tex_uv[1] = 0.0f;
        tex_uv[2] = u + 0.06249f;
        tex_uv[3] = 0.999f;
        x = i * 8 + GS_SCREEN_ORIGIN_X + 26;
        pos[0][0] = (pos_x + x) * 16;
        pos[1][0] = (pos_x + cell_width + x) * 16;
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 4) * 16;
        pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x400788051D30A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
