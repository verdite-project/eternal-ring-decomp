/*
 * func_00166CD0 (0x166CD0): near 55 of 308.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_00166CD0(void) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x30;
    func_00166410(0, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    pos[0][0] = (0 + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (0 + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (128 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (64 + GS_SCREEN_ORIGIN_Y) * 16;
    func_00178700(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    pos[0][0] = (640 + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (0 + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (64 + GS_SCREEN_ORIGIN_Y) * 16;
    func_00178700(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    pos[0][0] = (640 + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (224 + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (160 + GS_SCREEN_ORIGIN_Y) * 16;
    func_00178700(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    pos[0][0] = (0 + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (224 + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (128 + GS_SCREEN_ORIGIN_X) * 16;
    pos[1][1] = (160 + GS_SCREEN_ORIGIN_Y) * 16;
    func_00178700(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    func_00166410(1, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        pos[0][0] = (128 + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = ((i == 0 ? 8 : 216) + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = ((i == 0 ? 24 : 200) + GS_SCREEN_ORIGIN_Y) * 16;
        func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        GS_WAIT_TRANSFER_IDLE();
    }
    func_00166410(2, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 2; i++) {
        pos[0][0] = ((i == 0 ? 8 : 632) + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = (64 + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = ((i == 0 ? 39 : 600) + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = (160 + GS_SCREEN_ORIGIN_Y) * 16;
        func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        GS_WAIT_TRANSFER_IDLE();
    }
}
