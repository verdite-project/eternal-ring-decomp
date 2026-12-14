/*
 * func_00171D38 (0x171D38): near 208 of 406.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_00171D38(void) {
    s32 sel;
    s32 result;
    s16 slot;
    s32 i;
    s32 k;
    s32 mode;
    s8 id;

    func_00166CD0();
    sel = ring_menu_work.equip_menu_sel;
    if (ring_menu_work.step == 0) {
        ListMenu_Open(sel + 2, 0);
    }
    ring_menu_work.step++;
    func_001683B0(0x90, 8, 0x80, 0x100, 1);
    if (sel == 0) {
        StatusPanel_DrawElementPowers(0x168, 0x1A, 0xC0, ring_menu_work.equip_slots[0]);
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xC2, 0xA, "(L) Mag Ring equipped");
        effect_emit_a_noop(0x50, 0x20, 0);
    }
    if (sel == 1) {
        StatusPanel_DrawElementPowers(0x28, 0x1A, 0xC0, ring_menu_work.equip_slots[0]);
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xBC, 0xA, "(R) Attr Ring equipped");
        effect_emit_a_noop(0x174, 0x20, 1);
    }
    if (ring_menu_work.equip_slots[0] == 0) {
        result = func_0016B6F0(sel + 2, 0);
        if (result == 0) {
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            item_act_a_set_cursor_target(-0x80, ring_menu_work.page_index * 16 + 0x70, 8);
        } else if (result & 0x100) {
            slot = result & 0xFF;
            ring_menu_work.equip_slots[0] = 1;
            ring_menu_work.equip_slots[7] = 0;
            ring_menu_work.equip_slots[1] = slot;
            item_act_a_set_cursor_target(sel == 0 ? 0x10 : 0x120, 0x68, 0xC);
            for (k = 0; k < 8; k++) {
                ring_menu_buffer->elem_power[k] = game_work_state.elem_power[k];
            }
            RingMenu_BuildCategoryList(ring_menu_work.equip_menu_sel, 1);
            ring_menu_buffer->name_list.item_count = ring_menu_entry_count + 1;
            ring_menu_buffer->name_list.selected =
                    game_work_state.equipped_rings[sel * 5 + slot] == 0 ? ring_menu_entry_count != 0 : 0;
            ring_menu_buffer->name_list.prev_selected = 999;
            ring_menu_buffer->name_list.pos_x = sel == 0 ? 0x18 : 0x138;
            ring_menu_buffer->name_list.flags = 3;
            ring_menu_buffer->name_list.pos_y = 0x60;
            ring_menu_buffer->name_list.width = 0xF8;
            ring_menu_buffer->name_list.height = 0x46;
            ring_menu_buffer->name_list.page_rows = 6;
            for (i = 0; i < ring_menu_entry_count; i++) {
                strcpy(ring_menu_buffer->name_list.names[i + 1], spell_entry_table[(s8)ring_menu_list_entries[i].slot_id].name);
            }
            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->name_list.icon_ids[i + 1] = ring_menu_list_entries[i].quantity;
            }
            item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
        }
    }
    mode = ring_menu_work.equip_slots[0];
    if (mode == 1) {
        func_0016B6F0(sel + 2, -1);
        item_w28_i_draw_item_preview(1, ring_menu_work.equip_slots[7], sel != 0 ? 0x130 : 0x18, 0x38);
        result = func_0016CAC0(&ring_menu_buffer->name_list);
        if (result == mode) {
            ring_load_category_desc(1, ring_menu_work.equip_slots[7] = (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected - 1].slot_id);
        }
        if (result == 9) {
            item_act_a_move_cursor_to_slot(sel + 2, ring_menu_work.equip_slots[1], 0xC);
            ring_menu_work.equip_slots[0] = 0;
        }
        if (result == 2) {
            game_work_state.ring_charge = 0;
            slot = ring_menu_work.equip_slots[1] + sel * 5;
            id = ring_menu_list_entries[ring_menu_buffer->name_list.selected - 1].slot_id;
            game_work_state.equipped_rings[slot] = id;
            if (slot < 5 && spell_entry_table[id].load_flag > 0) {
                ring_menu_work.equip_slots[0] = result;
                ring_menu_work.equip_slots[6] = spell_entry_table[id].spell_idx + 0x5DC;
                return;
            }
            game_work_state.equipped_ring_count = 0;
            for (k = 0; k < 5; k++) {
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.equipped_ring_count++;
                }
            }
            for (k = 0; k < 5; k++) {
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.ring_slot = i;
                    break;
                }
            }
            RingMenu_FormatEquippedLabels();
            Player_UpdateElemPower();
            ring_menu_work.equip_slots[0] = 0;
            item_act_a_move_cursor_to_slot(sel + 2, ring_menu_work.equip_slots[1], 0xC);
            return;
        }
    }
    if (ring_menu_work.equip_slots[0] == 2) {
        func_0016B6F0(sel + 2, -1);
        McSave_DrawAccessIcon(0x18, 0xB8, 0);
        if (D_001F6BB4[0] == 0) {
            CdArchive_ReadEntry(ring_menu_work.equip_slots[6], stage_asset_buf_a, 1, 0);
            ring_menu_work.equip_slots[0] = 3;
        }
    } else if (ring_menu_work.equip_slots[0] == 3) {
        func_0016B6F0(sel + 2, -1);
        item_w28_i_draw_item_preview(1, ring_menu_work.equip_slots[7], sel != 0 ? 0x130 : 0x18, 0x38);
        McSave_DrawAccessIcon(0x18, 0xB8, 0);
        if (D_001F6BBC[0] == ring_menu_work.equip_slots[6] + 1) {
            func_001122E8(stage_asset_buf_a, ring_menu_work.equip_slots[1] + sel * 5);
            game_work_state.equipped_ring_count = 0;
            for (k = 0; k < 5; k++) {
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.equipped_ring_count++;
                }
            }
            for (k = 0; k < 5; k++) {
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.ring_slot = i;
                    break;
                }
            }
            RingMenu_FormatEquippedLabels();
            Player_UpdateElemPower();
            ring_menu_work.equip_slots[0] = 0;
            item_act_a_move_cursor_to_slot(sel + 2, ring_menu_work.equip_slots[1], 0xC);
        }
    }
}
