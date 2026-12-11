/*
 * func_00108A18 (0x108A18): near 6 of 74.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_00108A18(s32 *color, SpriteVertex *verts, u32 prim) {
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
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}
