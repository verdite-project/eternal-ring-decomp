/*
 * func_00167410 (0x167410): near 31 of 171.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_00167410(s32 count, s32 pos_x, s32 pos_y, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;
    s32 x;
    f32 u;
    s32 cell = 8;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
    func_00166410(0x3B, 0, 0);
    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = alpha;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 0x100) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    func_00178700(rgba, pos, 0x4007880561312640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    func_00166410(0x3A, 0, 0);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = alpha;
    for (i = 0; i < count + 1; i++) {
        u = i * 0.0625f;
        tex_uv[0] = u;
        tex_uv[1] = 0.0f;
        tex_uv[2] = u + 0.06249f;
        tex_uv[3] = 0.999f;
        x = i * 8 + GS_SCREEN_ORIGIN_X + 0x1A;
        pos[0][0] = (pos_x + x) * 16;
        pos[1][0] = (pos_x + cell + x) * 16;
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 4) * 16;
        pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
        func_00178700(rgba, pos, 0x400788051D30A640ULL, tex_uv, 0x302B4000, 1);
        GS_WAIT_TRANSFER_IDLE();
    }
}
