/*
 * func_0017AB90 (0x17AB90): near 82.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "sdk/eeregs.h"
#include "game/core.h"
#include "game/gfx.h"

static inline void func_00108A18Inline(SprGifArea *area, s32 *color, s32 (*coords)[4], u32 prim) {
    GifCursor *cursor;
    GifQword *end;
    GifQword *q;
    s32 i;
    s32 qwc;

    area->cursor.qw = gif_packet_bufs[gif_packet_index];
    area->prim_tag.words[0] = 0x8002;
    area->prim_tag.words[1] = prim;
    area->prim_tag.words[2] = 0x41;
    area->prim_tag.words[3] = 0;
    cursor = &area->cursor;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 2; i++) {
        q = SPR_GIF_AREA->cursor.qw;
        end = q + 2;
        SPR_GIF_AREA->cursor.qw = end;
        q[1].words[0] = coords[i][0];
        q[1].words[1] = coords[i][1];
        q[1].words[2] = coords[i][2];
        q[1].words[3] = coords[i][3];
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

void func_0017AB90(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 color[4];
    s32 coords[2][4];
    SprGifArea *area;

    GsState_SetAlpha(2, 0, 0, 1, 0, 0);
    area = SPR_GIF_AREA;
    color[0] = 0x40;
    color[3] = alpha;
    coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    coords[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    coords[1][0] = (pos_x + width + GS_SCREEN_ORIGIN_X) * 16;
    coords[1][1] = (pos_y + height + GS_SCREEN_ORIGIN_Y) * 16;
    coords[0][2] = 0x124F7F;
    color[2] = 0x40;
    color[1] = 0x40;
    coords[1][2] = 0x124F7F;
    coords[1][3] = 0;
    coords[0][3] = 0;
    func_00108A18Inline(area, color, coords, 0x20234000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
