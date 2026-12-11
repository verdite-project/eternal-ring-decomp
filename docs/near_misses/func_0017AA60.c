/*
 * func_0017AA60 (0x17AA60): near 46 of 76.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_0017AA60.headers.diff.
 */
void func_0017AA60(s32 (*colors)[4], s32 (*coords)[4], u32 prim) {
    GifQword *q;
    s32 i;
    s32 qwc;
    GifCursor *cursor = &SPR_DRAW_AREA->cursor;

    SPR_DRAW_AREA->gif_tag.words[0] = 0x8003;
    SPR_DRAW_AREA->cursor.qw = D_0035B920[D_0035B898];
    SPR_DRAW_AREA->gif_tag.words[1] = prim;
    SPR_DRAW_AREA->gif_tag.words[2] = 0x41;
    SPR_DRAW_AREA->gif_tag.words[3] = 0;
    *cursor->qw++ = SPR_DRAW_AREA->gif_tag;
    for (i = 0; i < 3; i++) {
        q = cursor->qw;
        cursor->qw = q + 2;
        q[1].words[0] = coords[i][0];
        q[1].words[1] = coords[i][1];
        q[1].words[2] = coords[i][2];
        q[1].words[3] = coords[i][3];
        q[0].words[0] = colors[i][0];
        q[0].words[1] = colors[i][1];
        q[0].words[2] = colors[i][2];
        q[0].words[3] = colors[i][3];
    }

    qwc = (q + 2) - D_0035B920[D_0035B898];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)D_0035B920[D_0035B898], qwc);
        D_0035B898 = D_0035B898 == 0;
    }
}
