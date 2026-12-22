#include "common.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/stdio.h"
#include "game/item.h"
#include "game/libdev.h"
#include "game/math.h"
#include "game/ui.h"
#include "game/core.h"
#include "game/gfx.h"

/* Retail calls this without a prototype and passes only three arguments. */
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text, ...);

void Hud_DrawText(s32 pos_x, s32 pos_y, const char *text) {
    sceVu0IVECTOR verts[2];
    sceVu0FVECTOR tex_uv;
    sceVu0IVECTOR unused[2]; /* The frame has space for two more vectors. */
    s32 start_x;
    s32 clut_mode;
    s32 table_mode;
    s32 small_mode;
    u8 ch;
    s32 glyph_mode;
    s32 glyph;
    s32 row;
    f32 glyph_uv_end = 0.75f;
    s32 i;

    (void)unused;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    start_x = pos_x;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = glyph_uv_end;
    tex_uv[3] = glyph_uv_end;
    verts[1][3] = 0;
    verts[0][3] = 0;
    hud_text_color[2] = 0x70;
    hud_text_color[1] = 0x70;
    hud_text_color[0] = 0x70;
    hud_text_color[3] = 0x80;
    clut_mode = 0xFF;
    table_mode = 0;
    small_mode = 0;
    /* Retail reloads text for each glyph test after the unsigned terminator check. */
    while ((ch = (u8)*text) != 0) {
        if ((u8)*text & 0x80) {
            if (table_mode == 0) {
                i = (((u8)*text & 0x7F) << 7) + ((u8)text[1] & 0x7F);
                glyph = item_font_map->positions[i].column;
                row = item_font_map->positions[i].row;
            } else {
                for (i = 0; i < 1259; i++) {
                    if (item_font_map->codes[i].lead == (u8)text[0] &&
                            item_font_map->codes[i].trail == (u8)text[1]) {
                        break;
                    }
                }

                glyph = i % 42;
                row = i / 42;
            }
        } else {
            glyph_mode = 0;
            if ((u8)*text == ' ') {
                if (small_mode != 0) {
                    pos_x += 8;
                } else {
                    pos_x += 12;
                }

                text++;
                continue;
            }

            if ((u8)*text == 1) {
                text++;
                table_mode = 1;
                continue;
            }

            if ((u8)*text == 2) {
                small_mode = 1;
                text++;
                continue;
            }

            if ((u8)*text >= '0' && (u8)*text <= '9') {
                glyph_mode = 1;
                glyph = (u8)*text - '0';
            }

            if ((u8)*text >= 'A' && (u8)*text <= 'Z') {
                glyph_mode = 1;
                glyph = (u8)*text - 'A' + 10;
            }

            if ((u8)*text >= 'a' && (u8)*text <= 'z') {
                glyph_mode = 1;
                glyph = (u8)*text - 'a' + 36;
            }

            if ((u8)*text == '.') {
                glyph = 0x3E;
                glyph_mode = 1;
            }

            if ((u8)*text == ',') {
                glyph = 0x3F;
                glyph_mode = 1;
            }

            if ((u8)*text == '(') {
                glyph = 0x40;
                glyph_mode = 1;
            }

            if ((u8)*text == ')') {
                glyph = 0x41;
                glyph_mode = 1;
            }

            if ((u8)*text == '!') {
                glyph = 0x42;
                glyph_mode = 1;
            }

            if ((u8)*text == '?') {
                glyph = 0x43;
                glyph_mode = 1;
            }

            if ((u8)*text == '\'') {
                glyph = 0x44;
                glyph_mode = 1;
            }

            if ((u8)*text == '"') {
                glyph = 0x45;
                glyph_mode = 1;
            }

            if ((u8)*text == '^') {
                glyph = 0x45;
                glyph_mode = 1;
            }

            if ((u8)*text == '-') {
                glyph = 0x46;
                glyph_mode = 1;
            }

            if ((u8)*text == ':') {
                glyph = 0x47;
                glyph_mode = 1;
            }

            if ((u8)*text == '&') {
                glyph = 0x48;
                glyph_mode = 1;
            }

            if ((u8)*text == '%') {
                glyph = 0x49;
                glyph_mode = 1;
            }

            if ((u8)*text == '[') {
                glyph = 0x4A;
                glyph_mode = 1;
            }

            if ((u8)*text == ']') {
                glyph = 0x4B;
                glyph_mode = 1;
            }

            if ((u8)*text == '/') {
                glyph = 0x4C;
                glyph_mode = 1;
            }

            if (glyph_mode == 1) {
                if (small_mode != 1) {
                    glyph_mode = clut_mode == 0x20 ? 0x20 : 0x21;
                    item_act_h_upload_glyph_tex(item_font_data->narrow_glyphs[glyph],
                            item_font_data->narrow_palette, glyph_mode);
                    clut_mode = 0x20;
                    text++;
                    Texture_SendTexFlush();
                    verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
                    verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
                    verts[0][2] = 0x124F800;
                    verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 12) * 16;
                    verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
                    verts[1][2] = 0x124F800;
                    Hud_DrawTexturedSprite(
                            hud_text_color, verts, 0x4007FF8551307B20ULL, tex_uv, 0x306B4000, 1);
                    pos_x += 12;
                } else {
                    if (glyph & 1) {
                        tex_uv[1] = 0.999f;
                        tex_uv[0] = 0.5f;
                        tex_uv[2] = 0.999f;
                        tex_uv[3] = 0.0f;
                    } else {
                        tex_uv[0] = 0.0f;
                        tex_uv[2] = 0.499f;
                        tex_uv[1] = 0.999f;
                        tex_uv[3] = 0.0f;
                    }

                    item_act_h_upload_small_glyph(glyph / 2 + 1218, 1);
                    text++;
                    Texture_SendTexFlush();
                    verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
                    verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
                    verts[0][2] = 0x124F800;
                    verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 7) * 16;
                    verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
                    verts[1][2] = 0x124F800;
                    Hud_DrawTexturedSprite(
                            hud_text_color, verts, 0x4007FF8511307B20ULL, tex_uv, 0x306B4000, 1);
                    pos_x += 8;
                }
            } else if ((u8)*text == '_') {
                hud_text_color[0] = ((u8)text[1] - '0') * 16;
                hud_text_color[1] = ((u8)text[2] - '0') * 16;
                hud_text_color[2] = ((u8)text[3] - '0') * 16;
                text += 4;
            } else if ((u8)*text == '@') {
                hud_text_color[3] = ((u8)text[1] - '0') * 16;
                text += 2;
            } else {
                if ((u8)*text == '\n') {
                    pos_x = start_x;
                    if (small_mode == 0) {
                        pos_y += 12;
                    } else {
                        pos_y += 8;
                    }
                }

                text++;
            }

            continue;
        }

        if (small_mode == 0) {
            glyph_mode = clut_mode == 0x10 ? 0x10 : 0x11;
            item_act_h_upload_glyph_tex(item_font_data->wide_glyphs[row * 42 + glyph],
                    item_font_data->wide_palette, glyph_mode);
            clut_mode = 0x10;
            text += 2;
            Texture_SendTexFlush();
            verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
            verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
            verts[0][2] = 0x124F800;
            verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 24) * 16;
            verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
            verts[1][2] = 0x124F800;
            Hud_DrawTexturedSprite(
                    hud_text_color, verts, 0x4007FF8555307B20ULL, tex_uv, 0x306B4000, 1);
            pos_x += 24;
            Menu_WaitForTransferInline();
        } else {
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.999f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.0f;
            item_act_h_upload_small_glyph(row * 42 + glyph, 1);
            text += 2;
            Texture_SendTexFlush();
            verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
            verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
            verts[0][2] = 0x124F800;
            verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 15) * 16;
            verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
            verts[1][2] = 0x124F800;
            Hud_DrawTexturedSprite(
                    hud_text_color, verts, 0x4007FF8511307B20ULL, tex_uv, 0x306B4000, 1);
            pos_x += 16;
            Menu_WaitForTransferInline();
        }
    }
}

