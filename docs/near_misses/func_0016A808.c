/*
 * func_0016A808 (0x16A808): near 129 of 222.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_0016A808.headers.diff.
 */
void func_0016A808(s32 pos_x, s32 pos_y, s32 width, s32 compare) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    char text[16];
    s32 i;
    s32 tex_offset;
    s32 row_y;

    func_00167B20(pos_x, pos_y, width, 60, 0x80);
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 7; i++) {
        tex_offset = (i == 1) ? 3 : i;
        if (i == 3) {
            tex_offset = 1;
        }
        func_00166410(tex_offset + 0xB, 0, 0);
        pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 20) * 16;
        pos[0][1] = (pos_y + (i * 11 + GS_SCREEN_ORIGIN_Y + 8)) * 16;
        pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 36) * 16;
        pos[1][1] = (pos_y + 8 + (i * 11 + GS_SCREEN_ORIGIN_Y + 8)) * 16;
        func_00178700(rgba, pos, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
        GS_WAIT_TRANSFER_IDLE();
        sprintf(text, "~%s", element_stat_names[i]);
        row_y = pos_y + (i * 11 + 8);
        func_001689C0(pos_x + 42, row_y, text, 0, 0x100);
        sprintf(text, "~%3d", game_work_state.unk_20[i]);
        func_001689C0(pos_x + 124, row_y, text, 1, 0x100);
        if (compare == 1) {
            if (game_work_state.unk_20[i] < ring_menu_buffer->unk_00[i]) {
                func_001689C0(pos_x + 171, row_y, "r", 0, 0x100);
                sprintf(text, "~%3d", ring_menu_buffer->unk_00[i]);
                func_001689C0(pos_x + 192, row_y, text, 5, 0x100);
            }
            if (ring_menu_buffer->unk_00[i] < game_work_state.unk_20[i]) {
                func_001689C0(pos_x + 171, row_y, "r", 0, 0x100);
                sprintf(text, "~%3d", ring_menu_buffer->unk_00[i]);
                func_001689C0(pos_x + 192, row_y, text, 6, 0x100);
            }
        }
    }
}
