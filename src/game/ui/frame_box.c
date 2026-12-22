#include "common.h"
#include "game/gfx.h"
#include "game/ui.h"

void UiPanel_DrawFrameAtDepth(s32 pos_x, s32 pos_y, s32 pos_z, s32 width, s32 height, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 frame_alpha;
    s32 right_offset;
    s32 inner_right;
    s32 bottom_offset;
    s32 inner_bottom;
    s32 right_x;
    s32 bottom_y;
    s32 i;

    /* Retail retains the background calculation even though it skips the fill. */
    (void)UiPanel_GetBackgroundShadeInline(alpha);
    frame_alpha = alpha % 1000;
    pos[0][3] = 0;
    pos[1][3] = 0;
    pos[0][2] = pos_z;
    pos[1][2] = pos_z;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = frame_alpha;
    Texture_UploadUiPage(0x14, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    pos[0][0] = pos_x + GS_SCREEN_ORIGIN_X;
    pos[0][1] = pos_y + GS_SCREEN_ORIGIN_Y;
    pos[1][0] = pos_x + GS_SCREEN_ORIGIN_X + 32;
    pos[1][1] = pos_y + GS_SCREEN_ORIGIN_Y + 16;
    UiPanel_ScaleCornerInline(pos);
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    /* Sharing these offsets across corners changes the sprite setup. */
    right_offset = width + GS_SCREEN_ORIGIN_X + 64;
    pos[0][0] = pos_x + right_offset;
    pos[0][1] = pos_y + GS_SCREEN_ORIGIN_Y;
    pos[1][0] = pos_x + right_offset - 32;
    pos[1][1] = pos_y + GS_SCREEN_ORIGIN_Y + 16;
    UiPanel_ScaleCornerInline(pos);
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    bottom_offset = height + GS_SCREEN_ORIGIN_Y + 32;
    pos[0][0] = pos_x + GS_SCREEN_ORIGIN_X;
    pos[0][1] = pos_y + bottom_offset;
    pos[1][0] = pos_x + GS_SCREEN_ORIGIN_X + 32;
    pos[1][1] = pos_y + bottom_offset - 16;
    UiPanel_ScaleCornerInline(pos);
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    right_offset = width + GS_SCREEN_ORIGIN_X + 64;
    bottom_offset = height + GS_SCREEN_ORIGIN_Y + 32;
    pos[0][0] = pos_x + right_offset;
    pos[0][1] = pos_y + bottom_offset;
    pos[1][0] = pos_x + right_offset - 32;
    pos[1][1] = pos_y + bottom_offset - 16;
    UiPanel_ScaleCornerInline(pos);
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    bottom_offset = height + GS_SCREEN_ORIGIN_Y + 32;
    bottom_y = pos_y + bottom_offset;
    inner_right = width + GS_SCREEN_ORIGIN_X + 32;
    Texture_UploadUiPage(0x15, 0, 0);
    for (i = 0; i < 2; i++) {
        s32 start_y;
        s32 end_y;

        pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
        start_y = bottom_y * 16;
        if (i == 0) {
            start_y = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
        }

        pos[0][1] = start_y;
        pos[1][0] = (pos_x + inner_right) * 16;
        end_y = (bottom_y - 16) * 16;
        if (i == 0) {
            end_y = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
        }

        pos[1][1] = end_y;
        Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        Menu_WaitForTransferInline();
    }

    right_offset = width + GS_SCREEN_ORIGIN_X + 64;
    right_x = pos_x + right_offset;
    inner_bottom = height + GS_SCREEN_ORIGIN_Y + 16;
    Texture_UploadUiPage(0x16, 0, 0);
    for (i = 0; i < 2; i++) {
        s32 start_x;
        s32 end_x;

        start_x = right_x * 16;
        if (i == 0) {
            start_x = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
        }

        pos[0][0] = start_x;
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
        end_x = (right_x - 32) * 16;
        if (i == 0) {
            end_x = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
        }

        pos[1][0] = end_x;
        pos[1][1] = (pos_y + inner_bottom) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        Menu_WaitForTransferInline();
    }
}
