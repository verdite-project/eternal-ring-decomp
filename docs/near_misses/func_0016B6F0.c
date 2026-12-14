s32 func_0016B6F0(s32 menu_id, s32 cursor) {
    ItemCursorInterp interp;
    char text[80];
    ListMenu *menu;
    s32 half;
    s32 style;
    s32 alpha;
    s32 i;
    s32 shade;
    s32 result;

    menu = &effect_config_menus[menu_id];
    half = menu->open_frames / 2;
    if (menu->state == 0) {
        return 0;
    }

    style = menu->flags >> 1;
    style &= 1;
    if (ring_menu_work.frame_count % 32 < 16) {
        alpha = ring_menu_work.frame_count % 32;
    } else {
        alpha = 32 - ring_menu_work.frame_count % 32;
    }
    alpha = alpha * 3 + 0x78;
    if (cursor == -1) {
        alpha = 0x90;
    }
    for (i = 0; i < menu->item_count; i++) {
        if (menu->timer <= half) {
            interp.start_x = menu->start_x;
            interp.start_y = menu->start_y;
            interp.target_x = menu->pos_x;
            interp.target_y = menu->pos_y;
            interp.step = menu->timer;
            interp.duration = half;
            item_act_g_interp_point(&interp);
            func_001683B0(interp.cur_x, interp.cur_y, 0x30, menu->width, style);
            menu->cur_x[i] = interp.cur_x;
            menu->cur_y[i] = interp.cur_y;
        } else if (menu->timer <= menu->open_frames) {
            interp.step = menu->timer - half;
            interp.start_x = menu->pos_x;
            interp.start_y = menu->pos_y;
            interp.target_x = menu->pos_x;
            interp.target_y = menu->pos_y + i * 16;
            interp.duration = half;
            item_act_g_interp_point(&interp);
            func_001683B0(interp.cur_x, interp.cur_y, 0x30, menu->width, style);
            sprintf(text, "_333%s", menu->labels[i]);
            func_00177858(interp.cur_x + 0x1C, interp.cur_y + 2, text);
            menu->cur_y[i] = interp.cur_y;
            menu->cur_x[i] = interp.cur_x;
        } else {
            menu->cur_x[i] = (i == menu->selected) ? menu->pos_x
                           : (menu->cur_x[i] < menu->pos_x + 8) ? menu->cur_x[i] + 1
                                                                 : menu->cur_x[i];
            menu->cur_y[i] = menu->pos_y + i * 16;
            shade = (i == menu->selected) ? alpha : 0x30;
            func_001683B0(menu->cur_x[i], menu->cur_y[i], shade, menu->width, style);
            if (shade == alpha) {
                sprintf(text, "%s", menu->labels[i]);
            } else {
                sprintf(text, "_333%s", menu->labels[i]);
            }
            func_00177858(menu->cur_x[i] + 0x1C, menu->cur_y[i] + 2, text);
        }
    }

    result = menu->state;
    switch (result) {
    case 1:
        menu->timer++;
        if (menu->open_frames < menu->timer) {
            result = 2;
            menu->state = 2;
        }
        break;
    case 2:
        if (menu->close_req != 0) {
            menu->state = 9;
            menu->timer = menu->open_frames;
            menu->close_req = 0;
            return 8;
        }
        if (cursor == -1) {
            break;
        }
        if (menu->flags & 1) {
            ring_menu_work.pending_slot = menu_id;
        }
        if (ring_menu_work.explain.half.state != 0) {
            break;
        }
        if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            item_act_g_play_cancel_sfx(2);
            menu->state = 9;
            menu->timer = menu->open_frames;
            return 8;
        }
        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
            item_act_g_play_cancel_sfx(menu->sfx_ids[menu->selected]);
            result = menu->selected + 0x100;
            break;
        }
        switch (func_001765B0(10)) {
        case 0x10:
            item_act_g_play_cancel_sfx(3);
            menu->selected = ((menu->selected == 0) ? menu->item_count : menu->selected) - 1;
            item_act_a_set_cursor_target(menu->pos_x - 16, menu->cur_y[menu->selected], 8);
            result = menu->selected + 0x200;
            break;
        case 0x40:
            item_act_g_play_cancel_sfx(3);
            menu->selected = (menu->selected == menu->item_count - 1) ? 0 : menu->selected + 1;
            item_act_a_set_cursor_target(menu->pos_x - 16, menu->cur_y[menu->selected], 8);
            result = menu->selected + 0x200;
            break;
        default:
            return result;
        }
        break;
    case 9:
        menu->timer--;
        if (menu->timer < 0) {
            menu->state = 0;
            result = 0;
        }
        break;
    }
    return result;
}
