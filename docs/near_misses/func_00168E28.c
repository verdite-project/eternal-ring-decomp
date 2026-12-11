/*
 * func_00168E28 (0x168E28): near 10 of 126.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_00168E28(s32 pos_x, s32 pos_y, s32 alpha_left, s32 alpha_right) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;
    s32 alpha;
    s32 x;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
    func_00166410(5, 0, 0);
    for (i = 0; i < 2; i++) {
        alpha = (i == 0) ? alpha_left : alpha_right;
        rgba[3] = 0x80;
        tex_uv[0] = 0.0f;
        rgba[2] = alpha;
        rgba[1] = alpha;
        rgba[0] = alpha;
        tex_uv[1] = (i == 1) ? 0.0f : 0.5f;
        tex_uv[2] = 1.0f;
        tex_uv[3] = (i == 1) ? 0.499f : 0.999f;
        x = i * 0x60 + GS_SCREEN_ORIGIN_X;
        pos[0][0] = (pos_x + x) * 16;
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (pos_x + 0x40 + x) * 16;
        pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
        func_00178700(rgba, pos, 0x4007880599306640ULL, tex_uv, 0x302B4000, 1);
        GS_WAIT_TRANSFER_IDLE();
    }
}
