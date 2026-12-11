/*
 * func_0017AB90 (0x17AB90): near (one saved register).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
static inline void func_00108A18Inline(s32 *color, s32 (*coords)[4], u32 prim) {
    GifCursor *cursor;
    GifQword *q;
    s32 i;
    s32 qwc;

    cursor = &SPR_DRAW_AREA->cursor;
    SPR_DRAW_AREA->gif_tag.words[0] = 0x8002;
    SPR_DRAW_AREA->cursor.qw = D_0035B920[D_0035B898];
    SPR_DRAW_AREA->gif_tag.words[1] = prim;
    SPR_DRAW_AREA->gif_tag.words[2] = 0x41;
    SPR_DRAW_AREA->gif_tag.words[3] = 0;
    *cursor->qw++ = SPR_DRAW_AREA->gif_tag;
    for (i = 0; i < 2; i++) {
        q = cursor->qw;
        cursor->qw = q + 2;
        q[1].words[0] = coords[i][0];
        q[1].words[1] = coords[i][1];
        q[1].words[2] = coords[i][2];
        q[1].words[3] = coords[i][3];
        q[0].words[0] = color[0];
        q[0].words[1] = color[1];
        q[0].words[2] = color[2];
        q[0].words[3] = color[3];
    }
    qwc = (q + 2) - D_0035B920[D_0035B898];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)D_0035B920[D_0035B898], qwc);
        D_0035B898 = D_0035B898 == 0;
    }
}

void func_0017AB90(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 color[4];
    s32 coords[2][4];

    func_00110748(2, 0, 0, 1, 0, 0);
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
    func_00108A18Inline(color, coords, 0x20234000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
