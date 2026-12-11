#include "common.h"
#include "include_asm.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

INCLUDE_ASM(func_00108518);
INCLUDE_ASM(func_00108798);
INCLUDE_ASM(func_00108A18);
INCLUDE_ASM(func_00108B40);
INCLUDE_ASM(func_00108E00);
INCLUDE_ASM(func_00109090);

void GifPrim_DrawWorldLine(f32 *pos0, f32 *pos1, s32 *color0, s32 *color1, s32 depth_bias) {
    s32 screen[2][4];
    GifCursor *cursor;
    GifQword *q;
    s32 *v;
    s32 i;
    s32 qwc;

    SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
    Vu0_LoadMatrix(world_view_matrix);
    Vu0_ProjectToScreen(screen[0], pos0);
    Vu0_ProjectToScreen(screen[1], pos1);
    cursor = &SPR_GIF_AREA->cursor;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->prim_tag.words[1] = 0x2000C000;
    SPR_GIF_AREA->prim_tag.words[2] = 0x41;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    if (depth_bias == -1) {
        depth_bias = 400000;
    }

    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 2; i++) {
        v = screen[i];
        q = cursor->qw;
        q[1].words[0] = v[0];
        q[1].words[1] = v[1];
        q[1].words[2] = v[2] + depth_bias;
        q[1].words[3] = v[3];
        if (i == 0) {
            q[0].words[0] = color0[0];
            q[0].words[1] = color0[1];
            q[0].words[2] = color0[2];
            q[0].words[3] = color0[3];
        } else {
            q[0].words[0] = color1[0];
            q[0].words[1] = color1[1];
            q[0].words[2] = color1[2];
            q[0].words[3] = color1[3];
        }

        cursor->qw += 2;
    }

    qwc = cursor->qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

INCLUDE_ASM(func_00109398);
