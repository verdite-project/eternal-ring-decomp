/*
 * func_0016EBF8 (0x16EBF8): near 734 of 990.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_0016EBF8(void) {
    s32 pos_x[6] = { 0x30, 0x10, 0x30, 0x160, 0x180, 0x160 };
    s32 pos_y[6] = { 0x4C, 0x6E, 0x90, 0x4C, 0x6E, 0x90 };
    s32 counts[2];
    char text[32];
    s32 blink;
    s32 tri;
    s32 i;
    s32 result;
    s32 sel;
    s32 alpha;
    s32 name_color;
    s32 tag_color;
    s32 side;
    s32 x;
    s32 magic_id;
    s8 id;
    s32 sfx;

    rand();
    blink = ring_menu_work.frame_count % 32;
    if (blink < 16) {
        tri = blink;
    } else {
        tri = 32 - blink;
    }
    blink = tri * 3 + 0x78;
    func_001683B0(0xC8, 0xA, 0x80, effect_config_menus[20].width, 0);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xE4, 0xC, effect_config_menus[20].labels[0]);
    func_00167B20(0x80, 0xB8, 0x140, 0, 0x50);
    if (item_tex_state->vars[0] == 0) {
        item_act_d_draw_page_tabs(0, 0);
        if (item_tex_state->vars[1] == 0) {
            RingMenu_BuildCategoryList(0, 0);
            ring_menu_buffer->name_list.flags = 4;
            ring_menu_buffer->name_list.icon_id = 1;
            ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
            ring_menu_buffer->name_list.prev_selected = 999;
            ring_menu_buffer->name_list.pos_x = 0x90;
            ring_menu_buffer->name_list.pos_y = 0x20;
            ring_menu_buffer->name_list.width = 0x120;
            ring_menu_buffer->name_list.height = 0x70;
            ring_menu_buffer->name_list.page_rows = 9;
            ring_menu_buffer->name_list.selected = 0;
            for (i = 0; i < ring_menu_entry_count; i++) {
                strcpy(ring_menu_buffer->name_list.names[i],
                        spell_entry_table[(s8)ring_menu_list_entries[i].slot_id].name);
            }

            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->name_list.icon_ids[i] = ring_menu_list_entries[i].quantity;
            }

            for (i = 0; i < ring_menu_entry_count; i++) {
                ring_menu_buffer->name_list.magic_ids[i] = ring_menu_list_entries[i].category;
            }

            item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
            item_tex_state->vars[1]++;
        }

        result = func_0016CAC0(&ring_menu_buffer->name_list);
        if (result == 2) {
            id = ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id;
            item_tex_state->upload_active = 1;
            item_tex_state->timer = id;
            ring_upload_64x64_texture(0x2740, item_tex_state->icon_tex_buf + ((id == 0x7F ? 0 : id) << 14));
            item_tex_state->vars[0] = 1;
            item_tex_state->vars[1] = 0;
        } else if (result == 9) {
            item_tex_state->state = 0;
            item_act_c_clear_ring_slots();
        }
    } else if (item_tex_state->vars[0] == 1) {
        for (i = 0; i < 6; i++) {
            MenuBar_DrawStyled((pos_x[i] - 0xF0) * item_tex_state->vars[1] / 16 + 0xF0,
                    (pos_y[i] - 0x60) * item_tex_state->vars[1] / 16 + 0x60, item_tex_state->vars[1] * 2, 0x60, i / 3);
        }

        item_tex_state->vars[1]++;
        if (item_tex_state->vars[1] >= 0x11) {
            item_tex_state->vars[1] = 0;
            item_tex_state->vars[0] = 2;
        }
    } else if (item_tex_state->vars[0] == 10) {
        for (i = 0; i < 6; i++) {
            if (i < 3) {
                x = pos_x[i] - item_tex_state->vars[1] * 16;
            } else {
                x = pos_x[i] + item_tex_state->vars[1] * 16;
            }

            MenuBar_DrawStyled(x, pos_y[i], 0x20, 0x60, i / 3);
        }

        item_tex_state->vars[1]++;
        if (item_tex_state->vars[1] >= 0x11) {
            item_tex_state->vars[1] = 0;
            item_tex_state->vars[0] = 0;
        }
    } else {
        counts[1] = counts[0] = 0;
        for (i = 0; i < 6; i++) {
            s32 cur = item_tex_state->unk_04;
            s32 state = item_tex_state->vars[0];

            alpha = 0x20;
            if (cur == i) {
                alpha = (state != 8) ? ((state != 9) ? blink : 0x60) : 0x20;
            }

            name_color = 0x444;
            if (cur == i) {
                name_color = (state == 8) ? 0x444 : 0x777;
            }

            tag_color = 0x441;
            if (cur == i) {
                tag_color = (state == 8) ? 0x441 : 0x772;
            }

            side = i / 3;
            MenuBar_DrawStyled(pos_x[i], pos_y[i], alpha, 0x90, side);
            magic_id = D_01ADE978[i]->magic_id;
            if (magic_id != 0) {
                item_act_h_draw_text_fmt_c(pos_x[i] + 0x1E, pos_y[i] + 3, magic_info_table[magic_id].name, name_color);
                sprintf(text, "_%03x%s", tag_color, D_00342E38[magic_info_table[magic_id].unk_01]);
                item_act_h_draw_text_fmt_b(pos_x[i] + 0xAC, pos_y[i] + 3, text);
                counts[side]++;
            }
        }

        if (item_tex_state->vars[0] == 2) {
            sel = item_tex_state->unk_04;
            item_act_d_draw_page_tabs(1, counts[0] != 0 && counts[1] != 0);
            if ((pad_buttons_held & 0x1000) && (pad_buttons_pressed & 0x1000)) {
                for (i = 0; i < 6; i++) {
                    if (D_01ADE978[i]->magic_id != 0) {
                        magic_level_table[D_01ADE978[i]->magic_id]++;
                        D_01ADE978[i]->magic_id = 0;
                    }
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
            } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
                item_tex_state->vars[0] = 8;
                item_tex_state->vars[1] = 0;
                return;
            } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
                item_tex_state->vars[0] = 3;
                item_tex_state->vars[1] = 0;
                return;
            } else if ((pad_buttons_held & 0x8000) && (pad_buttons_pressed & 0x8000)) {
                if (counts[0] != 0 && counts[1] != 0) {
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
                    item_tex_state->vars[0] = 9;
                    item_tex_state->vars[1] = 0;
                    return;
                }
            } else {
                switch (func_001765B0(0xC)) {
                case 0x20:
                case 0x80:
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
                    item_tex_state->unk_04 = (sel + 3) % 6;
                    break;
                case 0x40:
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
                    if (sel < 3) {
                        item_tex_state->unk_04++;
                        if (item_tex_state->unk_04 >= 3) {
                            item_tex_state->unk_04 = 0;
                        }
                    } else {
                        item_tex_state->unk_04++;
                        if (item_tex_state->unk_04 >= 6) {
                            item_tex_state->unk_04 = 3;
                        }
                    }

                    break;
                case 0x10:
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
                    if (sel < 3) {
                        item_tex_state->unk_04--;
                        if (item_tex_state->unk_04 < 0) {
                            item_tex_state->unk_04 = 2;
                        }
                    } else {
                        item_tex_state->unk_04--;
                        if (item_tex_state->unk_04 < 3) {
                            item_tex_state->unk_04 = 5;
                        }
                    }

                    break;
                }
            }
        }

        if (item_tex_state->vars[0] == 3) {
            item_act_d_draw_page_tabs(2, 0);
            if (item_tex_state->vars[1] == 0) {
                ring_build_magic_list();
                ring_menu_buffer->name_list.flags = 0x444;
                ring_menu_buffer->name_list.icon_id = 1;
                ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
                ring_menu_buffer->name_list.prev_selected = 999;
                ring_menu_buffer->name_list.pos_x = 0x80;
                ring_menu_buffer->name_list.pos_y = 0x20;
                ring_menu_buffer->name_list.width = 0x140;
                ring_menu_buffer->name_list.height = 0x70;
                ring_menu_buffer->name_list.page_rows = 9;
                ring_menu_buffer->name_list.selected = 0;
                for (i = 0; i < ring_menu_entry_count; i++) {
                    strcpy(ring_menu_buffer->name_list.names[i],
                            magic_info_table[(s8)ring_menu_list_entries[i].slot_id].name);
                }

                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->name_list.icon_ids[i] = ring_menu_list_entries[i].quantity;
                }

                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->name_list.magic_ids[i] = ring_menu_list_entries[i].category;
                }

                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->name_list.categories[i] = ring_menu_list_entries[i].slot_id;
                }

                item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
                item_tex_state->vars[1]++;
            }

            result = func_0016CAC0(&ring_menu_buffer->name_list);
            if (result == 2) {
                magic_id = D_01ADE978[item_tex_state->unk_04]->magic_id;
                if (magic_id != 0) {
                    magic_level_table[magic_id]++;
                }

                id = ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id;
                D_01ADE978[item_tex_state->unk_04]->magic_id = id;
                D_01ADE978[item_tex_state->unk_04]->unk_30 = 0;
                magic_level_table[id]--;
                item_tex_state->vars[1] = 0;
                item_tex_state->vars[0] = result;
            }

            if (result == 9) {
                item_tex_state->vars[0] = 2;
                item_tex_state->vars[1] = 0;
            }
        } else {
            if (item_tex_state->vars[0] == 8) {
                func_00167B20(0xA0, 0x28, 0x100, 0, 0x80);
                CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xCE, 0x32, "Cancel Combination.");
                MenuBar_DrawStyled(0xF0, 0x68, (item_tex_state->vars[1] == 0) ? 0x80 : 0x30, 0x40, 2);
                MenuBar_DrawStyled(0xF0, 0x7C, (item_tex_state->vars[1] == 1) ? 0x80 : 0x30, 0x40, 2);
                if (item_tex_state->vars[1] == 0) {
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x12E, 0x6A, "_666Yes");
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x128, 0x7E, "_333Back");
                    item_act_h_draw_text_fmt_b(0x90, 0xBC, "Return to Top Menu.");
                } else {
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x12E, 0x6A, "_333Yes");
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x128, 0x7E, "_666Back");
                    item_act_h_draw_text_fmt_b(0x90, 0xBC, "Return to Combination.");
                }

                if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                    item_tex_state->vars[0] = 2;
                    item_tex_state->vars[1] = 0;
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
                    return;
                } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                    sfx = 1;
                    if (item_tex_state->vars[1] != 1) {
                        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
                        for (i = 0; i < 6; i++) {
                            if (D_01ADE978[i]->magic_id != 0) {
                                magic_level_table[D_01ADE978[i]->magic_id]++;
                            }
                        }

                        item_tex_state->state = 0;
                        item_act_d_reset_menu_slots();
                        item_act_c_clear_ring_slots();
                        item_tex_state->upload_active = 0;
                    } else {
                        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(sfx);
                        item_tex_state->vars[0] = 2;
                        item_tex_state->vars[1] = 0;
                    }
                } else {
                    result = func_001765B0(0xC);
                    if (result == 0x10 || result == 0x40) {
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                    }
                }
            }

            if (item_tex_state->vars[0] == 9) {
                func_00167B20(0xA0, 0x28, 0x100, 0, 0x80);
                CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xDA, 0x32, "Is this thy wish?");
                MenuBar_DrawStyled(0xF0, 0x68, (item_tex_state->vars[1] == 0) ? blink : 0x30, 0x40, 2);
                MenuBar_DrawStyled(0xF0, 0x7C, (item_tex_state->vars[1] == 1) ? blink : 0x30, 0x40, 2);
                if (item_tex_state->vars[1] == 0) {
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x116, 0x6A, "_666Combine");
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x128, 0x7E, "_333Back");
                    item_act_h_draw_text_fmt_b(0x90, 0xBC, "Create Magic Ring.");
                } else {
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x116, 0x6A, "_333Combine");
                    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x128, 0x7E, "_666Back");
                    item_act_h_draw_text_fmt_b(0x90, 0xBC, "Return to combination.");
                }

                if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                    item_tex_state->vars[0] = 2;
                    item_tex_state->vars[1] = 0;
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
                } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                    if (item_tex_state->vars[1] != 0) {
                        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
                        item_tex_state->vars[0] = 2;
                        item_tex_state->vars[1] = 0;
                    } else {
                        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
                        result = func_001BC318(D_01ADE978);
                        item_tex_state->state = 10;
                        item_tex_state->slot_idx = result;
                        item_act_c_clear_ring_slots();
                        for (i = 0; i < 6; i++) {
                            D_01ADE978[i]->unk_30 = 0;
                        }

                        Script_StartVm(0x1BBC, 0);
                    }
                } else {
                    result = func_001765B0(0xC);
                    if (result == 0x10) {
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    } else if (result == 0x40) {
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    }
                }
            }
        }
    }
}
