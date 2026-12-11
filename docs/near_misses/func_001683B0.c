/*
 * func_001683B0 (0x1683B0): near 53 of 190.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_001683B0(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 highlight) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
    rgba[2] = alpha;
    rgba[1] = alpha;
    rgba[0] = alpha;
    rgba[3] = 0x80;
    func_00166410(highlight ? 4 : 6, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.3749f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    tex_uv[0] = 0.375f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.6249f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48 + width) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    tex_uv[0] = 0.625f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48 + width) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48 + width + 48) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}
