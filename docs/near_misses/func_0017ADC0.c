/*
 * func_0017ADC0 (0x17ADC0): near 68.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "sdk/eeregs.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/ui.h"

static inline void func_00108A18Inline(s32 *color, SpriteVertex *verts, u32 prim) {
    GifCursor *cursor;
    GifQword *q;
    GifQword *end;
    s32 i;
    s32 qwc;

    cursor = &SPR_GIF_AREA->cursor;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x41;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 2; i++) {
        q = cursor->qw;
        end = q + 2;
        q[1].words[0] = verts[i].pos_x;
        cursor->qw = end;
        q[1].words[1] = verts[i].pos_y;
        q[1].words[2] = verts[i].pos_z;
        q[1].words[3] = verts[i].pad;
        q[0].words[0] = color[0];
        q[0].words[1] = color[1];
        q[0].words[2] = color[2];
        q[0].words[3] = color[3];
    }
    qwc = end - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, s32))((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void func_0017ADC0(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 color, s32 alpha) {
    s32 rgba[4];
    SpriteVertex verts[2];

    GsState_SetAlpha(0, 1, 0, 1, 0, 0);
    width += GS_SCREEN_ORIGIN_X;
    height += GS_SCREEN_ORIGIN_Y;
    verts[1].pos_x = (pos_x + width) * 16;
    verts[1].pos_y = (pos_y + height) * 16;
    rgba[0] = (color >> 16) & 0xFF;
    rgba[1] = (color & 0xFF00) >> 8;
    rgba[2] = color & 0xFF;
    rgba[3] = alpha;
    verts[0].pos_x = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    verts[0].pos_y = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    verts[1].pad = 0;
    verts[1].pos_z = 0;
    verts[0].pad = 0;
    verts[0].pos_z = 0;
    func_00108A18Inline(rgba, verts, 0x20234000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
