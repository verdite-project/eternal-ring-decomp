/*
 * func_0017ADC0 (0x17ADC0): near 30 of 143 (registers as retail, schedule only).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "sdk/eeregs.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/ui.h"

void func_0017ADC0(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 color, s32 alpha) {
    s32 rgba[4];
    SpriteVertex verts[2];
    SprGifArea *area;
    GifCursor *cursor;
    GifQword *q;
    GifQword *end;
    SpriteVertex *vert;
    s32 i;
    s32 qwc;

    GsState_SetAlpha(0, 1, 0, 1, 0, 0);
    width += GS_SCREEN_ORIGIN_X;
    height += GS_SCREEN_ORIGIN_Y;
    rgba[0] = (color & 0xFF0000) >> 16;
    rgba[1] = (color & 0xFF00) >> 8;
    rgba[2] = color & 0xFF;
    rgba[3] = alpha;
    verts[0].pos_x = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    verts[0].pos_y = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    verts[1].pos_x = (pos_x + width) * 16;
    verts[1].pos_y = (pos_y + height) * 16;
    verts[1].pad = 0;
    verts[1].pos_z = 0;
    verts[0].pad = 0;
    verts[0].pos_z = 0;
    area = SPR_GIF_AREA;
    area->cursor.qw = gif_packet_bufs[gif_packet_index];
    area->prim_tag.words[0] = 0x8002;
    area->prim_tag.words[1] = 0x20234000;
    area->prim_tag.words[2] = 0x41;
    area->prim_tag.words[3] = 0;
    cursor = &SPR_GIF_AREA->cursor;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    vert = verts;
    for (i = 0; i < 2; i++) {
        q = area->cursor.qw;
        end = q + 2;
        q[1].words[0] = vert[i].pos_x;
        area->cursor.qw = end;
        q[1].words[1] = vert[i].pos_y;
        q[1].words[2] = vert[i].pos_z;
        q[1].words[3] = vert[i].pad;
        q[0].words[0] = rgba[0];
        q[0].words[1] = rgba[1];
        q[0].words[2] = rgba[2];
        q[0].words[3] = rgba[3];
    }
    qwc = end - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, s32))((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
