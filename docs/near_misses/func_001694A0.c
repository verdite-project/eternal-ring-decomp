/*
 * func_001694A0 (0x1694A0): near 502 of 535.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_001694A0(s32 pos_x, s32 pos_y) {
    char text[0x90];
    char elem_names[8][16] = {
        "_855Fire", "_763Earth", "_585Wind", "_478Water", "_882Light", "_527Dark", "_666Neutral", "",
    };
    s32 i;
    s32 k;
    s32 id;

    (void)elem_names;
    func_00167B20(pos_x + 0xC, pos_y + 0x18, 0x220, 0xC, 0x80);
    func_00167B20(pos_x + 0xC, pos_y + 0x45, 0x220, 0x64, 0x80);
    UiBorder_DrawHLine(pos_x + 0x14, pos_y + 0x2C, 0x210, 0x80);
    UiBorder_DrawHLine(pos_x + 0x14, pos_y + 0x52, 0x24E, 0x40);
    UiBorder_DrawHLine(pos_x + 0x14, pos_y + 0x5C, 0x24E, 0x40);
    UiBorder_DrawHLine(pos_x + 0x14, pos_y + 0x66, 0x24E, 0x40);
    UiBorder_DrawHLine(pos_x + 0x14, pos_y + 0xBA, 0x24E, 0x40);
    func_00177858(pos_x + 0x20, pos_y + 0x1E, "Cain Morgan");
    func_001689C0(pos_x + 0x120, pos_y + 0x22, "LEVEL", 2, 0x100);
    sprintf(text, "~%7d", game_work_state.level);
    func_001689C0(pos_x + 0x178, pos_y + 0x22, text, 0, 0x100);
    func_001689C0(pos_x + 0x20, pos_y + 0x2E, " H P", 2, 0x100);
    func_001689C0(pos_x + 0x20, pos_y + 0x37, " M P", 3, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_hp);
    func_001689C0(pos_x + 0x78, pos_y + 0x2E, text,
            (game_work_state.cur_hp < game_work_state.max_hp / 6) ? 5 : 1, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_hp);
    func_001689C0(pos_x + 0x9F, pos_y + 0x2E, text, 1, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_mp);
    func_001689C0(pos_x + 0x78, pos_y + 0x37, text,
            (game_work_state.cur_mp < game_work_state.max_mp / 6) ? 4 : 1, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_mp);
    func_001689C0(pos_x + 0x9F, pos_y + 0x37, text, 1, 0x100);
    func_001689C0(pos_x + 0x120, pos_y + 0x2E, " EXP", 4, 0x100);
    func_001689C0(pos_x + 0x120, pos_y + 0x37, "NEXT", 4, 0x100);
    sprintf(text, "~%7d", game_work_state.exp);
    func_001689C0(pos_x + 0x178, pos_y + 0x2E, text, 1, 0x100);
    if (game_work_state.level != 99) {
        sprintf(text, "~%7d", game_work_state.next_exp);
        func_001689C0(pos_x + 0x178, pos_y + 0x37, text, 1, 0x100);
    }
    for (i = 0; i < 7; i++) {
        StatusPanel_DrawStatBadge(i, pos_x + 0xFC + i * 0x38, pos_y + 0x49);
    }
    item_act_h_draw_text_fmt_b(pos_x + 0x40, pos_y + 0x53, "_488Basic Attrib.");
    for (i = 0; i < 7; i++) {
        sprintf(text, "~%3d", game_work_state.elem_levels[i]);
        func_001689C0(pos_x + 0xE0 + i * 0x38, pos_y + 0x53, text,
                StatusPanel_PickStatColor(game_work_state.elem_levels[i]), 0xF0);
    }
    if (player_render_work.accessory_id != 0) {
        item_act_h_draw_text_fmt_b(pos_x + 0x40, pos_y + 0x5D, ring_info_table[player_render_work.accessory_id].name);
        func_0016ACF0(pos_x + 0x26, pos_y + 0x5D, 3, 6, 0x80);
        for (i = 0; i < 7; i++) {
            sprintf(text, "~%3d", ring_info_table[player_render_work.accessory_id].elem_power[i]);
            func_001689C0(pos_x + 0xE0 + i * 0x38, pos_y + 0x5D, text,
                    StatusPanel_PickStatColor(ring_info_table[player_render_work.accessory_id].elem_power[i]), 0xF0);
        }
    } else {
        item_act_h_draw_text_fmt_b(pos_x + 0x40, pos_y + 0x5D, "NO EQUIP");
    }
    for (i = 0; i < 10; i++) {
        id = game_work_state.equipped_rings[i];
        if (id == 0) {
            item_act_h_draw_text_fmt_b(pos_x + 0x40, pos_y + i * 8 + 0x67, "NO EQUIP");
        } else {
            for (k = 0; k < 7; k++) {
                sprintf(text, "~%3d", spell_entry_table[id].elem_power[k]);
                func_001689C0(pos_x + 0xE0 + k * 0x38, pos_y + i * 8 + 0x67, text,
                        StatusPanel_PickStatColor(spell_entry_table[id].elem_power[k]), 0xF0);
            }
            item_act_h_draw_text_fmt_c(pos_x + 0x40, pos_y + i * 8 + 0x67, spell_entry_table[id].name, 0x666);
            func_0016ACF0(pos_x + 0x26, pos_y + i * 8 + 0x67, 1, func_00166A60(id), 0x80);
        }
    }
    item_act_h_draw_text_fmt_b(pos_x + 0x40, pos_y + 0xBC, "_885Overall Attrib.");
    for (i = 0; i < 7; i++) {
        sprintf(text, "~%3d", game_work_state.elem_power[i]);
        func_001689C0(pos_x + 0xE0 + i * 0x38, pos_y + 0xBC, text,
                StatusPanel_PickStatColor(game_work_state.elem_power[i]), 0x100);
    }
}
