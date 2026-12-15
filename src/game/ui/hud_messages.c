#include "common.h"
#include "sdk/stdio.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/input.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/ui.h"

void Hud_DrawShadedTriangle(s32 colors[][4], s32 coords[][4], u32 prim) {
    volatile GifCursor *cursor; /* Read the scratchpad cursor before the first coordinate. */
    const volatile s32 *vert; /* A plain vertex read moves ahead of the cursor. */
    GifPointVertex *out;
    GifCursor end;
    s32 i;
    s32 qwc;

    cursor = &SPR_GIF_AREA->cursor;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8003;
    SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x41;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 3; i++) {
        vert = coords[i];
        out = cursor->point_vert;
        end.point_vert = out + 1;
        out->xyz.pos_x = vert[0];
        cursor->point_vert = end.point_vert;
        out->xyz.pos_y = vert[1];
        out->xyz.pos_z = vert[2];
        out->xyz.pad = vert[3];
        out->rgbaq.words[0] = colors[i][0];
        out->rgbaq.words[1] = colors[i][1];
        out->rgbaq.words[2] = colors[i][2];
        out->rgbaq.words[3] = colors[i][3];
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, u32))(
                (u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void Hud_DrawGrayRectangle(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 rgba[4];
    SpriteVertex verts[2];
    SprGifArea *area;
    volatile GifCursor *cursor; /* Read the scratchpad cursor before the first coordinate. */
    GifPointVertex *out;
    GifCursor end;
    const volatile SpriteVertex *vert; /* A plain vertex read moves ahead of the cursor. */
    s32 right;
    s32 bottom;
    u32 prim;
    s32 i;
    s32 qwc;

    area = SPR_GIF_AREA;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(2, 0, 0, 1, 0, 0);
    right = width + GS_SCREEN_ORIGIN_X;
    bottom = height + GS_SCREEN_ORIGIN_Y;
    prim = 0x20234000;
    rgba[2] = 0x40;
    rgba[1] = 0x40;
    rgba[0] = 0x40;
    rgba[3] = alpha;
    verts[0].pos_x = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    verts[0].pos_y = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    verts[1].pos_x = (pos_x + right) * 16;
    verts[1].pos_y = (pos_y + bottom) * 16;
    verts[1].pos_z = 0x124F7F;
    verts[0].pos_z = 0x124F7F;
    verts[1].pad = 0;
    verts[0].pad = 0;
    area->cursor.qw = gif_packet_bufs[gif_packet_index];
    area->prim_tag.words[0] = 0x8002;
    area->prim_tag.words[1] = prim;
    area->prim_tag.words[2] = 0x41;
    area->prim_tag.words[3] = 0;
    cursor = &SPR_GIF_AREA->cursor;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    vert = verts;
    for (i = 0; i < 2; i++) {
        out = cursor->point_vert;
        end.point_vert = out + 1;
        out->xyz.pos_x = vert[i].pos_x;
        cursor->point_vert = end.point_vert;
        out->xyz.pos_y = vert[i].pos_y;
        out->xyz.pos_z = vert[i].pos_z;
        out->xyz.pad = vert[i].pad;
        out->rgbaq.words[0] = rgba[0];
        out->rgbaq.words[1] = rgba[1];
        out->rgbaq.words[2] = rgba[2];
        out->rgbaq.words[3] = rgba[3];
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, u32))(
                (u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }

    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void Hud_DrawSolidRectangle(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 color, s32 alpha) {
    s32 rgba[4];
    SpriteVertex verts[2];
    SprGifArea *area;
    volatile GifCursor *cursor; /* Read the scratchpad cursor before the first coordinate. */
    GifPointVertex *out;
    GifCursor end;
    const volatile SpriteVertex *vert; /* A plain vertex read moves ahead of the cursor. */
    s32 right;
    s32 bottom;
    u32 prim;
    s32 i;
    s32 qwc;

    area = SPR_GIF_AREA;
    GsState_SetAlpha(0, 1, 0, 1, 0, 0);
    right = width + GS_SCREEN_ORIGIN_X;
    bottom = height + GS_SCREEN_ORIGIN_Y;
    prim = 0x20234000;
    rgba[0] = (color & 0xFF0000) >> 16;
    rgba[1] = (color & 0xFF00) >> 8;
    rgba[2] = color & 0xFF;
    rgba[3] = alpha;
    verts[0].pos_x = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    verts[0].pos_y = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    verts[1].pos_x = (pos_x + right) * 16;
    verts[1].pos_y = (pos_y + bottom) * 16;
    verts[1].pad = 0;
    verts[1].pos_z = 0;
    verts[0].pad = 0;
    verts[0].pos_z = 0;
    area->cursor.qw = gif_packet_bufs[gif_packet_index];
    area->prim_tag.words[0] = 0x8002;
    area->prim_tag.words[1] = prim;
    area->prim_tag.words[2] = 0x41;
    area->prim_tag.words[3] = 0;
    cursor = &SPR_GIF_AREA->cursor;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    vert = verts;
    for (i = 0; i < 2; i++) {
        out = cursor->point_vert;
        end.point_vert = out + 1;
        out->xyz.pos_x = vert[i].pos_x;
        cursor->point_vert = end.point_vert;
        out->xyz.pos_y = vert[i].pos_y;
        out->xyz.pos_z = vert[i].pos_z;
        out->xyz.pad = vert[i].pad;
        out->rgbaq.words[0] = rgba[0];
        out->rgbaq.words[1] = rgba[1];
        out->rgbaq.words[2] = rgba[2];
        out->rgbaq.words[3] = rgba[3];
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        /* Retail sends the packet without the void prototype in scope. */
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, u32))(
                (uptr)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }

    Menu_WaitForTransferInline();
}

static inline GifTexVertex *Hud_BeginQuadInline(SprGifArea *area, u64 tex0, u32 prim) {
    GifCursor *cursor;
    GsAdPair *texture;
    GsAdPair *palette;

    cursor = &area->tex_cursor;
    area->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    area->tex_tag.words[0] = 0x8004;
    area->tex_tag.words[1] = 0x10004000;
    area->tex_tag.words[2] = 0xE;
    area->tex_tag.words[3] = 0;
    area->tex2_tag.words[0] = 0x8002;
    area->tex2_tag.words[1] = 0x10004000;
    area->tex2_tag.words[2] = 0xE;
    area->tex2_tag.words[3] = 0;
    *cursor->qw++ = area->tex_tag;
    texture = area->tex_cursor.pair;
    texture[0].data = 0;
    texture[0].reg = GS_REG_PRIM;
    texture[2].data = tex0;
    texture[2].reg = GS_REG_TEX0_1;
    texture[1].data = 0x60;
    texture[1].reg = GS_REG_TEX1_1;
    texture[3].data = 0;
    texture[3].reg = GS_REG_CLAMP_1;
    texture += 4;
    area->tex_cursor.pair = texture;
    *cursor->qw++ = area->tex2_tag;
    palette = area->tex_cursor.pair;
    palette[0].data = 4;
    palette[1].data = tex0;
    palette[0].reg = GS_REG_TEXCLUT;
    palette[1].reg = GS_REG_TEX2_1;
    palette += 2;
    area->prim_tag.words[1] = prim | 0x300E4000;
    area->prim_tag.words[0] = 0x8004;
    area->prim_tag.words[2] = 0x412;
    area->prim_tag.words[3] = 0;
    /* Writing through the member address keeps the cursor store after all four tag words. */
    *(&area->tex_cursor.pair) = palette;
    *cursor->qw++ = area->prim_tag;

    return area->tex_cursor.tex_vert;
}

static inline void Hud_SendQuadInline(SprGifArea *area, GifTexVertex *first, s32 verts[][4],
        f32 *tex_uv, s32 *color0, s32 *color1, s32 *color2, s32 *color3) {
    GifTexVertex *second;
    GifTexVertex *third;
    GifTexVertex *last;
    GifCursor end;
    GifQword *buf;
    s32 qwc;
    s32 last_y;

    /* Read the packet base before the final texture coordinate. */
    GifQword *volatile *buffers = gif_packet_bufs;
    /* A plain read of the final T coordinate moves ahead of the packet base. */
    const volatile f32 *uv = tex_uv;
    s32 blue;
    second = first + 1;
    third = first + 2;
    last = first + 3;
    end.tex_vert = first + 4;
    first->xyz[0] = verts[0][0];
    first->st[0] = tex_uv[0];
    first->xyz[1] = verts[0][1];
    first->st[1] = tex_uv[3];
    first->xyz[2] = verts[0][2];
    first->st[2] = 1.0f;
    first->st_pad = 0.0f;
    first->xyz[3] = verts[0][3];
    first->rgbaq[0] = color0[0];
    first->rgbaq[1] = color0[1];
    first->rgbaq[2] = color0[2];
    first->rgbaq[3] = color0[3];
    second->xyz[0] = verts[1][0];
    second->xyz[1] = verts[1][1];
    second->st[0] = tex_uv[0];
    second->xyz[2] = verts[0][2];
    second->st[1] = tex_uv[1];
    second->xyz[3] = verts[0][3];
    second->st_pad = 0.0f;
    second->st[2] = 1.0f;
    second->rgbaq[0] = color1[0];
    second->rgbaq[1] = color1[1];
    second->rgbaq[2] = color1[2];
    second->rgbaq[3] = color1[3];
    third->xyz[0] = verts[2][0];
    third->xyz[1] = verts[2][1];
    third->xyz[2] = verts[0][2];
    third->xyz[3] = verts[0][3];
    third->rgbaq[0] = color2[0];
    third->rgbaq[1] = color2[1];
    third->rgbaq[2] = color2[2];
    third->rgbaq[3] = color2[3];
    third->st[0] = tex_uv[2];
    last->xyz[0] = verts[3][0];
    third->st[1] = tex_uv[3];
    last_y = verts[3][1];
    third->st[2] = 1.0f;
    last->xyz[1] = last_y;
    third->st_pad = 0.0f;
    last->xyz[2] = verts[0][2];
    last->st[0] = tex_uv[2];
    last->xyz[3] = verts[0][3];
    buf = buffers[gif_packet_index];
    qwc = end.qw - buf;
    last->rgbaq[0] = color3[0];
    last->st[1] = uv[1];
    last->rgbaq[1] = color3[1];
    last->st[2] = 1.0f;
    blue = color3[2];
    last->st_pad = 0.0f;
    area->tex_cursor.tex_vert = end.tex_vert;
    last->rgbaq[2] = blue;
    last->rgbaq[3] = color3[3];
    if (qwc != 0) {
        /* Retail sends the packet without the void prototype in scope. */
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, u32))((uptr)buf, qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void Hud_DrawTexturedQuad(s32 *color, s32 verts[][4], u64 tex0, f32 *tex_uv, u32 prim) {
    SprGifArea *area = SPR_GIF_AREA;
    GifTexVertex *first = Hud_BeginQuadInline(area, tex0, prim);

    Hud_SendQuadInline(area, first, verts, tex_uv, color, color, color, color);
}

void Hud_DrawShadedTexturedQuad(s32 *color0, s32 *color1, s32 *color2, s32 *color3, s32 verts[][4],
        u64 tex0, f32 *tex_uv, u32 prim) {
    SprGifArea *area = SPR_GIF_AREA;
    GifTexVertex *first = Hud_BeginQuadInline(area, tex0, prim);

    Hud_SendQuadInline(area, first, verts, tex_uv, color0, color1, color2, color3);
}

void HudMessage_Add(const char *text, s32 color) {
    s32 i;

    for (i = 0; i < 32 && hud_messages[i].active != 0; i++) {
    }

    if (i != 32) {
        HudMessage *msg = &hud_messages[i];

        msg->active = 1;
        msg->timer = 0xAA;
        msg->color = color;
        msg->fade = 0;
        msg->fading_out = 0;
        strcpy(msg->text, text);
    }
}

void HudMessage_AddPrefixed(const char *text, s32 color) {
    s32 i;

    for (i = 0; i < 32 && hud_messages[i].active != 0; i++) {
    }

    if (i != 32) {
        HudMessage *msg = &hud_messages[i];

        msg->active = 1;
        msg->timer = 0x80;
        msg->color = color;
        msg->fade = 0;
        msg->fading_out = 0;
        sprintf(msg->text, D_0035C340, text);
    }
}

void HudMessage_Update(void) {
    HudMessage tmp;
    char text[0x100];
    HudMessage *msg;
    s32 removed;
    s32 i;
    s32 j;

    removed = 0;
    for (i = 0; i < 32; i++) {
        if (hud_messages[i].active != 0) {
            msg = &hud_messages[i];
            sprintf(text, "@%1d_%03x%s", msg->fade / 2, msg->color, msg->text);
            Hud_DrawMessageText((640 - strlen(msg->text) * 12) / 2, 0xC0, text);
            if (msg->fade < 16 && msg->fading_out == 0) {
                msg->fade++;
                if (msg->fade == 16) {
                    msg->fading_out = 1;
                }
            }

            if (msg->fading_out == 1 && msg->timer < 0x33) {
                msg->fade--;
                if (msg->fade <= 0) {
                    msg->fade = 0;
                }
            }

            msg->timer--;
            if (msg->timer <= 0) {
                msg->timer = 0;
                removed = 1;
                msg->active = 0;
            }

            break;
        }
    }

    if (removed) {
        for (i = 0; i < 31; i++) {
            for (j = i + 1; j < 32; j++) {
                if (hud_messages[i].active == 0 && hud_messages[j].active == 1) {
                    tmp = hud_messages[i];
                    hud_messages[i] = hud_messages[j];
                    hud_messages[j] = tmp;
                }
            }
        }
    }
}

void Hud_Reset(void) {
    s32 i;

    message_window.state = 0;
    ring_select_bar.timer = 0;
    ring_select_bar.slot = 0;
    message_window.fade_state = message_window.alpha = message_window.open_size =
            message_window.wait = message_window.frames = message_window.entry_count = 0;
    /* Retail assumes an integer result before reloading the message state. */
    CALL_UNPROTOTYPED(s32, RingSelectBar_Hide, (void))();
    for (i = 0; i < 32; i++) {
        hud_messages[i].active = 0;
    }

    game_work_state.ring_charge = 0;
    game_work_state.regen_frames = 0;
}

void Hud_ClearOverlays(void) {
    s32 i;

    message_window.state = 0;
    ring_select_bar.timer = 0;
    ring_select_bar.slot = 0;
    message_window.fade_state = message_window.alpha = message_window.open_size =
            message_window.wait = message_window.frames = message_window.entry_count = 0;
    /* Retail assumes an integer result before reloading the message state. */
    CALL_UNPROTOTYPED(s32, RingSelectBar_Hide, (void))();
    for (i = 0; i < 32; i++) {
        hud_messages[i].active = 0;
    }
}

s32 MessageWindow_Update(void) {
    s32 drawn;
    u32 cmd;
    s32 value;
    u32 kind;

    drawn = 0;
    if (message_window.state == 0) {
        return 0;
    }

    if (message_window.entry == 0 && message_window.state == 1) {
        if (message_window.open_size == 0) {
            message_window.fade_state = 1;
            message_window.alpha = 0;
        }

        message_window.open_size += 8;
        /* Retail expects an integer from this call to the frame draw. */
        CALL_UNPROTOTYPED(s32, MessageWindow_DrawFrame, (s32, s32, s32))(
                0x48, 0x98, message_window.open_size | (message_window.style & 0xFF00));
        drawn = 1;
        if (message_window.open_size < 0x40) {
            goto opening;
        }
    }

    if (message_window.state == 3 && message_window.entry == 0 && message_window.entry_count != 0) {
        message_window.state = 1;
        message_window.open_size = 0x40;
    }

    if (message_window.state == 2) {
        message_window.open_size -= 8;
        CALL_UNPROTOTYPED(s32, MessageWindow_DrawFrame, (s32, s32, s32))(
                0x48, 0x98, message_window.open_size | (message_window.style & 0xFF00));
        if (message_window.open_size >= 8) {
opening:

            return 1;
        }

        message_window.state = 0;

        return 0;
    }

    if (message_window.state == 3) {
        CALL_UNPROTOTYPED(s32, MessageWindow_DrawFrame, (s32, s32, s32))(
                0x48, 0x98, (message_window.style & 0xFF00) | 0x40);

        return message_window.state;
    }

    switch ((u8)message_window.style) {
    case 0:
    case 0x10:
        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
            if (message_window.entry != message_window.entry_count) {
                message_window.entry = message_window.entry_count;
            } else {
                message_window.entry_count = 0;
                message_window.entry = 0;
                message_window.state = (message_window.style & 0x10) ? 2 : 3;
            }
        }

        break;
    case 1:
    case 0x11:
        if (message_window.entry != message_window.entry_count) {
            message_window.frames = 0;
        } else {
            if (message_window.hold_frames < message_window.frames + 0x10 &&
                    message_window.fade_state == 1) {
                message_window.fade_state = 2;
            }

            if (message_window.hold_frames < message_window.frames++) {
                message_window.entry_count = 0;
                message_window.frames = 0;
                message_window.entry = 0;
                message_window.state = (message_window.style & 0x10) ? 2 : 3;
            }
        }

        break;
    }

    if (message_window.fade_state == 1) {
        message_window.alpha += 8;
        if (message_window.alpha >= 0x80) {
            message_window.alpha = 0x80;
        }
    }

    if (message_window.fade_state == 2) {
        message_window.alpha -= 8;
        if (message_window.alpha <= 0) {
            message_window.alpha = 0;
        }
    }

    cmd = message_window.entries[message_window.entry];
    kind = cmd >> 16;
    value = cmd & 0xFFFF;
    if (message_window.delay > 0) {
        message_window.delay--;
    } else if (message_window.wait == 0) {
        switch (kind) {
        case 0:
            if (D_0035B844 == 0) {
                message_window.entry++;
            }

            message_window.delay = message_window.speed;
            break;
        case 1:
        case 2:
        case 4:
        case 6:
            message_window.entry++;
            break;
        case 3:
            message_window.wait = value;
            break;
        case 5:
            message_window.speed = value;
            message_window.entry++;
            break;
        }

        if (message_window.entry >= message_window.entry_count) {
            message_window.entry = message_window.entry_count;
        }
    } else {
        message_window.wait = message_window.wait - 1;
        if (message_window.wait <= 0) {
            message_window.wait = 0;
            message_window.entry++;
        }
    }

    if (drawn == 0) {
        CALL_UNPROTOTYPED(s32, MessageWindow_DrawFrame, (s32, s32, s32))(
                0x48, 0x98, (message_window.style & 0xFF00) | 0x40);
    }

    MessageWindow_DrawText(message_window.style);

    return message_window.state;
}
