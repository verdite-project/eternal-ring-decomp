#include "common.h"
#include "sdk/eeregs.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/core.h"
#include "game/ui.h"

void func_00179AE8(s32 small) {
    game_work_state.cur_hp -= (small == 0) ? 6 : 2;
    if (game_work_state.cur_hp <= 0) {
        game_work_state.cur_hp = game_work_state.max_hp;
    }

    hud_hp_flash_timer = 0x3C;
}

void MessageWindow_DrawText(s32 style) {
    sceVu0IVECTOR coords[2];
    sceVu0FVECTOR tex_uv;
    sceVu0IVECTOR cursor_rgba;
    sceVu0IVECTOR shadow_rgba = { 0x40, 0x40, 0x40, 0x80 };
    sceVu0FVECTOR cursor_uv;
    sceVu0IVECTOR unused; /* The stack frame has room for one more vector. */
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 palette_bank;
    s32 glyph_mode;
    s32 glyph;
    u32 entry;
    s32 value;
    s32 ch;
    s32 blink;
    u32 phase;
    u16 flags = style;

    (void)unused;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    x = 124;
    y = 159;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.75f;
    tex_uv[3] = 0.75f;
    coords[1][3] = 0;
    coords[0][3] = 0;
    hud_text_color[0] = 0x80;
    palette_bank = 0xFF;
    hud_text_color[1] = 0x80;
    hud_text_color[2] = 0x80;
    hud_text_color[3] = (flags & 0x100) ? message_window.alpha : 0x80;
    shadow_rgba[3] = (flags & 0x100) ? message_window.alpha : 0x80;
    count = (flags & 0x100) ? message_window.entry_count : message_window.entry;
    for (i = 0; i < count; i++) {
        entry = message_window.entries[i];
        value = entry & 0xFFFF;
        switch (entry >> 16) {
        case 0:
            if (value & 0xFF00) {
                glyph = (value & 0xFF) - 1;
                glyph_mode = 0x11;
                if (palette_bank == 0x10) {
                    glyph_mode = 0x10;
                }

                item_act_h_upload_glyph_tex(
                        item_font_data->wide_glyphs[(((value & 0xFF00) >> 8) - 1) * 42 + glyph],
                        item_font_data->wide_palette, glyph_mode);
                Texture_SendTexFlush();
                if (flags & 0x100) {
                    GsState_SetAlpha(2, 0, 0, 1, 0, 1);
                    coords[0][0] = (x + GS_SCREEN_ORIGIN_X + 2) * 16;
                    coords[0][1] = (y + GS_SCREEN_ORIGIN_Y + 1) * 16;
                    coords[0][2] = 0x124F800;
                    coords[1][0] = (x + GS_SCREEN_ORIGIN_X + 26) * 16;
                    coords[1][1] = (y + GS_SCREEN_ORIGIN_Y + 13) * 16;
                    coords[1][2] = 0x124F800;
                    Hud_DrawTexturedSprite(
                            shadow_rgba, coords, 0x4007FF8555307B20ULL, tex_uv, 0x306B4000, 1);
                    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
                }
            } else {
                ch = value & 0xFF;
                glyph_mode = 0;
                if (ch == ' ') {
                    x += 12;
                    break;
                }

                if ((u32)(ch - '0') < 10) {
                    glyph = ch - '0';
                    glyph_mode = 1;
                }

                if ((u32)(ch - 'A') < 26) {
                    glyph = ch - 'A' + 10;
                    glyph_mode = 1;
                }

                if ((u32)(ch - 'a') < 26) {
                    glyph = ch - 'a' + 36;
                    glyph_mode = 1;
                }

                if (ch == '.') {
                    glyph = 0x3E;
                    glyph_mode = 1;
                }

                if (ch == ',') {
                    glyph = 0x3F;
                    glyph_mode = 1;
                }

                if (ch == '(') {
                    glyph = 0x40;
                    glyph_mode = 1;
                }

                if (ch == ')') {
                    glyph = 0x41;
                    glyph_mode = 1;
                }

                if (ch == '!') {
                    glyph = 0x42;
                    glyph_mode = 1;
                }

                if (ch == '?') {
                    glyph = 0x43;
                    glyph_mode = 1;
                }

                if (ch == '\'') {
                    glyph = 0x44;
                    glyph_mode = 1;
                }

                if (ch == '"') {
                    glyph = 0x45;
                    glyph_mode = 1;
                }

                if (ch == '^') {
                    glyph = 0x45;
                    glyph_mode = 1;
                }

                if (ch == '-') {
                    glyph = 0x46;
                    glyph_mode = 1;
                }

                if (ch == ':') {
                    glyph = 0x47;
                    glyph_mode = 1;
                }

                if (ch == '&') {
                    glyph = 0x48;
                    glyph_mode = 1;
                }

                if (ch == '%') {
                    glyph = 0x49;
                    glyph_mode = 1;
                }

                if (ch == '[') {
                    glyph = 0x4A;
                    glyph_mode = 1;
                }

                if (ch == ']') {
                    glyph = 0x4B;
                    glyph_mode = 1;
                }

                if (ch == '/') {
                    glyph = 0x4C;
                    glyph_mode = 1;
                }

                if (glyph_mode == 1) {
                    glyph_mode = 0x21;
                    if (palette_bank == 0x20) {
                        glyph_mode = 0x20;
                    }

                    item_act_h_upload_glyph_tex(item_font_data->narrow_glyphs[glyph],
                            item_font_data->narrow_palette, glyph_mode);
                    Texture_SendTexFlush();
                    coords[0][0] = (x + GS_SCREEN_ORIGIN_X) * 16;
                    coords[0][1] = (y + GS_SCREEN_ORIGIN_Y) * 16;
                    coords[0][2] = 0x124F800;
                    coords[1][0] = (x + GS_SCREEN_ORIGIN_X + 12) * 16;
                    coords[1][1] = (y + GS_SCREEN_ORIGIN_Y + 12) * 16;
                    coords[1][2] = 0x124F800;
                    Hud_DrawTexturedSprite(
                            hud_text_color, coords, 0x4007FF8551307B20ULL, tex_uv, 0x306B4000, 1);
                    x += 12;
                    palette_bank = 0x20;
                }

                break;
            }

            coords[0][0] = (x + GS_SCREEN_ORIGIN_X) * 16;
            coords[0][1] = (y + GS_SCREEN_ORIGIN_Y) * 16;
            coords[0][2] = 0x124F800;
            coords[1][0] = (x + GS_SCREEN_ORIGIN_X + 24) * 16;
            coords[1][1] = (y + GS_SCREEN_ORIGIN_Y + 12) * 16;
            coords[1][2] = 0x124F800;
            Hud_DrawTexturedSprite(
                    hud_text_color, coords, 0x4007FF8555307B20ULL, tex_uv, 0x306B4000, 1);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }

            x += 24;
            palette_bank = 0x10;
            break;
        case 1:
            hud_text_color[0] = ((u32)value & 0xF00) >> 5;
            hud_text_color[1] = ((u32)value & 0xF0) >> 1;
            hud_text_color[2] = (value & 0xF) << 3;
            break;
        case 2:
            hud_text_color[0] = 0x60;
            hud_text_color[1] = 0x60;
            hud_text_color[2] = 0x60;
            break;
        case 4:
            x = 124;
            y += 12;
            break;
        case 6:
            x = ((384 - value * 12) >> 1) + 124;
            break;
        }
    }

    if (message_window.entry_count == message_window.entry && message_window.state == 1 &&
            !(flags & 0x10)) {
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
        phase = game_frame_counter & 0x3F;
        blink = phase < 0x20 ? phase : 0x40 - phase;
        cursor_rgba[0] = blink + 0x30;
        cursor_rgba[1] = blink + 0x50;
        cursor_rgba[2] = blink + 0x60;
        cursor_rgba[3] = 0x80;
        cursor_uv[0] = 0.75f;
        cursor_uv[1] = 0.5f;
        cursor_uv[2] = 0.999f;
        cursor_uv[3] = 0.999f;
        coords[0][0] = 0x8C00;
        coords[0][1] = 0x8500;
        coords[0][2] = 0x124F830;
        coords[0][3] = 0;
        coords[1][0] = 0x8E00;
        coords[1][1] = 0x8600;
        coords[1][2] = 0x124F830;
        coords[1][3] = 0;
        Hud_DrawTexturedSprite(
                cursor_rgba, coords, 0x4007F9059D30BA00ULL, cursor_uv, 0x302B4000, 1);
    }

    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
