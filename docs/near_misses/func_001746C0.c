/*
 * func_001746C0 (0x1746C0): blocked by func_0016A808.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_001746C0(void) {
    u8 config;
    s32 phase;
    s32 pulse;

    config = game_work_state.button_config;
    phase = ring_menu_work.frame_count % 32;
    if (phase < 16) {
        pulse = phase;
    } else {
        pulse = 32 - phase;
    }
    pulse = pulse * 12 + 0x60;
    func_00166CD0();
    func_001683B0(0x88, 8, 0x80, 0x110, 1);
    func_00177858(0xB0, 0xA, "Controller Configuration");
    func_001686A8(0x58, 0x20, 0x80, 0x170, 2);
    func_00177858(0x11C, 0x22, button_config_names[config]);
    if (config != 0) {
        func_001689C0(0x40, 0x24, "l", 0, pulse);
    }
    if (config != 3) {
        func_001689C0(0x230, 0x24, "r", 0, pulse);
    }
    if (ring_menu_work.equip_slots[0] == 0) {
        ring_load_magic_desc(config);
        ring_menu_work.equip_slots[0] = 1;
    } else {
        func_0016E180(config);
        if ((pad_buttons_held & 0x20) && (pad_buttons_pressed & 0x20) && config != 3) {
            ring_menu_work.equip_slots[0] = 0;
            game_work_state.button_config++;
        } else if ((pad_buttons_held & 0x80) && (pad_buttons_pressed & 0x80) && config != 0) {
            ring_menu_work.equip_slots[0] = 0;
            game_work_state.button_config--;
        } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            item_act_g_play_cancel_sfx(2);
            ring_clear_menu_selection();
            CALL_UNPROTOTYPED(s32, game_loop_c_set_render_masks, (void))();
            ring_menu_work.state = 1;
        }
    }
}
