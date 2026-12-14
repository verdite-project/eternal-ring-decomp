void func_00167B20(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 shade;
    s32 right;
    s32 right_in;
    s32 bottom;
    s32 bottom_in;
    s32 x;
    s32 y;
    s32 i;

    if (alpha >= 1000) {
        shade = alpha % 1000 * 3;
    } else {
        shade = alpha;
    }
    alpha %= 1000;
    UiPanel_DrawBackground(pos_x + 2, pos_y + 2, width + 60, height + 28, shade / 2);
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[0] = 0x80;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    right = width + GS_SCREEN_ORIGIN_X + 64;
    right_in = width + GS_SCREEN_ORIGIN_X + 32;
    bottom = height + GS_SCREEN_ORIGIN_Y + 32;
    bottom_in = height + GS_SCREEN_ORIGIN_Y + 16;
    rgba[3] = alpha;
    func_00166410(0x14, 0, 0);
    tex_uv[1] = 0.001f;
    tex_uv[3] = 0.999f;
    tex_uv[0] = 0.001f;
    tex_uv[2] = 0.999f;

    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    x = pos_x + right;
    pos[0][0] = x * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (x - 32) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    y = pos_y + bottom;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = y * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (y - 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    x = pos_x + right;
    y = pos_y + bottom;
    pos[0][0] = x * 16;
    pos[0][1] = y * 16;
    pos[1][0] = (x - 32) * 16;
    pos[1][1] = (y - 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    tex_uv[0] = 0.0f;
    tex_uv[3] = 1.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    y = pos_y + bottom;
    func_00166410(0x15, 0, 0);
    for (i = 0; i < 2; i++) {
        pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
        pos[0][1] = (i == 0) ? (pos_y + GS_SCREEN_ORIGIN_Y) * 16 : y * 16;
        pos[1][0] = (pos_x + right_in) * 16;
        pos[1][1] = (i == 0) ? (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16 : (y - 16) * 16;
        func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }

    x = pos_x + right;
    func_00166410(0x16, 0, 0);
    for (i = 0; i < 2; i++) {
        pos[0][0] = (i == 0) ? (pos_x + GS_SCREEN_ORIGIN_X) * 16 : x * 16;
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
        pos[1][0] = (i == 0) ? (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16 : (x - 32) * 16;
        pos[1][1] = (pos_y + bottom_in) * 16;
        func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
