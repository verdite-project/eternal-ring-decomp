/*
 * func_0016E910 (0x16E910): near 4 of 186.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_0016E910(void) {
    s32 result;
    s32 fade;
    s32 pos_x;
    s32 pos_y;
    s32 i;

    fade = ++item_tex_state->fade_timer;
    if (fade < 17 && item_tex_state->backdrop_alpha != 80) {
        item_tex_state->backdrop_alpha = fade * 5;
    }

    if (item_tex_state->vars[1] == -1 && item_tex_state->backdrop_alpha > 0) {
        item_tex_state->backdrop_alpha -= 5;
    }

    if (item_tex_state->vars[0] == 0) {
        result = func_0016B6F0(20, item_tex_state->vars[1]);
        switch (result) {
        case 9:
            item_act_a_set_cursor_target(-128, 128, 16);
            item_tex_state->vars[1] = -1;
            break;
        case 0:
            item_act_c_clear_ring_slots();
            item_tex_state->state = 999;
            return;
        default:
            if (result & 0x100) {
                item_tex_state->vars[3] = 0;
                switch (result & 0xFF) {
                case 0:
                    item_tex_state->vars[2] = 0;
                    item_tex_state->vars[0] = 1;
                    break;
                case 1:
                    item_tex_state->vars[0] = 1;
                    item_tex_state->vars[2] = 1;
                    break;
                case 2:
                    item_tex_state->vars[0] = 1;
                    item_tex_state->vars[2] = 2;
                    break;
                case 3:
                    D_003468DC[0] = 1;
                    break;
                }
            }
            break;
        }
    }

    if (item_tex_state->vars[0] == 1) {
        pos_x = item_tex_state->vars[3] * 21;
        pos_y = 16 + item_tex_state->vars[2] * 16
                + (-6 - item_tex_state->vars[2] * 16) * item_tex_state->vars[3] / 8;
        func_001683B0(pos_x + 32, pos_y, 0x80, effect_config_menus[20].width, 0);
        func_00177858(pos_x + 60, pos_y + 2,
                effect_config_menus[20].labels[item_tex_state->vars[2]]);
        if (++item_tex_state->vars[3] >= 9) {
            item_tex_state->state = item_tex_state->vars[2] + 1;
            if (item_tex_state->state == 4) {
                item_tex_state->state = 999;
            }

            if (item_tex_state->state == 3) {
                for (i = 3; i >= 0; i--) {
                    D_01ADE968[i] = 0;
                }

                for (i = 0; i < 128; i++) {
                    if (ring_owned_counts[i] != 0) {
                        D_01ADE968[i / 32] |= 1 << (i % 32);
                    }
                }
            }

            item_act_c_clear_ring_slots();
            item_act_d_reset_menu_slots();
        }
    }
}