void Hud_DrawMessageText(s32 pos_x, s32 pos_y, const char *text) {
    sceVu0IVECTOR verts[2];
    sceVu0FVECTOR tex_uv;
    sceVu0IVECTOR unused[2]; /* The frame has space for two more vectors. */
    s32 start_x;
    s32 clut_mode;
    s32 table_mode;
    s32 small_mode;
    u8 ch;
    s32 glyph_mode;
    s32 glyph;
    s32 row;
    f32 glyph_uv_end = 0.75f;
    s32 i;

    (void)unused;
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    start_x = pos_x;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = glyph_uv_end;
    tex_uv[3] = glyph_uv_end;
    verts[1][3] = 0;
    verts[0][3] = 0;
    hud_text_color[2] = 0x70;
    hud_text_color[1] = 0x70;
    hud_text_color[0] = 0x70;
    hud_text_color[3] = 0x80;
    clut_mode = 0xFF;
    table_mode = 0;
    small_mode = 0;
    /* Retail reloads text for each glyph test after the unsigned terminator check. */
    while ((ch = (u8)*text) != 0) {
        if ((u8)*text & 0x80) {
            if (table_mode == 0) {
                i = (((u8)*text & 0x7F) << 7) + ((u8)text[1] & 0x7F);
                glyph = item_font_map->positions[i].column;
                row = item_font_map->positions[i].row;
            } else {
                for (i = 0; i < 1259; i++) {
                    if (item_font_map->codes[i].lead == (u8)text[0] &&
                            item_font_map->codes[i].trail == (u8)text[1]) {
                        break;
                    }
                }

                glyph = i % 42;
                row = i / 42;
            }
        } else {
            glyph_mode = 0;
            if ((u8)*text == ' ') {
                pos_x += 12;
                text++;
                continue;
            }

            if ((u8)*text == 1) {
                table_mode = 1;
                text++;
                continue;
            }

            if ((u8)*text == 2) {
                small_mode = 1;
                text++;
                continue;
            }

            if ((u8)*text >= '0' && (u8)*text <= '9') {
                glyph_mode = 1;
                glyph = (u8)*text - '0';
            }

            if ((u8)*text >= 'A' && (u8)*text <= 'Z') {
                glyph_mode = 1;
                glyph = (u8)*text - 'A' + 10;
            }

            if ((u8)*text >= 'a' && (u8)*text <= 'z') {
                glyph_mode = 1;
                glyph = (u8)*text - 'a' + 36;
            }

            if ((u8)*text == '.') {
                glyph = 0x3E;
                glyph_mode = 1;
            }

            if ((u8)*text == ',') {
                glyph = 0x3F;
                glyph_mode = 1;
            }

            if ((u8)*text == '(') {
                glyph = 0x40;
                glyph_mode = 1;
            }

            if ((u8)*text == ')') {
                glyph = 0x41;
                glyph_mode = 1;
            }

            if ((u8)*text == '!') {
                glyph = 0x42;
                glyph_mode = 1;
            }

            if ((u8)*text == '?') {
                glyph = 0x43;
                glyph_mode = 1;
            }

            if ((u8)*text == '\'') {
                glyph = 0x44;
                glyph_mode = 1;
            }

            if ((u8)*text == '"') {
                glyph = 0x45;
                glyph_mode = 1;
            }

            if ((u8)*text == '^') {
                glyph = 0x45;
                glyph_mode = 1;
            }

            if ((u8)*text == '-') {
                glyph = 0x46;
                glyph_mode = 1;
            }

            if ((u8)*text == ':') {
                glyph = 0x47;
                glyph_mode = 1;
            }

            if ((u8)*text == '&') {
                glyph = 0x48;
                glyph_mode = 1;
            }

            if ((u8)*text == '%') {
                glyph = 0x49;
                glyph_mode = 1;
            }

            if ((u8)*text == '[') {
                glyph = 0x4A;
                glyph_mode = 1;
            }

            if ((u8)*text == ']') {
                glyph = 0x4B;
                glyph_mode = 1;
            }

            if ((u8)*text == '/') {
                glyph = 0x4C;
                glyph_mode = 1;
            }

            if (glyph_mode == 1) {
                glyph_mode = clut_mode == 0x20 ? 0x20 : 0x21;
                item_act_h_upload_glyph_tex(item_font_data->narrow_glyphs[glyph],
                        item_font_data->narrow_palette, glyph_mode);
                clut_mode = 0x20;
                text++;
                Texture_SendTexFlush();
                verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
                verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
                verts[0][2] = 0x124F800;
                verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 12) * 16;
                verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
                verts[1][2] = 0x124F800;
                Hud_DrawTexturedSprite(
                        hud_text_color, verts, 0x4007FF8551307B20ULL, tex_uv, 0x306B4000, 1);
                pos_x += 12;
            } else if ((u8)*text == '_') {
                hud_text_color[0] = ((u8)text[1] - '0') * 16;
                hud_text_color[1] = ((u8)text[2] - '0') * 16;
                hud_text_color[2] = ((u8)text[3] - '0') * 16;
                text += 4;
            } else if ((u8)*text == '@') {
                hud_text_color[3] = ((u8)text[1] - '0') * 16;
                text += 2;
            } else {
                if ((u8)*text == '\n') {
                    pos_x = start_x;
                    if (small_mode == 0) {
                        pos_y += 12;
                    } else {
                        pos_y += 8;
                    }
                }

                text++;
            }

            continue;
        }

        if (small_mode == 0) {
            glyph_mode = clut_mode == 0x10 ? 0x10 : 0x11;
            item_act_h_upload_glyph_tex(item_font_data->wide_glyphs[row * 42 + glyph],
                    item_font_data->wide_palette, glyph_mode);
            clut_mode = 0x10;
            text += 2;
            Texture_SendTexFlush();
            verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
            verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
            verts[0][2] = 0x124F800;
            verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 24) * 16;
            verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
            verts[1][2] = 0x124F800;
            Hud_DrawTexturedSprite(
                    hud_text_color, verts, 0x4007FF8555307B20ULL, tex_uv, 0x306B4000, 1);
            pos_x += 24;
            Menu_WaitForTransferInline();
        } else {
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.999f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.0f;
            item_act_h_upload_small_glyph(row * 42 + glyph, 1);
            text += 2;
            Texture_SendTexFlush();
            verts[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
            verts[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
            verts[0][2] = 0x124F800;
            verts[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 15) * 16;
            verts[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
            verts[1][2] = 0x124F800;
            Hud_DrawTexturedSprite(
                    hud_text_color, verts, 0x4007FF8511307B20ULL, tex_uv, 0x306B4000, 1);
            pos_x += 16;
            Menu_WaitForTransferInline();
        }
    }
}

void Hud_DrawTexturedSprite(
        s32 *color, s32 verts[][4], u64 tex0, f32 *tex_uv, u32 prim, s32 setup) {
    GifCursor *cursor;
    GifTexVertex *out;
    GifCursor end;
    s32 vertex_pad;
    s32 i;
    s32 qwc;

    SPR_GIF_AREA->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    if (setup == 1) {
        GsAdPair *texture;
        GsAdPair *palette;
        GifCursor *texture_cursor = &SPR_GIF_AREA->tex_cursor;

        SPR_GIF_AREA->tex_tag.words[0] = 0x8004;
        SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
        SPR_GIF_AREA->tex_tag.words[2] = 0xE;
        SPR_GIF_AREA->tex_tag.words[3] = 0;
        SPR_GIF_AREA->tex2_tag.words[0] = 0x8002;
        SPR_GIF_AREA->tex2_tag.words[1] = 0x10004000;
        SPR_GIF_AREA->tex2_tag.words[2] = 0xE;
        SPR_GIF_AREA->tex2_tag.words[3] = 0;
        *texture_cursor->qw++ = SPR_GIF_AREA->tex_tag;
        texture = SPR_GIF_AREA->tex_cursor.pair;
        texture[0].data = 0;
        texture[0].reg = GS_REG_PRIM;
        texture[2].data = tex0;
        texture[2].reg = GS_REG_TEX0_1;
        texture[1].data = 0;
        texture[1].reg = GS_REG_TEX1_1;
        texture[3].data = 0;
        texture[3].reg = GS_REG_CLAMP_1;
        texture += 4;
        SPR_GIF_AREA->tex_cursor.pair = texture;
        *texture_cursor->qw++ = SPR_GIF_AREA->tex2_tag;
        palette = SPR_GIF_AREA->tex_cursor.pair;
        palette[0].data = 4;
        palette[0].reg = GS_REG_TEXCLUT;
        palette[1].data = tex0;
        palette[1].reg = GS_REG_TEX2_1;
        palette += 2;
        SPR_GIF_AREA->tex_cursor.pair = palette;
    }

    cursor = &SPR_GIF_AREA->tex_cursor;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 2; i++) {
        out = cursor->tex_vert;
        end.tex_vert = out + 1;
        out->xyz[0] = verts[i][0];
        out->st[0] = tex_uv[i * 2];
        out->xyz[1] = verts[i][1];
        out->st[1] = tex_uv[i * 2 + 1];
        out->st[2] = 1.0f;
        out->xyz[2] = verts[i][2];
        out->st_pad = 0.0f;
        vertex_pad = verts[i][3];
        cursor->tex_vert = end.tex_vert;
        out->xyz[3] = vertex_pad;
        out->rgbaq[0] = color[0];
        out->rgbaq[1] = color[1];
        out->rgbaq[2] = color[2];
        out->rgbaq[3] = color[3];
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, u32))(
                (u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void MessageWindow_DrawFrame(s32 pos_x, s32 pos_y, s32 height) {
    s32 rgba[4];
    s32 pos[2][4];
    f32 tex_uv[4];
    f32 v_top;
    f32 v_bottom;
    s32 bottom_y;
    s32 top;
    s32 bottom;
    s32 left_end;
    s32 mid_end;
    s32 screen_x;

    if (!(height & 0x100)) {
        v_bottom = height;
        v_bottom = v_bottom * 0.9999f * 0.015625f;
        v_top = 0.001f;
        GsState_SetAlpha(0, 1, 0, 1, 0, 1);
        screen_x = pos_x + GS_SCREEN_ORIGIN_X;
        top = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
        bottom_y = height + GS_SCREEN_ORIGIN_Y;
        bottom = (pos_y + bottom_y) * 16;
        left_end = (screen_x + 64) * 16;
        rgba[3] = rgba[2] = rgba[1] = rgba[0] = 0x70;
        tex_uv[0] = 0.01f;
        tex_uv[2] = 0.499f;
        pos[0][0] = screen_x * 16;
        tex_uv[1] = v_top;
        tex_uv[3] = v_bottom;
        pos[0][1] = top;
        pos[0][2] = 0x124F7F0;
        pos[0][3] = 0;
        pos[1][0] = left_end;
        pos[1][1] = bottom;
        pos[1][2] = 0x124F7F0;
        pos[1][3] = 0;
        Hud_DrawTexturedSprite(rgba, pos, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
        tex_uv[0] = 0.5f;
        mid_end = (screen_x + 464) * 16;
        tex_uv[2] = 0.749f;
        pos[0][0] = left_end;
        tex_uv[1] = v_top;
        tex_uv[3] = v_bottom;
        pos[0][1] = top;
        pos[0][2] = 0x124F7F0;
        pos[0][3] = 0;
        pos[1][0] = mid_end;
        pos[1][1] = bottom;
        pos[1][2] = 0x124F7F0;
        pos[1][3] = 0;
        Hud_DrawTexturedSprite(rgba, pos, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
        tex_uv[0] = 0.75f;
        tex_uv[1] = v_top;
        tex_uv[2] = 0.99f;
        tex_uv[3] = v_bottom;
        pos[0][0] = mid_end;
        pos[0][1] = top;
        pos[1][0] = (screen_x + 496) * 16;
        pos[1][1] = bottom;
        pos[0][2] = 0x124F7F0;
        pos[1][2] = 0x124F7F0;
        pos[0][3] = 0;
        pos[1][3] = 0;
        Hud_DrawTexturedSprite(rgba, pos, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}

#define HUD_CHARGE_PULSE()                                                \
    (((game_frame_counter & 0x1F) < 16) ? (game_frame_counter & 0x1F) * 2 \
                                        : (32 - (game_frame_counter & 0x1F)) * 2)

void Hud_DrawStatusGauges(void) {
    s32 corner_x[4];
    s32 corner_y[4];
    s32 rgba[4];
    s32 coords[2][4];
    s32 quad[4][4];
    f32 tex_uv[4];
    char digits[16];
    sceVu0FVECTOR delta;
    s32 alpha;
    f32 yaw;
    f32 dist;
    s32 threat;
    s32 level;
    u32 phase;
    s32 pulse;
    s32 charge;
    s32 width;
    s32 start_x;
    s32 i; /* Separate percentage and digit counters change the loop setup. */
    ActorCtrl *slot;

    alpha = 0x80 - (game_work_state.gauge_fade << 7) / 100;
    yaw = game_camera.rot[1];
    corner_x[0] = sinf(5.497787f - yaw) * 22.627417f;
    corner_y[0] = cosf(5.497787f - yaw) * 11.313708f;
    corner_x[1] = sinf(3.9269905f - yaw) * 22.627417f;
    corner_y[1] = cosf(3.9269905f - yaw) * 11.313708f;
    corner_x[2] = sinf(0.7853981f - yaw) * 22.627417f;
    corner_y[2] = cosf(0.7853981f - yaw) * 11.313708f;
    corner_x[3] = sinf(2.3561945f - yaw) * 22.627417f;
    corner_y[3] = cosf(2.3561945f - yaw) * 11.313708f;
    FlushCache(0);
    if (game_work_state.cam_anchor_flag_a == 0 && game_work_state.menu_request == 0) {
        HudMessage_Update();
        RingSelectBar_Draw();
        GsState_SetAlpha(0, 1, 0, 1, 0, 1);
        rgba[0] = 0x70;
        rgba[1] = 0x70;
        rgba[2] = 0x70;
        rgba[3] = alpha;
        tex_uv[0] = 0.0f;
        tex_uv[1] = 0.0f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        coords[0][0] = 0x6BC0;
        coords[0][1] = 0x7920;
        coords[0][2] = 0x124F7F0;
        coords[0][3] = 0;
        coords[1][0] = 0x7BC0;
        coords[1][1] = 0x7D20;
        coords[1][2] = 0x124F7F0;
        coords[1][3] = 0;
        Hud_DrawTexturedSprite(rgba, coords, 0x4007F885E1313980ULL, tex_uv, 0x302B4000, 1);
        phase = game_frame_counter & 0x3F;
        if (phase < 32) {
            pulse = phase + 0x10;
        } else {
            pulse = 0x50 - phase;
        }

        rgba[0] = pulse;
        rgba[1] = pulse + 0x50;
        rgba[2] = pulse;
        threat = 0;
        for (i = 0; i < stage_control->active_slots; i++) {
            slot = &active_actor_slots[i];
            if (slot->entity_id == 0 || (slot->actor->flags & 4) || (slot->actor->flags & 1)) {
                continue;
            }

            Vector_Subtract(delta, slot->actor->pos, game_camera.pos);
            dist = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            if (!(1600.0f < dist)) {
                threat += (s32)(1600.0f - dist) / 16;
            }
        }

        if (threat > 240) {
            level = 80;
        } else {
            level = threat / 3;
        }

        rgba[0] += (level > 40) ? (level - 40) * 3 : 0;
        rgba[1] += (level > 40) ? 40 - level : 0;
        rgba[2] += (level < 40) ? (40 - level) * 2 : 0;
        rgba[3] = alpha;
        tex_uv[0] = 0.75f;
        tex_uv[1] = 0.5f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        quad[0][2] = 0x124F800;
        quad[0][3] = 0;
        quad[1][2] = 0x124F800;
        quad[1][3] = 0;
        quad[2][2] = 0x124F800;
        quad[2][3] = 0;
        quad[3][2] = 0x124F800;
        quad[3][3] = 0;
        quad[0][0] = (corner_x[0] + GS_SCREEN_ORIGIN_X + 40) * 16;
        quad[0][1] = (corner_y[0] + GS_SCREEN_ORIGIN_Y + 21) * 16;
        quad[1][0] = (corner_x[1] + GS_SCREEN_ORIGIN_X + 40) * 16;
        quad[1][1] = (corner_y[1] + GS_SCREEN_ORIGIN_Y + 21) * 16;
        quad[2][0] = (corner_x[2] + GS_SCREEN_ORIGIN_X + 40) * 16;
        quad[2][1] = (corner_y[2] + GS_SCREEN_ORIGIN_Y + 21) * 16;
        quad[3][0] = (corner_x[3] + GS_SCREEN_ORIGIN_X + 40) * 16;
        quad[3][1] = (corner_y[3] + GS_SCREEN_ORIGIN_Y + 21) * 16;
        Hud_DrawTexturedQuad(rgba, quad, 0x4007F9059D30BA00ULL, tex_uv, 0x200000);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        if (game_work_state.max_mp > 0) {
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.0f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.1875f;
            rgba[0] = 0x25;
            rgba[1] = 0x2B;
            rgba[2] = 0x17;
            rgba[3] = alpha;
            coords[0][0] = 0x71C0;
            coords[0][1] = 0x7BA0;
            coords[0][2] = 0x124F800;
            coords[0][3] = 0;
            coords[1][0] = 0x79C0;
            coords[1][1] = 0x7BF0;
            coords[1][2] = 0x124F800;
            coords[1][3] = 0;
            Hud_DrawTexturedSprite(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
            rgba[0] = 0x6F;
            rgba[1] = 0x80;
            rgba[2] = 0x44;
            rgba[3] = alpha;
            coords[1][0] = ((game_work_state.cur_mp << 7) / game_work_state.max_mp +
                                   GS_SCREEN_ORIGIN_X + 92) *
                           16;
            coords[0][2] = 0x124F810;
            coords[1][2] = 0x124F810;
            coords[0][0] = 0x71C0;
            coords[0][1] = 0x7BA0;
            coords[1][1] = 0x7BF0;
            coords[0][3] = 0;
            coords[1][3] = 0;
            Hud_DrawTexturedSprite(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        }

        if (hud_previous_hp == 9999) {
            hud_previous_hp = game_work_state.cur_hp;
        } else if (hud_previous_hp != game_work_state.cur_hp) {
            hud_hp_change_from = hud_previous_hp;
            hud_hp_change_frame = 1;
        }

        tex_uv[0] = 0.0f;
        tex_uv[1] = 0.0f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.1875f;
        rgba[0] = 0x2C;
        rgba[1] = 0x28;
        rgba[2] = 0x16;
        rgba[3] = alpha;
        coords[0][0] = 0x71C0;
        coords[0][1] = 0x7B20;
        coords[0][2] = 0x124F800;
        coords[0][3] = 0;
        coords[1][0] = 0x79C0;
        coords[1][1] = 0x7B70;
        coords[1][2] = 0x124F800;
        coords[1][3] = 0;
        Hud_DrawTexturedSprite(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        if (hud_hp_change_frame != 0) {
            start_x = (game_work_state.cur_hp << 7) / game_work_state.max_hp;
            coords[1][0] =
                    ((hud_hp_change_from << 7) / game_work_state.max_hp + GS_SCREEN_ORIGIN_X + 92) *
                    16;
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.0f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.1875f;
            rgba[0] = 0x85 - hud_hp_change_frame * 0x59 / 64;
            rgba[1] = 0x77 - hud_hp_change_frame * 0x4F / 64;
            rgba[2] = 0x43 - hud_hp_change_frame * 0x2D / 64;
            rgba[3] = alpha;
            coords[0][1] = 0x7B20;
            coords[1][1] = 0x7B70;
            coords[0][3] = 0;
            coords[1][3] = 0;
            coords[0][2] = 0x124F810;
            coords[1][2] = 0x124F810;
            coords[0][0] = (start_x + GS_SCREEN_ORIGIN_X + 92) * 16;
            Hud_DrawTexturedSprite(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
            hud_hp_change_frame++;
            if (hud_hp_change_frame >= 64) {
                hud_hp_change_frame = 0;
            }
        }

        rgba[0] = 0x85;
        rgba[1] = 0x77;
        rgba[2] = 0x43;
        rgba[3] = alpha;
        coords[1][0] =
                ((game_work_state.cur_hp << 7) / game_work_state.max_hp + GS_SCREEN_ORIGIN_X + 92) *
                16;
        coords[0][0] = 0x71C0;
        coords[0][1] = 0x7B20;
        coords[1][1] = 0x7B70;
        coords[0][2] = 0x124F810;
        coords[1][2] = 0x124F810;
        coords[0][3] = 0;
        coords[1][3] = 0;
        Hud_DrawTexturedSprite(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        rgba[0] = 0x70;
        rgba[1] = 0x70;
        rgba[2] = 0x70;
        rgba[3] = alpha;
        if (game_work_state.max_mp != 0) {
            i = game_work_state.cur_mp * 100 / game_work_state.max_mp;
        } else {
            i = 0;
        }

        if (i < 50) {
            rgba[0] = 0x70;
            rgba[1] = 0x70;
            rgba[2] = 0x20;
            rgba[3] = alpha;
        }

        if (i < 20) {
            rgba[0] = 0x70;
            rgba[1] = 0x20;
            rgba[2] = 0x18;
            rgba[3] = alpha;
        }

        sprintf(digits, "%3d", game_work_state.cur_mp);
        for (i = 0; i < 3; i++) {
            if ((u8)digits[i] != ' ') {
                item_act_f_set_digit_uv(tex_uv, digits[i]);
                coords[0][0] = 0x78A0 + i * 0x100;
                coords[0][1] = 0x7B60;
                coords[0][2] = 0x124F820;
                coords[0][3] = 0;
                coords[1][0] = 0x79A0 + i * 0x100;
                coords[1][1] = 0x7C20;
                coords[1][2] = 0x124F820;
                coords[1][3] = 0;
                Hud_DrawTexturedSprite(rgba, coords, 0x4007F9059D30BA00ULL, tex_uv, 0x302B4000, 1);
            }
        }

        rgba[0] = 0x70;
        rgba[1] = 0x70;
        rgba[2] = 0x70;
        rgba[3] = alpha;
        i = game_work_state.cur_hp * 100 / game_work_state.max_hp;
        if (i < 50) {
            rgba[2] = 0x20;
        }

        if (i < 20) {
            rgba[0] = 0x70;
            rgba[1] = 0x20;
            rgba[2] = 0x18;
        }

        if (hud_hp_flash_timer != 0) {
            hud_hp_flash_timer--;
            if ((hud_hp_flash_timer & 3) == 0) {
                rgba[0] = 0xF0;
                rgba[2] = 0x60;
                rgba[1] = 0x60;
            }
        }

        sprintf(digits, "%3d", game_work_state.cur_hp);
        for (i = 0; i < 3; i++) {
            if ((u8)digits[i] != ' ') {
                item_act_f_set_digit_uv(tex_uv, digits[i]);
                coords[0][0] = 0x78A0 + i * 0x100;
                coords[0][1] = 0x7AD0;
                coords[0][2] = 0x124F820;
                coords[0][3] = 0;
                coords[1][0] = 0x79A0 + i * 0x100;
                coords[1][1] = 0x7B90;
                coords[1][2] = 0x124F820;
                coords[1][3] = 0;
                Hud_DrawTexturedSprite(rgba, coords, 0x4007F9059D30BA00ULL, tex_uv, 0x302B4000, 1);
            }
        }

        charge = game_work_state.ring_charge;
        if (charge > 0) {
            rgba[3] = alpha;
            width = charge * 138 / 100;
            if (charge == 100) {
                rgba[0] = HUD_CHARGE_PULSE() + 0x58;
                rgba[1] = HUD_CHARGE_PULSE() + 0x90;
                rgba[2] = HUD_CHARGE_PULSE() + 0x58;
            } else {
                rgba[0] = (charge << 5) / 100 + 0x30;
                rgba[1] = charge * 0x30 / 100 + 0x40;
                rgba[2] = charge * 0x30 / 100 + 0x40;
            }

            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.5f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.6f;
            coords[0][0] = 0x7100;
            coords[0][1] = 0x7A90;
            coords[0][2] = 0x124F820;
            coords[0][3] = 0;
            coords[1][0] = (width + GS_SCREEN_ORIGIN_X + 80) * 16;
            coords[1][1] = 0x7AD0;
            coords[1][2] = 0x124F820;
            coords[1][3] = 0;
            Hud_DrawTexturedSprite(rgba, coords, 0x4007FA0595307A30ULL, tex_uv, 0x302B4000, 1);
        } else if (charge < 0) {
            item_act_h_draw_text_fmt_b(144, 23, "_944\241\337");
        }
    }

    RingCharge_Update();
    if ((game_work_state.accessory_flags & ACCESSORY_CREATE_LIFE) &&
            game_work_state.regen_frames % 480 == 479) {
        player_add_hp(1);
    }

    if ((game_work_state.accessory_flags & ACCESSORY_DARK_PACT) &&
            game_work_state.regen_frames % 320 == 319) {
        player_add_mp(1);
    }

    game_work_state.regen_frames++;
    hud_previous_hp = game_work_state.cur_hp;
}
