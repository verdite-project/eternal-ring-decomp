/*
 * func_0016DA60 (0x16DA60): exact; waits on func_0016C2D8.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_0016DA60.headers.diff.
 */
void func_0016DA60(s32 ring_id, s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    char text[0x100];
    char digits[16][4] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " " };
    s32 i;
    s32 tens;
    s32 tier;
    s32 badge_x;
    s32 disc_ring_id;

    func_00167B20(pos_x + 16, pos_y + 28, 544, 142, 0x80);
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    disc_ring_id = ring_id == 127 ? 0 : ring_id;
    if (item_act_g_poll_cd_read() == disc_ring_id + 300) {
        for (i = 0; i < 4; i++) {
            ring_upload_256x64_texture(0, item_tex_state->magic_tex_buf + (i << 16));
            rgba[2] = 0x80;
            rgba[1] = 0x80;
            rgba[0] = 0x80;
            rgba[3] = 0x80;
            tex_uv[0] = 0.001f;
            tex_uv[1] = 0.001f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.999f;
            pos[0][0] = pos_x + 28 + GS_SCREEN_ORIGIN_X;
            pos[0][1] = pos_y + 36 + i * 32 + GS_SCREEN_ORIGIN_Y;
            pos[1][0] = pos_x + 284 + GS_SCREEN_ORIGIN_X;
            pos[1][1] = pos_y + 68 + i * 32 + GS_SCREEN_ORIGIN_Y;
            pos[0][0] *= 16;
            pos[0][1] *= 16;
            pos[1][0] *= 16;
            pos[1][1] *= 16;
            func_00178700(rgba, pos, 0x40078805A0012640ULL, tex_uv, 0x302B4000, 1);
            GS_WAIT_TRANSFER_IDLE();
        }
    }

    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 40, "Name: ");
    item_act_h_draw_text_fmt_a(pos_x + 384, pos_y + 38, spell_entry_table[ring_id].name);
    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 58, "Type: ");
    tier = item_act_a_get_item_tier(ring_id);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(pos_x + 384, pos_y + 56,
            D_00342BA0[tier]);
    if (spell_entry_table[ring_id].unk_06 == 0) {
        item_act_h_draw_text_fmt_b(pos_x + 400, pos_y + 68, "_377(MP used:  )");
        tens = spell_entry_table[ring_id].mp_cost / 10;
        if (tens == 0) {
            tens = 10;
        }
        sprintf(text, "_477%s", digits[tens]);
        item_act_h_draw_text_fmt_b(pos_x + 472, pos_y + 68, text);
        sprintf(text, "_477%s", digits[spell_entry_table[ring_id].mp_cost % 10]);
        item_act_h_draw_text_fmt_b(pos_x + 480, pos_y + 68, text);
    }

    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 84, "Main");
    item_act_h_draw_text_fmt_b(pos_x + 296, pos_y + 92, "Attrib.:");
    item_act_a_draw_category_icon(func_00166A60(ring_id), pos_x + 384, pos_y + 85);
    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 106, "Attrib.");
    item_act_h_draw_text_fmt_b(pos_x + 312, pos_y + 114, "Value:");
    for (i = 0; i < 4; i++) {
        badge_x = pos_x + 384 + i * 58;
        StatusPanel_DrawStatBadge(i, badge_x, pos_y + 106);
        sprintf(text, "~%3d", spell_entry_table[ring_id].elem_power[i]);
        func_001689C0(badge_x + 12, pos_y + 105, text, i + 8, 0x100);
    }

    for (i = 0; i < 3; i++) {
        badge_x = pos_x + 384 + i * 58;
        StatusPanel_DrawStatBadge(i + 4, badge_x, pos_y + 116);
        sprintf(text, "~%3d", spell_entry_table[ring_id].elem_power[i + 4]);
        func_001689C0(badge_x + 12, pos_y + 115, text, i + 12, 0x100);
    }

    sprintf(text, "_445%s", spell_entry_table[ring_id].desc);
    item_act_h_draw_text_fmt_a(pos_x + 112, pos_y + 167, text);
    effect_emit_a_draw_element_icon(0, 532, 180, 0x80, 0x80);
    item_act_h_draw_text_fmt_b(564, 183, "_777Back");
}
