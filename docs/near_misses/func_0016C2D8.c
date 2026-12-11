/*
 * func_0016C2D8 (0x16C2D8): near 28 of 289.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_0016C2D8(s32 kind, s32 id, s32 pos_x, s32 pos_y, s32 mode) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    char text[0x50];
    char digits[16][4] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " " };
    s32 tex_id;
    s32 cost;
    s32 level;
    s32 tens;
    s32 ones;
    s32 text_x;

    if (mode == 1) {
        func_00167B20(pos_x, pos_y, 192, 48, 0x80);
    }

    if (id == 0) {
        return;
    }

    if (kind == 0) {
        tex_id = id + 1100;
    }
    if (kind == 1) {
        tex_id = id + 100;
    }
    if (kind == 2) {
        tex_id = id + 1000;
    }
    if (kind == 3) {
        tex_id = id + 900;
    }
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    if (kind == 1 && id == 127) {
        tex_id = 100;
    }

    if (item_act_g_poll_cd_read() == tex_id) {
        func_00110748(0, 1, 0, 1, 0, 1);
        rgba[1] = 0x80;
        pos[1][2] = 0;
        pos[0][2] = 0;
        rgba[0] = 0x80;
        rgba[2] = 0x80;
        pos[0][3] = 0;
        pos[1][3] = 0;
        rgba[3] = 0x80;
        ring_upload_64x64_texture(0, ring_menu_buffer->desc_buf);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        pos[0][0] = (pos_x + 8 + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = (pos_y + 4 + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (pos_x + 72 + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = (pos_y + 36 + GS_SCREEN_ORIGIN_Y) * 16;
        func_00178700(rgba, pos, 0x4007880598006640ULL, tex_uv, 0x302B4000, 1);
        GS_WAIT_TRANSFER_IDLE();
    }

    switch (kind) {
    case 0:
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 16, item_info_table[id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 11, pos_y + 40, item_info_table[id].desc, 0x555);
        break;
    case 1:
        text_x = pos_x + 80;
        item_act_h_draw_text_fmt_c(text_x, pos_y + 16, spell_entry_table[id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 11, pos_y + 40, spell_entry_table[id].desc, 0x555);
        if (mode != 0xFF) {
            cost = spell_entry_table[id].mp_cost;
            if (cost < 100) {
                tens = cost / 10;
                kind = cost % 10;
                if (spell_entry_table[id].unk_06 != 0) {
                    break;
                }
                if (tens == 0) {
                    tens = 10;
                }
                sprintf(text, "_665MP Used: %s%s", digits[tens], digits[kind]);
            } else {
                sprintf(text, "_665MP Used: --");
            }
            item_act_h_draw_text_fmt_b(text_x, pos_y + 64, text);
        }
        break;
    case 2:
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 16, magic_info_table[id].name, 0x774);
        kind = (s8)magic_info_table[id].unk_01;
        if (kind < 0) {
            kind = 0;
        }
        sprintf(text, "_665Level: %s", digits[kind]);
        item_act_h_draw_text_fmt_b(pos_x + 80, pos_y + 64, text);
        break;
    case 3:
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 16, ring_info_table[id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 11, pos_y + 40, ring_info_table[id].desc, 0x555);
        break;
    }
}
