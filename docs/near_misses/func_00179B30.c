/*
 * func_00179B30 (0x179B30): near 64 of 474.
 * Best attempt so far, kept for reference; not part of the build. Needs
 * func_00179B30.headers.diff.
 */
#include "common.h"
#include "game/core.h"
#include "game/ui.h"

#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/libdev.h"
#include "sdk/libvu0.h"
extern u8 *D_0035C540;
extern s32 D_01ADEDA0[4];

void func_00179B30(u16 flags) {
    sceVu0IVECTOR coords[2];
    sceVu0FVECTOR tex_uv;
    sceVu0IVECTOR cursor_rgba;
    sceVu0IVECTOR shadow_rgba = { 0x40, 0x40, 0x40, 0x80 };
    sceVu0FVECTOR cursor_uv;
    sceVu0IVECTOR spare;
    s32 count;
    s32 i;
    s32 x;
    s32 y;
    s32 bank;
    s32 mode;
    s32 glyph;
    s32 found;
    u32 entry;
    s32 value;
    s32 ch;
    s32 blink;
    u32 phase;

    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    x = 0x7C;
    y = 0x9F;
    tex_uv[0] = 0.0f;
    bank = 0xFF;
    D_01ADEDA0[1] = 0x80;
    tex_uv[1] = 0.0f;
    coords[1][3] = 0;
    tex_uv[2] = 0.75f;
    D_01ADEDA0[0] = 0x80;
    coords[0][3] = 0;
    tex_uv[3] = 0.75f;
    D_01ADEDA0[2] = 0x80;
    D_01ADEDA0[3] = (flags & 0x100) ? message_window.alpha : 0x80;
    shadow_rgba[3] = (flags & 0x100) ? message_window.alpha : 0x80;
    count = (flags & 0x100) ? message_window.entry_count : message_window.entry;
    for (i = 0; i < count; i++) {
        entry = message_window.entries[i];
        value = entry & 0xFFFF;
        switch (entry >> 16) {
        case 0:
            if (value & 0xFF00) {
                glyph = (value & 0xFF) - 1;
                mode = 0x11;
                if (bank == 0x10) {
                    mode = 0x10;
                }
                item_act_h_upload_glyph_tex(
                        D_0035C540 + (((((value & 0xFF00) >> 8) - 1) * 42 + glyph) * 0x240 + 0x800),
                        D_0035C540, mode);
                Texture_SendTexFlush();
                if (flags & 0x100) {
                    GsState_SetAlpha(2, 0, 0, 1, 0, 1);
                    coords[0][0] = (x + GS_SCREEN_ORIGIN_X + 2) * 16;
                    coords[0][1] = (y + GS_SCREEN_ORIGIN_Y + 1) * 16;
                    coords[0][2] = 0x124F800;
                    coords[1][0] = (x + GS_SCREEN_ORIGIN_X + 26) * 16;
                    coords[1][1] = (y + GS_SCREEN_ORIGIN_Y + 13) * 16;
                    coords[1][2] = 0x124F800;
                    func_00178700(shadow_rgba, coords, 0x4007FF8555307B20ULL, tex_uv, 0x306B4000, 1);
                    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
                }

            } else {
                ch = value & 0xFF;
                found = 0;
                if (ch == ' ') {
                    x += 12;
                    break;
                }

                if ((u32)(ch - '0') < 10) {
                    glyph = ch - '0';
                    found = 1;
                }
                if ((u32)(ch - 'A') < 26) {
                    glyph = ch - 'A' + 10;
                    found = 1;
                }
                if ((u32)(ch - 'a') < 26) {
                    glyph = ch - 'a' + 36;
                    found = 1;
                }
                if (ch == '.') { glyph = 0x3E; found = 1; }
                if (ch == ',') { glyph = 0x3F; found = 1; }
                if (ch == '(') { glyph = 0x40; found = 1; }
                if (ch == ')') { glyph = 0x41; found = 1; }
                if (ch == '!') { glyph = 0x42; found = 1; }
                if (ch == '?') { glyph = 0x43; found = 1; }
                if (ch == '\'') { glyph = 0x44; found = 1; }
                if (ch == '"') { glyph = 0x45; found = 1; }
                if (ch == '^') { glyph = 0x45; found = 1; }
                if (ch == '-') { glyph = 0x46; found = 1; }
                if (ch == ':') { glyph = 0x47; found = 1; }
                if (ch == '&') { glyph = 0x48; found = 1; }
                if (ch == '%') { glyph = 0x49; found = 1; }
                if (ch == '[') { glyph = 0x4A; found = 1; }
                if (ch == ']') { glyph = 0x4B; found = 1; }
                if (ch == '/') { glyph = 0x4C; found = 1; }
                if (found == 1) {
                    mode = 0x21;
                    if (bank == 0x20) {
                        mode = 0x20;
                    }
                    item_act_h_upload_glyph_tex(D_0035C540 + glyph * 0x180 + 0xB1B00, D_0035C540 + 0x400, mode);
                    Texture_SendTexFlush();
                    coords[0][0] = (x + GS_SCREEN_ORIGIN_X) * 16;
                    coords[0][1] = (y + GS_SCREEN_ORIGIN_Y) * 16;
                    coords[0][2] = 0x124F800;
                    coords[1][0] = (x + GS_SCREEN_ORIGIN_X + 12) * 16;
                    coords[1][1] = (y + GS_SCREEN_ORIGIN_Y + 12) * 16;
                    coords[1][2] = 0x124F800;
                    func_00178700(D_01ADEDA0, coords, 0x4007FF8551307B20ULL, tex_uv, 0x306B4000, 1);
                    x += 12;
                    bank = 0x20;
                }

                break;
            }

            coords[0][0] = (x + GS_SCREEN_ORIGIN_X) * 16;
            coords[0][1] = (y + GS_SCREEN_ORIGIN_Y) * 16;
            coords[0][2] = 0x124F800;
            coords[1][0] = (x + GS_SCREEN_ORIGIN_X + 24) * 16;
            coords[1][1] = (y + GS_SCREEN_ORIGIN_Y + 12) * 16;
            coords[1][2] = 0x124F800;
            func_00178700(D_01ADEDA0, coords, 0x4007FF8555307B20ULL, tex_uv, 0x306B4000, 1);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }

            x += 24;

            bank = 0x10;
            break;
        case 1:
            D_01ADEDA0[0] = (entry & 0xF00) >> 5;
            D_01ADEDA0[1] = (entry & 0xF0) >> 1;
            D_01ADEDA0[2] = (entry & 0xF) << 3;
            break;
        case 2:
            D_01ADEDA0[0] = 0x60;
            D_01ADEDA0[1] = 0x60;
            D_01ADEDA0[2] = 0x60;
            break;
        case 4:
            x = 0x7C;
            y += 12;
            break;
        case 6:
            x = ((0x180 - value * 12) >> 1) + 0x7C;
            break;
        }
    }

    if (message_window.entry_count == message_window.entry && message_window.state == 1 && !(flags & 0x10)) {
        GsState_SetAlpha(0, 1, 0, 1, 0, 1);
        phase = game_frame_counter & 0x3F;
        blink = phase;
        if (phase >= 0x20) {
            blink = 0x40 - phase;
        }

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
        func_00178700(cursor_rgba, coords, 0x4007F9059D30BA00ULL, cursor_uv, 0x302B4000, 1);
    }

    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
