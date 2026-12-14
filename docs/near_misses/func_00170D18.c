/*
 * func_00170D18 (0x170D18): near 18 of 676; blocked by func_0016DA60.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00170D18.headers.diff.
 */
void func_00170D18(void) {
    char text[0x50];
    s32 alpha;
    s32 row;
    s32 col;
    s32 icon;
    s32 prev;
    s32 shade;
    u16 old;
    s32 blink;
    s32 shown;

    func_001683B0(0xC8, 0xA, 0x80, effect_config_menus[20].width, 0);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xE4, 0xC, effect_config_menus[20].labels[2]);
    if (item_tex_state->vars[5] == 1) {
        func_0016DA60(item_tex_state->vars[6], 0, 0);
        if (D_001F6BB4[0] == 0) {
            ring_load_ring_desc(item_tex_state->vars[6], item_tex_state->magic_tex_buf);
            item_tex_state->vars[5]++;
        }
    } else if (item_tex_state->vars[5] == 2) {
        func_0016DA60(item_tex_state->vars[6], 0, 0);
        if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
            item_tex_state->vars[7] = 5;
            item_tex_state->vars[6] = 0;
            item_tex_state->vars[1] = 0;
            item_tex_state->vars[5] = 0;
        }
    } else {
        if (item_tex_state->vars[7] > 0) {
            item_tex_state->vars[7]--;
        } else {
            item_tex_state->vars[7] = 0;
        }
        blink = item_tex_state->frame_count % 64;
        if (blink < 32) {
            alpha = blink;
        } else {
            alpha = 64 - blink;
        }
        alpha = alpha * 2 + 0x40;
        item_act_a_draw_all_category_icons(0xC, 0x1F);
        func_00167B20(0xC, 0x98, 0x19C, 0x1E, 0x60);
        func_00167B20(0x1F0, 0x98, 0x40, 0x1E, 0x60);
        prev = 999;
        for (row = 0; row < 6; row++) {
            for (col = 0; col < 17; col++) {
                icon = col < 9 ? row + 0x6E : row > 3 ? 0x75 : row + 0x6E;
                effect_w28_e_draw_item_icon(icon, col * 32 + 0x50, row * 16 + 0x1C, 0x80, 0x70, prev != icon);
                prev = icon;
            }
        }
        for (col = 0; col < 17; col++) {
            icon = col < 12 ? col / 3 : col == 12 ? 4 : col == 13 ? 5 : 7;
            effect_w28_e_draw_item_icon(icon + 0x6E, col * 32 + 0x50, 0x80, 0x80, 0x70, prev != icon);
            prev = icon;
        }
        for (row = 0; row < 6; row++) {
            for (col = 0; col < 17; col++) {
                if (row >= 4) {
                    if (col >= 9) {
                        continue;
                    }
                    icon = 1 + col + row * 10 + 0x28;
                } else if (row == 1) {
                    icon = col + 0x3D;
                } else if (row == 3) {
                    icon = col + 0x15;
                } else {
                    icon = row * 20 + col + 1;
                }
                shown = (((s32)game_work_state.ring_seen_bits[icon / 32] >> (icon % 32)) & 1) ? icon : 0x74;
                if (shown != 0x74) {
                    shade = !(((s32)D_01ADE968[icon / 32] >> (icon % 32)) & 1) ? 0x30 : 0x80;
                } else {
                    shade = 0x40;
                }
                effect_w28_e_draw_item_icon(shown, col * 32 + 0x50, row * 16 + 0x1C, shade, 0x80, prev != shown);
                prev = shown;
            }
        }
        for (col = 0; col < 14; col++) {
            if (col >= 0 && col <= 2) {
                icon = col + 0x12;
            }
            if (col >= 3 && col <= 5) {
                icon = col + 0x4B;
            }
            if (col >= 6 && col <= 8) {
                icon = col + 0x34;
            }
            if (col >= 9 && col <= 11) {
                icon = col + 0x1D;
            }
            if (col == 12) {
                icon = 0x5A;
            }
            if (col == 13) {
                icon = 0x64;
            }
            shown = (((s32)game_work_state.ring_seen_bits[icon / 32] >> (icon % 32)) & 1) ? icon : 0x74;
            if (shown != 0x74) {
                shade = !(((s32)D_01ADE968[icon / 32] >> (icon % 32)) & 1) ? 0x30 : 0x80;
            } else {
                shade = 0x40;
            }
            effect_w28_e_draw_item_icon(shown, col * 32 + 0x50, 0x80, shade, 0x80, prev != shown);
            prev = shown;
        }
        switch (func_001765B0(3)) {
        case 0x80:
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
            item_tex_state->vars[7] = 2;
            if (--item_tex_state->vars[0] < 0) {
                item_tex_state->vars[0] = 0;
            } else {
                item_tex_state->vars[1] = 0;
            }
            break;
        case 0x20:
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
            item_tex_state->vars[7] = 2;
            if (++item_tex_state->vars[0] >= 0x77) {
                item_tex_state->vars[0] = 0x76;
            } else {
                item_tex_state->vars[1] = 0;
            }
            break;
        case 0x10:
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
            old = item_tex_state->vars[0];
            item_tex_state->vars[7] = 2;
            if ((item_tex_state->vars[0] = old - 17) < 0) {
                item_tex_state->vars[0] = old;
            } else {
                item_tex_state->vars[1] = 0;
            }
            break;
        case 0x40:
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
            old = item_tex_state->vars[0];
            item_tex_state->vars[7] = 2;
            if ((item_tex_state->vars[0] = old + 17) >= 0x77) {
                item_tex_state->vars[0] = old;
            } else {
                item_tex_state->vars[1] = 0;
            }
            break;
        }
        if (item_tex_state->vars[1] == 0) {
            item_tex_state->vars[2] = -1;
            if (item_tex_state->vars[0] >= 0 && item_tex_state->vars[0] < 0x11) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 1;
            }
            if (item_tex_state->vars[0] >= 0x11 && item_tex_state->vars[0] < 0x22) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 0x2C;
            }
            if (item_tex_state->vars[0] >= 0x22 && item_tex_state->vars[0] < 0x33) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 7;
            }
            if (item_tex_state->vars[0] >= 0x33 && item_tex_state->vars[0] < 0x44) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x1E;
            }
            if (item_tex_state->vars[0] >= 0x44 && item_tex_state->vars[0] < 0x4D) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 0xD;
            }
            if (item_tex_state->vars[0] >= 0x55 && item_tex_state->vars[0] < 0x5E) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 6;
            }
            if (item_tex_state->vars[0] >= 0x66 && item_tex_state->vars[0] < 0x69) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x54;
            }
            if (item_tex_state->vars[0] >= 0x69 && item_tex_state->vars[0] < 0x6C) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x1B;
            }
            if (item_tex_state->vars[0] >= 0x6C && item_tex_state->vars[0] < 0x6F) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x32;
            }
            if (item_tex_state->vars[0] >= 0x6F && item_tex_state->vars[0] < 0x72) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x49;
            }
            if (item_tex_state->vars[0] == 0x72) {
                item_tex_state->vars[2] = 0x5A;
            }
            if (item_tex_state->vars[0] == 0x73) {
                item_tex_state->vars[2] = 0x64;
            }
            if (item_tex_state->vars[2] != -1) {
                if (!(((s32)game_work_state.ring_seen_bits[item_tex_state->vars[2] / 32] >> item_tex_state->vars[2]) & 1)) {
                    item_tex_state->vars[2] = 0;
                }
                if (item_tex_state->vars[2] != 0) {
                    ring_load_category_desc(1, item_tex_state->vars[2]);
                }
            }
            item_tex_state->vars[1] = 1;
        }
        if (item_tex_state->vars[0] < 0x66) {
            effect_w28_e_draw_item_icon(0x76, (item_tex_state->vars[0] % 17) * 32 + 0x50, (item_tex_state->vars[0] / 17) * 16 + 0x1C, 0x80, alpha, 2);
        } else {
            effect_w28_e_draw_item_icon(0x76, (item_tex_state->vars[0] % 17) * 32 + 0x50, 0x80, 0x80, alpha, 2);
        }
        if (item_tex_state->vars[2] > 0) {
            func_0016C2D8(1, item_tex_state->vars[2], 0x20, 0x96, 0xFF);
            if (((s32)D_01ADE968[item_tex_state->vars[2] / 32] >> item_tex_state->vars[2]) & 1) {
                item_act_h_draw_text_fmt_b(0x140, 0xA6, "_777QTY Owned:");
                sprintf(text, "_777%2d", ring_owned_counts[item_tex_state->vars[2]]);
                item_act_h_draw_text_fmt_b(0x1A0, 0xA6, text);
                item_act_h_draw_text_fmt_b(0x140, 0xB0, "_777MP used  :");
                if (spell_entry_table[item_tex_state->vars[2]].unk_06 == 0) {
                    sprintf(text, "_777%2d", spell_entry_table[item_tex_state->vars[2]].mp_cost);
                } else {
                    sprintf(text, "_777--");
                }
                item_act_h_draw_text_fmt_b(0x1A0, 0xB0, text);
            } else {
                item_act_h_draw_text_fmt_b(0x140, 0xA6, "_333QTY Owned:");
                sprintf(text, "_333%2d", ring_owned_counts[item_tex_state->vars[2]]);
                item_act_h_draw_text_fmt_b(0x1A0, 0xA6, text);
            }
        }
        effect_emit_a_draw_element_icon(1, 0x1F8, 0xA8, 0x80, 0x80);
        effect_emit_a_draw_element_icon(0, 0x1F8, 0xBA, 0x80, 0x80);
        item_act_h_draw_text_fmt_b(0x218, 0xAB, "_777See Detail");
        CALL_UNPROTOTYPED(s32, item_act_h_draw_text_fmt_b, (s32, s32, const char *))(0x218, 0xBD, "_777Back");
        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000) && item_tex_state->vars[7] == 0) {
            if (item_tex_state->vars[2] > 0) {
                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
                item_tex_state->vars[5] = 1;
                item_tex_state->vars[6] = item_tex_state->vars[2];
            }
        } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            item_tex_state->state = 0;
            item_act_c_clear_ring_slots();
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
        }
    }
}
