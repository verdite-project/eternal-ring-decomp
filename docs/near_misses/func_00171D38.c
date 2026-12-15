void func_00171D38(void) {
    s32 sel;
    s32 result;
    s32 slot;
    s32 i;
    s32 k;
    s32 mode;
    s8 id;
    RingMenuBuffer *buf;

    Menu_DrawScreenBorder();
    sel = ring_menu_work.equip_menu_sel;
    if (ring_menu_work.step == 0) {
        ListMenu_Open(sel + 2, 0);
    }
    ring_menu_work.step++;
    MenuBar_DrawShaded(0x90, 8, 0x80, 0x100, 1);
    if (sel == 0) {
        StatusPanel_DrawElementPowers(0x168, 0x1A, 0xC0, ring_menu_work.equip_slots[0]);
        Hud_DrawText(0xC2, 0xA, "(L) Mag Ring equipped");
        effect_emit_a_noop(0x50, 0x20, 0);
    }
    if (sel == 1) {
        StatusPanel_DrawElementPowers(0x28, 0x1A, 0xC0, ring_menu_work.equip_slots[0]);
        Hud_DrawText(0xBC, 0xA, "(R) Attr Ring equipped");
        effect_emit_a_noop(0x174, 0x20, 1);
    }
    if (ring_menu_work.equip_slots[0] == 0) {
        result = ListMenu_Update(sel + 2, 0);
        if (result == 0) {
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            item_act_a_set_cursor_target(-0x80, ring_menu_work.page_index * 16 + 0x70, 8);
        } else if (result & 0x100) {
            ring_menu_work.equip_slots[0] = 1;
            ring_menu_work.equip_slots[1] = result & 0xFF;
            ring_menu_work.equip_slots[7] = 0;
            item_act_a_set_cursor_target(sel == 0 ? 0x10 : 0x120, 0x68, 0xC);
            for (k = 0; k < 8; k++) {
                ring_menu_buffer->elem_power[k] = game_work_state.elem_power[k];
            }
            RingMenu_BuildCategoryList(ring_menu_work.equip_menu_sel, 1);
            buf = ring_menu_buffer;
            buf->name_list.item_count = ring_menu_entry_count + 1;
            buf->name_list.selected =
                    game_work_state.equipped_rings[(result & 0xFF) + sel * 5] == 0 && ring_menu_entry_count != 0;
            buf->name_list.prev_selected = 999;
            buf->name_list.pos_x = sel == 0 ? 0x18 : 0x138;
            ring_menu_buffer->name_list.pos_y = 0x60;
            ring_menu_buffer->name_list.width = 0xF8;
            ring_menu_buffer->name_list.height = 0x46;
            ring_menu_buffer->name_list.page_rows = 6;
            ring_menu_buffer->name_list.flags = 3;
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
        ListMenu_Update(sel + 2, -1);
        item_w28_i_draw_item_preview(1, ring_menu_work.equip_slots[7], sel == 0 ? 0x18 : 0x130, 0x38);
        result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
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
                ring_menu_work.equip_slots[6] = spell_entry_table[id].spell_idx + 0x5DC;
                ring_menu_work.equip_slots[0] = result;
                return;
            }
            game_work_state.equipped_ring_count = 0;
            for (k = 0; k < 5; k++) {
                /* Retail tests the old list index instead of the loop counter. */
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.equipped_ring_count++;
                }
            }
            for (k = 0; k < 5; k++) {
                /* Retail tests the old list index instead of the loop counter. */
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.ring_slot = i;
                    break;
                }
            }
            RingMenu_FormatEquippedLabels();
            CALL_UNPROTOTYPED(s32, Player_UpdateElemPower, (void))();
            ring_menu_work.equip_slots[0] = 0;
            item_act_a_move_cursor_to_slot(sel + 2, ring_menu_work.equip_slots[1], 0xC);
            return;
        }
    }
    if (ring_menu_work.equip_slots[0] == 2) {
        ListMenu_Update(sel + 2, -1);
        McSave_DrawAccessIcon(0x18, 0xB8, 0);
        if (cd_archive_state.active_entry == 0) {
            CdArchive_ReadEntry(ring_menu_work.equip_slots[6], stage_asset_buf_a, 1, 0);
            ring_menu_work.equip_slots[0] = 3;
        }
    } else if (ring_menu_work.equip_slots[0] == 3) {
        ListMenu_Update(sel + 2, -1);
        item_w28_i_draw_item_preview(1, ring_menu_work.equip_slots[7], sel == 0 ? 0x18 : 0x130, 0x38);
        McSave_DrawAccessIcon(0x18, 0xB8, 0);
        if (cd_archive_state.last_completed == ring_menu_work.equip_slots[6] + 1) {
            CALL_UNPROTOTYPED(s32, Texture_CaptureTableToSlot, (void *, s32))(stage_asset_buf_a, ring_menu_work.equip_slots[1] + sel * 5);
            game_work_state.equipped_ring_count = 0;
            for (k = 0; k < 5; k++) {
                /* Retail tests the old list index instead of the loop counter. */
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.equipped_ring_count++;
                }
            }
            for (k = 0; k < 5; k++) {
                /* Retail tests the old list index instead of the loop counter. */
                if (game_work_state.equipped_rings[i] != 0) {
                    game_work_state.ring_slot = i;
                    break;
                }
            }
            RingMenu_FormatEquippedLabels();
            CALL_UNPROTOTYPED(s32, Player_UpdateElemPower, (void))();
            ring_menu_work.equip_slots[0] = 0;
            item_act_a_move_cursor_to_slot(sel + 2, ring_menu_work.equip_slots[1], 0xC);
        }
    }
}
