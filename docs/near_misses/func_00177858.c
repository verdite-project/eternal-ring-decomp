/*
 * func_00177858 (0x177858): near 452.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The unit declares the font pointers through a legacy header; the draft repeats them.
 */
#include "common.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"

extern u8 *D_0035C530;
extern u8 *D_0035C540;
extern s32 D_01ADEDA0[4];

void func_00177858(s32 pos_x, s32 pos_y, const char *text) {
    s32 verts[2][4];
    f32 tex_uv[4];
    s32 spare[2][4];
    s32 start_x;
    s32 clut_mode;
    s32 table_mode;
    s32 small_mode;
    const u8 *p;
    const u8 *entry;
    u8 c;
    s32 found;
    s32 glyph;
    s32 row;
    s32 i;

    p = (const u8 *)text;
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    start_x = pos_x;
    D_01ADEDA0[0] = 0x70;
    clut_mode = 0xFF;
    tex_uv[3] = 0.75f;
    D_01ADEDA0[3] = 0x80;
    table_mode = 0;
    tex_uv[0] = 0.0f;
    small_mode = 0;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.75f;
    verts[1][3] = 0;
    verts[0][3] = 0;
    D_01ADEDA0[2] = 0x70;
    D_01ADEDA0[1] = 0x70;
    while ((c = *p) != 0) {
        if (c & 0x80) {
            if (table_mode == 0) {
                entry = D_0035C530 + (((c & 0x7F) << 7) + (p[1] & 0x7F)) * 2;
                glyph = entry[0];
                row = entry[1];
            } else {
                for (i = 0; i < 0x4EB; i++) {
                    entry = &D_0035C530[0x8000] + i * 2;
                    if (entry[1] == p[0] && entry[0] == p[1]) {
                        break;
                    }
                }
                glyph = i % 42;
                row = i / 42;
            }

        } else {
        if (c == ' ') {
            if (small_mode == 0) {
                pos_x += 0xC;
            } else {
                pos_x += 8;
            }
            p++;
            continue;
        }
        if (c == 1) {
            table_mode = 1;
            p++;
            continue;
        }
        if (c == 2) {
            small_mode = 1;
            p++;
            continue;
        }

        found = 0;
        if (c >= '0' && c <= '9') {
            found = 1;
            glyph = *p - '0';
        }
        if (c >= 'A' && c <= 'Z') {
            found = 1;
            glyph = *p - 'A' + 10;
        }
        if (c >= 'a' && c <= 'z') {
            found = 1;
            glyph = *p - 'a' + 36;
        }
        if (*p == '.') {
            glyph = 0x3E;
            found = 1;
        }
        if (*p == ',') {
            glyph = 0x3F;
            found = 1;
        }
        if (*p == '(') {
            glyph = 0x40;
            found = 1;
        }
        if (*p == ')') {
            glyph = 0x41;
            found = 1;
        }
        if (*p == '!') {
            glyph = 0x42;
            found = 1;
        }
        if (*p == '?') {
            glyph = 0x43;
            found = 1;
        }
        if (*p == '\'') {
            glyph = 0x44;
            found = 1;
        }
        if (*p == '"') {
            glyph = 0x45;
            found = 1;
        }
        if (*p == '^') {
            glyph = 0x45;
            found = 1;
        }
        if (*p == '-') {
            glyph = 0x46;
            found = 1;
        }
        if (*p == ':') {
            glyph = 0x47;
            found = 1;
        }
        if (*p == '&') {
            glyph = 0x48;
            found = 1;
        }
        if (*p == '%') {
            glyph = 0x49;
            found = 1;
        }
        if (*p == '[') {
            glyph = 0x4A;
            found = 1;
        }
        if (*p == ']') {
            glyph = 0x4B;
            found = 1;
        }
        if (*p == '/') {
            glyph = 0x4C;
            found = 1;
        }

        if (found == 1) {
            if (small_mode != 1) {
                item_act_h_upload_glyph_tex(D_0035C540 + glyph * 0x180 + 0xB1B00, D_0035C540 + 0x400,
                    (clut_mode ^ 0x20) ? 0x21 : 0x20);
                clut_mode = 0x20;
                p++;
                Texture_SendTexFlush();
                verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
                verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
                verts[0][2] = 0x124F800;
                verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 0xC) * 16;
                verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 0xC) * 16;
                verts[1][2] = 0x124F800;
                func_00178700(D_01ADEDA0, verts, 0x4007FF8551307B20ULL, tex_uv, 0x306B4000, 1);
                pos_x += 0xC;
            } else {
                if (glyph & 1) {
                    tex_uv[1] = 0.999f;
                    tex_uv[0] = 0.5f;
                    tex_uv[2] = 0.999f;
                } else {
                    tex_uv[0] = 0.0f;
                    tex_uv[2] = 0.499f;
                    tex_uv[1] = 0.999f;
                }
                tex_uv[3] = 0.0f;
                item_act_h_upload_small_glyph(glyph / 2 + 0x4C2, 1);
                p++;
                Texture_SendTexFlush();
                verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
                verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
                verts[0][2] = 0x124F800;
                verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 7) * 16;
                verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
                verts[1][2] = 0x124F800;
                func_00178700(D_01ADEDA0, verts, 0x4007FF8511307B20ULL, tex_uv, 0x306B4000, 1);
                pos_x += 8;
            }
        } else if (*p == '_') {
            D_01ADEDA0[0] = (p[1] - '0') * 16;
            D_01ADEDA0[1] = (p[2] - '0') * 16;
            D_01ADEDA0[2] = (p[3] - '0') * 16;
            p += 4;
        } else if (*p == '@') {
            D_01ADEDA0[3] = (p[1] - '0') * 16;
            p += 2;
        } else {
            if (*p == '\n') {
                pos_x = start_x;
                if (small_mode == 0) {
                    pos_y += 0xC;
                } else {
                    pos_y += 8;
                }
            }
            p++;
        }
            continue;
        }

        if (small_mode == 0) {
            item_act_h_upload_glyph_tex(D_0035C540 + (row * 42 + glyph) * 0x240 + 0x800, D_0035C540,
                (clut_mode ^ 0x10) ? 0x11 : 0x10);
            clut_mode = 0x10;
            p += 2;
            Texture_SendTexFlush();
            verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
            verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
            verts[0][2] = 0x124F800;
            verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 0x18) * 16;
            verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 0xC) * 16;
            verts[1][2] = 0x124F800;
            func_00178700(D_01ADEDA0, verts, 0x4007FF8555307B20ULL, tex_uv, 0x306B4000, 1);
            pos_x += 0x18;
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }
        } else {
            tex_uv[0] = 0.0f;
            tex_uv[2] = 0.999f;
            tex_uv[1] = 0.999f;
            tex_uv[3] = 0.0f;
            item_act_h_upload_small_glyph(row * 42 + glyph, 1);
            p += 2;
            Texture_SendTexFlush();
            verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
            verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
            verts[0][2] = 0x124F800;
            verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 0xF) * 16;
            verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
            verts[1][2] = 0x124F800;
            func_00178700(D_01ADEDA0, verts, 0x4007FF8511307B20ULL, tex_uv, 0x306B4000, 1);
            pos_x += 0x10;
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }
        }

    }
}
