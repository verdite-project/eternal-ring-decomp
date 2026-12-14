/*
 * func_0017AA60 (0x17AA60): near 40.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game/core.h"
#include "game/gfx.h"

void func_0017AA60(s32 (*colors)[4], s32 (*coords)[4], u32 prim) {
    SprGifArea *area;
    GifCursor *cursor;
    GifQword *q;
    s32 i;
    s32 qwc;

    area = SPR_GIF_AREA;
    area->prim_tag.words[0] = 0x8003;
    area->cursor.qw = gif_packet_bufs[gif_packet_index];
    area->prim_tag.words[1] = prim;
    area->prim_tag.words[2] = 0x41;
    area->prim_tag.words[3] = 0;
    cursor = &SPR_GIF_AREA->cursor;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 3; i++) {
        q = SPR_GIF_AREA->cursor.qw;
        SPR_GIF_AREA->cursor.qw = q + 2;
        q[1].words[0] = coords[i][0];
        q[1].words[1] = coords[i][1];
        q[1].words[2] = coords[i][2];
        q[1].words[3] = coords[i][3];
        q[0].words[0] = colors[i][0];
        q[0].words[1] = colors[i][1];
        q[0].words[2] = colors[i][2];
        q[0].words[3] = colors[i][3];
    }

    qwc = SPR_GIF_AREA->cursor.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, s32))((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}
