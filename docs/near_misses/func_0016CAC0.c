/*
 * func_0016CAC0 (0x16CAC0): near 771 of 827; the plain string format's owner ListMenu_Update is matched.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_0016CAC0.headers.diff.
 */
s32 func_0016CAC0(RingMenuList *list) {
    char text[16];
    char label[96];
    s32 result;
    s32 top;
    s32 arrow_x;
    s32 i;
    s32 row;
    s32 text_x;
    s32 j;
    s32 slot;
    s8 id;

    if (list->state == 3) {
        return list->result;
    }

    if (list->state == 0) {
        list->step++;
        func_00167B20(list->pos_x, list->pos_y, list->width, list->height * list->step / 8, 0x80);
        if (list->step >= 8) {
            list->state = 1;
        }

        return 0;
    }

    if (list->state == 2) {
        list->step--;
        func_00167B20(list->pos_x, list->pos_y, list->width, list->height * list->step / 8, 0x80);
        if (list->step == 0) {
            list->state = 3;
            if (list->result == 0) {
                list->result = -1;
            }
        }

        return 0;
    }

    func_00167B20(list->pos_x, list->pos_y, list->width, list->height, 0x80);
    if (list->flags & 0x100) {
        top = 0x14;
    } else {
        top = 9;
        if (list->flags & 0x200) {
            top = 0x14;
        }
    }

    if (list->flags & 0x100) {
        func_0016C9A0();
        item_act_h_draw_text_fmt_b(0x150, list->pos_y + 6, "_777  Gems Needed        QTY_666(Owned)");
    }

    if (list->flags & 0x200) {
        func_0016C9F0();
        item_act_h_draw_text_fmt_b(0x150, list->pos_y + 6, "_777      Level          QTY_666(Owned)");
    }

    if (list->item_count != 0) {
        func_0017ADC0(list->pos_x + 8, list->pos_y + top + (list->selected - list->scroll) * 14, list->width + 0x30,
                0xC, 0x202080, 0x68);
    }

    result = 0;
    arrow_x = list->pos_x + (list->width + 0x40) / 2 - 0x10;
    if (list->scroll != 0) {
        func_0016C760(arrow_x, list->pos_y - 8, 0);
    }

    if (list->item_count - 1 >= list->scroll + list->page_rows) {
        func_0016C760(arrow_x, list->pos_y + list->height + 0x1C, 1);
    }

    for (i = list->scroll, row = 0; i < list->scroll + list->page_rows; i++, row++) {
        text_x = (list->flags & 4) ? 0x38 : 0x10;
        if (list->item_count - 1 < i) {
            break;
        }

        if (list->flags & 4) {
            s32 alpha = (i == list->selected) ? 0x80 : 0x30;

            if (list->flags & 0x100) {
                func_0016AB80(list->pos_x + 0x10, list->pos_y + top + row * 14, list->entry_types[i] * 3,
                        list->categories[i], alpha);
            } else {
                func_0016AB80(list->pos_x + 0x10, list->pos_y + top + row * 14, list->icon_id, list->magic_ids[i],
                        alpha);
            }
        }

        if (i == 0 && (list->flags & 1)) {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    list->pos_x + text_x, list->pos_y + top + row * 14, "_347-- Unequipped --");
        } else if (list->flags & 0x100) {
            s32 gems = D_0035C4D4 - D_0035C4D8;

            sprintf(text, "~   %3d     %3d (%3d)", list->item_kinds[i], list->chosen_counts[i], list->icon_ids[i]);
            func_001689C0(list->pos_x + text_x + 0xF0, list->pos_y + top + (row * 14 + 2), text,
                    (gems < list->item_kinds[i]) ? 2 : (i != list->selected), 0x100);
            if (gems < list->item_kinds[i]) {
                sprintf(label, "_448%s", list->names[i]);
            } else {
                sprintf(label, "%s", list->names[i]);
            }

            item_act_h_draw_text_fmt_a(list->pos_x + text_x, list->pos_y + top + row * 14, label);
        } else if (list->flags & 0x200) {
            sprintf(text, "~   %3d     %3d (%3d)", list->item_kinds[i], list->chosen_counts[i], list->icon_ids[i]);
            func_001689C0(list->pos_x + text_x + 0xF0, list->pos_y + top + (row * 14 + 2), text, i != list->selected,
                    0x100);
            item_act_h_draw_text_fmt_a(list->pos_x + text_x, list->pos_y + top + row * 14, list->names[i]);
        } else {
            item_act_h_draw_text_fmt_a(list->pos_x + text_x, list->pos_y + top + row * 14, list->names[i]);
            sprintf(text, "~%3d", list->icon_ids[i]);
            func_001689C0(list->pos_x + text_x + list->width - 0x30, list->pos_y + top + (row * 14 + 2), text,
                    i != list->selected, 0x100);
            if (list->flags & 0x400) {
                sprintf(text, "_773(%s)", D_00342E38[magic_info_table[list->categories[i]].unk_01]);
                item_act_h_draw_text_fmt_b(list->pos_x + text_x + 0xC8, list->pos_y + 2 + (top + row * 14), text);
            }
        }
    }

    if (list->item_count == 0) {
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                list->pos_x - 0x1E + (list->width + 0x40) / 2, list->pos_y + top + list->page_rows / 2 * 14,
                "_733Empty");
    }

    if (!(list->flags & 0x10)) {
        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000) && list->item_count != 0) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
            if (list->flags & 8) {
                result = 4;
            } else {
                list->state = 2;
                list->step = 8;
                list->result = 2;
            }
        } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
            list->step = 8;
            list->result = 9;
            list->state = 2;
            return 0;
        } else if ((pad_buttons_held & 0x1000) && (pad_buttons_pressed & 0x1000) && list->item_count != 0) {
            result = 5;
            if (!(list->flags & 0x40)) {
                result = 0;
            }
        } else if ((pad_buttons_held & 1) && (pad_buttons_pressed & 1)) {
            if (list->item_count != 0) {
                result = 6;
                if (!(list->flags & 0x80)) {
                    result = 0;
                }
            }
        } else if (list->item_count != 0) {
            switch (func_001765B0(4)) {
            case 0x10:
                if (list->selected == 0) {
                    list->selected = list->item_count - 1;
                } else {
                    list->selected--;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                break;
            case 0x40:
                if (list->selected == list->item_count - 1) {
                    list->selected = 0;
                } else {
                    list->selected++;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                break;
            case 0x20:
                if (list->flags & 0x100) {
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (D_0035C4D4 - D_0035C4D8 >= list->item_kinds[list->selected]) {
                        if (list->chosen_counts[list->selected] < 99
                                && list->icon_ids[list->selected] + list->chosen_counts[list->selected] < 99) {
                            list->chosen_counts[list->selected]++;
                            func_0016C9A0();
                        }
                    }
                }

                if (list->flags & 0x200) {
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (list->chosen_counts[list->selected] < list->icon_ids[list->selected]
                            && D_0035C4DC < D_0035C4D8) {
                        list->chosen_counts[list->selected]++;
                        func_0016C9F0();
                    }
                }

                break;
            case 0x80:
                if (list->flags & 0x100) {
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (list->chosen_counts[list->selected] != 0) {
                        list->chosen_counts[list->selected]--;
                        func_0016C9A0();
                    }
                }

                if (list->flags & 0x200) {
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (list->chosen_counts[list->selected] != 0) {
                        list->chosen_counts[list->selected]--;
                        func_0016C9F0();
                    }
                }

                break;
            }
        }
    }

    row = list->selected - list->scroll;
    if (row == 0) {
        if (list->scroll > 0) {
            list->scroll--;
        }
    } else if (row == list->page_rows - 1) {
        if (list->item_count - 1 >= list->selected + 1) {
            list->scroll++;
        }
    } else if (list->selected == 0) {
        list->scroll = 0;
    } else if (list->selected == list->item_count - 1) {
        list->scroll = list->selected + 1 - list->page_rows;
        if (list->scroll < 0) {
            list->scroll = 0;
        }
    }

    if (list->selected != list->prev_selected) {
        if (list->item_count != 0) {
            item_act_a_set_cursor_target(list->pos_x - 0x10, list->pos_y + (list->selected - list->scroll) * 14 + 8,
                    (list->prev_selected != 999) ? 4 : 0x10);
        }

        result = 1;
    }

    list->prev_selected = list->selected;
    if (list->flags & 2) {
        for (i = 0; i < 8; i++) {
            ring_menu_buffer->elem_power[i] = game_work_state.elem_levels[i];
        }

        for (i = 0; i < 10; i++) {
            if ((list->flags & 0x20)
                    || i != ring_menu_work.equip_slots[1] + ring_menu_work.equip_menu_sel * 5) {
                if (game_work_state.equipped_rings[i] != 0) {
                    Ring_GetElemBonus(game_work_state.equipped_rings[i], ring_menu_buffer->elem_bonus);
                    for (j = 0; j < 8; j++) {
                        ring_menu_buffer->elem_power[j] += ring_menu_buffer->elem_bonus[j];
                    }
                }
            }
        }

        if (player_render_work.accessory_id > 0 && !(list->flags & 0x20)) {
            Accessory_GetElemBonus(player_render_work.accessory_id, ring_menu_buffer->elem_bonus);
            for (j = 0; j < 8; j++) {
                ring_menu_buffer->elem_power[j] += ring_menu_buffer->elem_bonus[j];
            }
        }

        for (i = 7; i >= 0; i--) {
            ring_menu_buffer->elem_bonus[i] = 0;
        }

        id = ring_menu_list_entries[list->selected - 1].slot_id;
        if (list->flags & 0x20) {
            if (list->selected > 0) {
                Accessory_GetElemBonus(id, ring_menu_buffer->elem_bonus);
            }
        } else if (list->selected > 0) {
            Ring_GetElemBonus(id, ring_menu_buffer->elem_bonus);
        }

        for (j = 0; j < 8; j++) {
            ring_menu_buffer->elem_power[j] += ring_menu_buffer->elem_bonus[j];
        }
    }

    return result;
}
