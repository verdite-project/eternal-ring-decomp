/*
 * func_0016D7A8 (0x16D7A8): exact, blocked by rule.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_0016D7A8(s32 frame, s32 pos_x, s32 pos_y, s32 value) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 fill_u;
    s32 fill_width;
    s32 *y_ref;

    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    fill_u = (f32)value * 0.999f * 0.03125f;
    fill_width = value * 208 / 32;
    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    coords[1][2] = 0;
    func_00166410(0x26, 0, 0);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = fill_u;
    tex_uv[3] = 0.999f;
    coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    coords[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 5) * 16;
    coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48 + fill_width) * 16;
    coords[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 11) * 16;
    func_00178700(rgba, coords, 0x4007880521306640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    y_ref = &pos_y;
    func_00166410(0x25, 0, 0);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    if (frame == 0) {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.499f;
    }

    if (frame == 1) {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.501f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
    }

    coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    coords[0][1] = (*y_ref + GS_SCREEN_ORIGIN_Y) * 16;
    coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 256) * 16;
    coords[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, coords, 0x40078805A1306640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
