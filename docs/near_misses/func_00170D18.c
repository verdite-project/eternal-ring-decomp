/*
 * func_00170D18 (0x170D18): blocked by func_0016DA60.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
/* draft: the Back string is owned by asm func_0016DA60; menu title fields are raw */
extern u32 D_01ADE968[];
extern char D_00355160[];
void func_00170D18(void) {
    char text[0x50];
    s32 alpha;
    s32 row;
    s32 col;
    s32 icon;
    s32 prev;
    s32 pos_x;
    s32 shade;
    s32 old;

    func_001683B0(0xC8, 0xA, 0x80, *(s16 *)((u8 *)effect_config_menus + 0x37A2), 0);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xE4, 0xC, (char *)effect_config_menus + 0x3850);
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
            item_tex_state->vars[5] = 0;
            item_tex_state->vars[6] = 0;
            item_tex_state->vars[1] = 0;
        }
    } else {
        if (item_tex_state->vars[7] > 0) {
            item_tex_state->vars[7]--;
        } else {
            item_tex_state->vars[7] = 0;
        }
        alpha = item_tex_state->frame_count % 64;
        alpha = (alpha < 32 ? alpha : 64 - alpha) * 2 + 0x40;
        item_act_a_draw_all_category_icons(0xC, 0x1F);
        func_00167B20(0xC, 0x98, 0x19C, 0x1E, 0x60);
        func_00167B20(0x1F0, 0x98, 0x40, 0x1E, 0x60);
        prev = 999;
        for (row = 0; row < 6; row++) {
            pos_x = 0x50;
            for (col = 0; col < 17; col++) {
                icon = row + 0x6E;
                if (col >= 9 && row > 3) {
                    icon = 0x75;
                }
                effect_w28_e_draw_item_icon(icon, pos_x, row * 16 + 0x1C, 0x80, 0x70, prev != icon);
                pos_x += 0x20;
                prev = icon;
            }
        }
        pos_x = 0x50;
        for (col = 0; col < 17; col++) {
            if (col < 12) {
                icon = col / 3;
            } else if (col == 12) {
                icon = 4;
            } else if (col == 13) {
                icon = 5;
            } else {
                icon = 7;
            }
            effect_w28_e_draw_item_icon(icon + 0x6E, pos_x, 0x80, 0x80, 0x70, prev != icon);
            pos_x += 0x20;
            prev = icon;
        }
        for (row = 0; row < 6; row++) {
            pos_x = 0x50;
            for (col = 0; col < 17; col++, pos_x += 0x20) {
                if (row >= 4) {
                    if (col >= 9) {
                        continue;
                    }
                    icon = row * 10 + 1 + col + 0x28;
                } else if (row == 1) {
                    icon = col + 0x3D;
                } else if (row == 3) {
                    icon = col + 0x15;
                } else {
                    icon = row * 20 + col + 1;
                }
                if (!((game_work_state.ring_seen_bits[icon / 32] >> (icon % 32)) & 1)) {
                    icon = 0x74;
                }
                if (icon != 0x74) {
                    shade = ((D_01ADE968[icon / 32] >> (icon % 32)) & 1) ? 0x80 : 0x30;
                } else {
                    shade = 0x40;
                }
                effect_w28_e_draw_item_icon(icon, pos_x, row * 16 + 0x1C, shade, 0x80, prev != icon);
                prev = icon;
            }
        }
        pos_x = 0x50;
        for (col = 0; col < 14; col++) {
            switch (col) {
            case 0:
            case 1:
            case 2:
                icon = col + 0x12;
                break;
            case 3:
            case 4:
            case 5:
                icon = col + 0x4B;
                break;
            case 6:
            case 7:
            case 8:
                icon = col + 0x34;
                break;
            case 9:
            case 10:
            case 11:
                icon = col + 0x1D;
                break;
            case 12:
                icon = 0x5A;
                break;
            case 13:
                icon = 0x64;
                break;
            }
            if (!((game_work_state.ring_seen_bits[icon / 32] >> (icon % 32)) & 1)) {
                icon = 0x74;
            }
            if (icon != 0x74) {
                shade = ((D_01ADE968[icon / 32] >> (icon % 32)) & 1) ? 0x80 : 0x30;
            } else {
                shade = 0x40;
            }
            effect_w28_e_draw_item_icon(icon, pos_x, 0x80, shade, 0x80, prev != icon);
            pos_x += 0x20;
            prev = icon;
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
            if (item_tex_state->vars[0] < 0x11) {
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
                if (!((game_work_state.ring_seen_bits[item_tex_state->vars[2] / 32] >> item_tex_state->vars[2]) & 1)) {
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
            if ((D_01ADE968[item_tex_state->vars[2] / 32] >> item_tex_state->vars[2]) & 1) {
                item_act_h_draw_text_fmt_b(0x140, 0xA6, "_777QTY Owned:");
                sprintf(text, "_777%2d", ring_owned_counts[item_tex_state->vars[2]]);
                item_act_h_draw_text_fmt_b(0x1A0, 0xA6, text);
                item_act_h_draw_text_fmt_b(0x140, 0xB0, "_777MP used  :");
                if (spell_entry_table[item_tex_state->vars[2]].unk_06 != 0) {
                    sprintf(text, "_777--");
                } else {
                    sprintf(text, "_777%2d", (s8)spell_entry_table[item_tex_state->vars[2]].mp_cost);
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
        item_act_h_draw_text_fmt_b(0x218, 0xBD, D_00355160);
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
