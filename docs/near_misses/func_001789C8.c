/*
 * func_001789C8 (0x1789C8): near 9 of 166.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_001789C8(s32 pos_x, s32 pos_y, s32 height) {
    s32 rgba[4];
    s32 pos[2][4];
    f32 tex_uv[4];
    f32 v_top;
    f32 v_bottom;
    s32 top;
    s32 bottom;
    s32 left_end;
    s32 mid_end;

    if (!(height & 0x100)) {
        v_bottom = height;
        v_bottom = v_bottom * 0.9999f * 0.015625f;
        v_top = 0.001f;
        func_00110748(0, 1, 0, 1, 0, 1);
        top = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
        bottom = (pos_y + height + GS_SCREEN_ORIGIN_Y) * 16;
        left_end = (pos_x + GS_SCREEN_ORIGIN_X + 64) * 16;
        rgba[3] = rgba[2] = rgba[1] = rgba[0] = 0x70;
        tex_uv[0] = 0.01f;
        tex_uv[2] = 0.499f;
        pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
        tex_uv[1] = v_top;
        tex_uv[3] = v_bottom;
        pos[0][1] = top;
        pos[0][2] = 0x124F7F0;
        pos[0][3] = 0;
        pos[1][0] = left_end;
        pos[1][1] = bottom;
        pos[1][2] = 0x124F7F0;
        pos[1][3] = 0;
        func_00178700(rgba, pos, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
        mid_end = (pos_x + GS_SCREEN_ORIGIN_X + 464) * 16;
        tex_uv[0] = 0.5f;
        tex_uv[2] = 0.749f;
        pos[0][0] = left_end;
        tex_uv[1] = v_top;
        tex_uv[3] = v_bottom;
        pos[0][1] = top;
        pos[0][2] = 0x124F7F0;
        pos[0][3] = 0;
        pos[1][0] = mid_end;
        pos[1][1] = bottom;
        pos[1][2] = 0x124F7F0;
        pos[1][3] = 0;
        func_00178700(rgba, pos, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
        tex_uv[0] = 0.75f;
        tex_uv[1] = v_top;
        tex_uv[2] = 0.99f;
        tex_uv[3] = v_bottom;
        pos[0][0] = mid_end;
        pos[0][1] = top;
        pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 496) * 16;
        pos[1][1] = bottom;
        pos[0][2] = 0x124F7F0;
        pos[1][2] = 0x124F7F0;
        pos[0][3] = 0;
        pos[1][3] = 0;
        func_00178700(rgba, pos, 0x4007F805DD30B940ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
