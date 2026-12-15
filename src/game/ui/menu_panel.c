#include "common.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ui.h"

void UiPanel_DrawBackground(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_end;
    s32 y_end;

    GsState_SetAlpha(2, 0, 0, 1, 0, 1);
    tex_uv[0] = 0.01f;
    tex_uv[2] = 0.5f;
    tex_uv[1] = 0.01f;
    tex_uv[3] = 0.5f;
    Texture_UploadUiPage(3, 0, 0);
    x_end = width + GS_SCREEN_ORIGIN_X;
    y_end = height + GS_SCREEN_ORIGIN_Y;
    rgba[2] = alpha;
    rgba[1] = alpha;
    rgba[0] = alpha;
    rgba[3] = 0x80;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + x_end) * 16;
    pos[1][1] = (pos_y + y_end) * 16;
    pos[1][3] = 0;
    pos[1][2] = 0;
    pos[0][3] = 0;
    pos[0][2] = 0;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

s32 RingMenu_GetCategory(s32 ring_id) {
    s32 category;

    if (ring_id >= 0x1 && ring_id <= 0x14) {
        return 0;
    }

    if (ring_id >= 0x15 && ring_id <= 0x28) {
        return 3;
    }

    if (ring_id >= 0x29 && ring_id <= 0x3C) {
        return 2;
    }

    if (ring_id >= 0x3D && ring_id <= 0x50) {
        return 1;
    }

    if (ring_id >= 0x51 && ring_id <= 0x5A) {
        return 4;
    }

    if (ring_id >= 0x5B && ring_id <= 0x64) {
        category = 5;
    } else if (ring_id == 0x7F) {
        /* Retail tests this id separately even though it shares the fallback. */
        return 6;
    } else {
        category = 6;
    }

    return category;
}
