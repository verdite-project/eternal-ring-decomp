#include "common.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/ui.h"
#include "game/item.h"

s32 func_00166BE8(s32 item_id) {
    s32 result;

    if (item_id == 0x12) {
        return 0;
    }

    if (item_id == 0x13) {
        return 1;
    }

    if (item_id == 0x14) {
        return 2;
    }

    if (item_id == 0x26) {
        return 3;
    }

    if (item_id == 0x27) {
        return 4;
    }

    if (item_id == 0x28) {
        return 5;
    }

    if (item_id == 0x3A) {
        return 6;
    }

    if (item_id == 0x3B) {
        return 7;
    }

    if (item_id == 0x3C) {
        return 8;
    }

    if (item_id == 0x4E) {
        return 9;
    }

    if (item_id == 0x4F) {
        return 10;
    }

    if (item_id == 0x50) {
        return 11;
    }

    if (item_id == 0x5A) {
        return 12;
    }

    /* The final comparison also supplies the fallback id. */
    result = 0x64;
    if (item_id != result) {
        return result;
    }

    result = 13;

    return result;
}

void Menu_DrawScreenBorder(void) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x30;
    Texture_UploadUiPage(0, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    pos[0][0] = GS_SCREEN_ORIGIN_X * 16;
    pos[0][1] = GS_SCREEN_ORIGIN_Y * 16;
    pos[1][0] = (128 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (64 + GS_SCREEN_ORIGIN_Y) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    pos[0][0] = (640 + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = GS_SCREEN_ORIGIN_Y * 16;
    pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (64 + GS_SCREEN_ORIGIN_Y) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    pos[0][0] = (640 + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (224 + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (160 + GS_SCREEN_ORIGIN_Y) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    pos[0][0] = GS_SCREEN_ORIGIN_X * 16;
    pos[0][1] = (224 + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (128 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (160 + GS_SCREEN_ORIGIN_Y) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    Texture_UploadUiPage(1, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        pos[0][0] = (128 + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = ((i == 0 ? 8 : 216) + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = ((i == 0 ? 24 : 200) + GS_SCREEN_ORIGIN_Y) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }

    Texture_UploadUiPage(2, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        pos[0][0] = ((i == 0 ? 8 : 632) + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = (64 + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = ((i == 0 ? 39 : 600) + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = (160 + GS_SCREEN_ORIGIN_Y) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
