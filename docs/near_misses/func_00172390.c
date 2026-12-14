/*
 * func_00172390 (0x172390): near 14 of 272.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_00172390(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x80];
    s32 i;
    s32 k;
    s32 owned;
    s32 result;
    s32 mode;
    s8 id;
    RingMenuBuffer *buf;

    (void)unused;
    func_00166CD0();
    if (ring_menu_work.equip_slots[5] == 0) {
        ListMenu_Open(0xA, 0);
        ring_menu_work.equip_slots[5] = 1;
    }
    if (ring_menu_work.equip_slots[0] == 0) {
        ring_menu_work.equip_slots[7] = 0;
        ring_menu_work.equip_slots[0] = 1;
        item_act_a_set_cursor_target(0x10, 0x68, 0xC);
        for (k = 0; k < 8; k++) {
            ring_menu_buffer->elem_power[k] = game_work_state.elem_power[k];
        }
        sound_w49_a_build_ring_list(1);
        owned = 0;
        for (k = 0; k < 16; k++) {
            if (ring_icon_flags[k] != 0) {
                owned++;
            }
        }
        buf = ring_menu_buffer;
        buf->name_list.item_count = ring_menu_entry_count + 1;
        buf->name_list.selected = (player_render_work.accessory_id == 0) ? (owned != 0) : 0;
        buf->name_list.flags = 0x2B;
        buf->name_list.prev_selected = 999;
        buf->name_list.pos_x = 0x18;
        buf->name_list.pos_y = 0x60;
        buf->name_list.width = 0xF8;
        buf->name_list.height = 0x46;
        buf->name_list.page_rows = 6;
        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->name_list.names[i + 1], ring_info_table[(s8)ring_menu_list_entries[i].slot_id].name);
        }
        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.icon_ids[i + 1] = ring_menu_list_entries[i].quantity;
        }
        item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
    }
    ring_menu_work.step++;
    func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xE0, 0xA, "Weapons equipped");
    StatusPanel_DrawElementPowers(0x168, 0x1A, 0xC0, ring_menu_work.equip_slots[0]);
    mode = ring_menu_work.equip_slots[0];
    if (mode == 1) {
        ListMenu_Update(0xA, -1);
        item_w28_i_draw_item_preview(3, ring_menu_work.equip_slots[7], 0x18, 0x38);
        result = func_0016CAC0(&ring_menu_buffer->name_list);
        if (result == 1) {
            ring_load_category_desc(3, ring_menu_work.equip_slots[7] = (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected - 1].slot_id);
        }
        if (result == 9) {
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            item_act_a_set_cursor_target(-0x80, ring_menu_work.page_index * 16 + 0x70, 8);
            return;
        }
        if (result == 4) {
            id = ring_menu_list_entries[ring_menu_buffer->name_list.selected - 1].slot_id;
            player_render_work.accessory_id = id;
            if (id == 0) {
                ring_format_accessory_name();
                Player_UpdateElemPower();
                ring_menu_work.equip_slots[0] = 0;
                ring_menu_work.step = 0;
            } else {
                ring_menu_work.equip_slots[6] = id + 0x320;
                ring_menu_work.equip_slots[0] = 2;
            }
            return;
        }
    }
    if (ring_menu_work.equip_slots[0] == 2) {
        McSave_DrawAccessIcon(0x230, 0xB2, 0);
        item_w28_i_draw_item_preview(3, ring_menu_work.equip_slots[7], 0x18, 0x38);
        if (D_001F6BB4[0] == 0) {
            CdArchive_ReadEntry(ring_menu_work.equip_slots[6], D_0035B864, 1, 0);
            ring_menu_work.equip_slots[0] = 3;
        }
    } else if (ring_menu_work.equip_slots[0] == 3) {
        ListMenu_Update(0xA, -1);
        item_w28_i_draw_item_preview(3, ring_menu_work.equip_slots[7], 0x18, 0x38);
        McSave_DrawAccessIcon(0x230, 0xB2, 0);
        if (D_001F6BBC[0] == ring_menu_work.equip_slots[6] + 1) {
            item_w29_c_init_stage_model(&D_00204360, D_0035B864, player_render_work.accessory_id);
            ring_format_accessory_name();
            Player_UpdateElemPower();
            ring_menu_work.equip_slots[0] = 0;
            ring_menu_work.step = 0;
        }
    }
}
