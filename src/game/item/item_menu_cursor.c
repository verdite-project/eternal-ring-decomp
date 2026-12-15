#include "common.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/ui.h"

void UiPanel_DrawFrame(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 background_shade;
    s32 frame_alpha;
    s32 right_offset;
    s32 inner_right;
    s32 bottom_offset;
    s32 inner_bottom;
    s32 right_x;
    s32 bottom_y;
    s32 i;

    background_shade = UiPanel_GetBackgroundShadeInline(alpha);
    frame_alpha = alpha % 1000;
    UiPanel_DrawBackground(pos_x + 2, pos_y + 2, width + 60, height + 28, background_shade / 2);
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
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

void MenuCursor_Draw(void) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 frame_u[8] = { 0.0f, 0.125f, 0.25f, 0.375f, 0.5f, 0.625f, 0.75f, 0.875f };
    s32 frame;
    s32 row;
    s32 col;

    if (item_cursor_interp.duration != 0) {
        item_cursor_interp.step++;
        item_act_g_interp_point(&item_cursor_interp);
        menu_cursor_x = item_cursor_interp.cur_x;
        menu_cursor_y = item_cursor_interp.cur_y;
        if (item_cursor_interp.step >= item_cursor_interp.duration) {
            item_cursor_interp.duration = 0;
            item_cursor_interp.step = 0;
        }
    }

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x88;
    rgba[1] = 0x88;
    rgba[0] = 0x88;
    rgba[3] = 0x80;
    Texture_UploadUiPage(7, 0, 0);
    frame = ring_menu_work.frame_count % 64;
    pos[0][0] = (menu_cursor_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (menu_cursor_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (menu_cursor_x + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (menu_cursor_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    col = frame % 8;
    row = frame / 8;
    tex_uv[0] = frame_u[col];
    tex_uv[1] = frame_u[row];
    tex_uv[2] = frame_u[col] + 0.1249f;
    tex_uv[3] = frame_u[row] + 0.1249f;
    Hud_DrawTexturedSprite(rgba, pos, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    menu_cursor_drawn_x = menu_cursor_x;
    menu_cursor_drawn_y = menu_cursor_y;
}

void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration) {
    item_cursor_interp.start_x = menu_cursor_x;
    item_cursor_interp.start_y = menu_cursor_y;
    item_cursor_interp.duration = duration;
    item_cursor_interp.target_x = target_x;
    item_cursor_interp.target_y = target_y;
    item_cursor_interp.step = 0;
}

void item_act_a_move_cursor_to_slot(s32 slot_idx, s32 row_idx, s32 duration) {
    ListMenu *slot;

    item_cursor_interp.start_x = menu_cursor_x;
    slot = &effect_config_menus[slot_idx];
    item_cursor_interp.start_y = menu_cursor_y;
    item_cursor_interp.duration = duration;
    item_cursor_interp.target_x = slot->pos_x - 0x10;
    item_cursor_interp.target_y = slot->pos_y + row_idx * 0x10;
    item_cursor_interp.step = 0;
}

void MenuBar_DrawShaded(s32 pos_x, s32 pos_y, s32 shade, s32 width, s32 highlight) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 middle_end_offset;
    s32 cap_end_x;
    s32 right_offset;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    rgba[2] = shade;
    rgba[1] = shade;
    rgba[0] = shade;
    rgba[3] = 0x80;
    Texture_UploadUiPage(highlight == 0 ? 6 : 4, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.3749f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    middle_end_offset = width + GS_SCREEN_ORIGIN_X + 48;
    tex_uv[0] = 0.375f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.6249f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + middle_end_offset) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    cap_end_x = pos_x + 48;
    Menu_WaitForTransferInline();
    /* The right cap uses a separate copy of the middle section's end offset. */
    right_offset = width + GS_SCREEN_ORIGIN_X + 48;
    tex_uv[0] = 0.625f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + right_offset) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (cap_end_x + right_offset) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
}

void MenuBar_DrawStyled(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_end;
    s32 x_mid;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[3] = alpha;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    Texture_UploadUiPage((style == 0) ? 4 : (style == 1) ? 0x27 : 0x28, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.3749f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    x_end = width + GS_SCREEN_ORIGIN_X + 48;
    x_mid = pos_x + 48;
    tex_uv[0] = 0.375f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.6249f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + x_end) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
    tex_uv[0] = 0.625f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + x_end) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (x_mid + x_end) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    Menu_WaitForTransferInline();
}

void MenuText_DrawString(s32 pos_x, s32 pos_y, char *str, s32 color, s32 scale) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 frame_u[8] = { 0.0f, 0.125f, 0.25f, 0.375f, 0.5f, 0.625f, 0.75f, 0.875f };
    UiTextColor *rgb;
    s32 x;
    s32 y;
    s32 advance;
    s32 glyph;

    advance = 16;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    /* Retail calls both GS functions here without their prototypes. */
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[3] = 0x80;
    rgb = &ui_text_colors[color];
    rgba[0] = rgb->r * scale / 256;
    rgba[1] = rgb->g * scale / 256;
    rgba[2] = rgb->b * scale / 256;
    Texture_UploadUiPage(9, 0, 0);
    while (*str != '\0') {
        if (*str == ' ') {
            str++;
            pos_x += advance;
            continue;
        }

        if (*str == '~') {
            advance = 13;
            str++;
            continue;
        }

        for (glyph = 0; glyph < 64; glyph++) {
            if (*str == ui_glyph_chars[glyph]) {
                break;
            }
        }

        x = pos_x + GS_SCREEN_ORIGIN_X;
        tex_uv[0] = frame_u[glyph % 8];
        tex_uv[1] = frame_u[glyph / 8];
        tex_uv[2] = tex_uv[0] + 0.1249f;
        tex_uv[3] = tex_uv[1] + 0.1249f;
        CALL_UNPROTOTYPED(s32, Texture_SendTexFlush, (void))();
        y = pos_y + GS_SCREEN_ORIGIN_Y;
        pos[0][0] = x * 16;
        pos[0][1] = y * 16;
        pos[1][0] = (x + 16) * 16;
        pos[1][1] = (y + 8) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
        str++;
        pos_x += advance;
    }

    GS_WAIT_TRANSFER_IDLE();
}
