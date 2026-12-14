/*
 * func_00103160 (0x103160): near 2.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_00103160(void) {
    u8 unused[0xA0]; /* never used; retail's frame has room for it */

    (void)unused;
    GsState_SetFogColor(0, 0, 0);
    game_dbuff_clear_rgbaq[0] = game_dbuff_context2_clear_rgbaq[0] = game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] =
            game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = 0x180000000;
    sceGsSyncPath(0, 0);
    Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
    sceGsSyncPath(0, 0);
    while (1) {
        Display_SwapBuffers();
        Pad_Update();
        GamePad_Update();
        pad_buttons_pressed = ~pad_buttons_held;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
        PAD_DEBUG_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_debug_report);
        FlushCache(0);
        Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
        sceGsSyncPath(0, 0);
        McSave_DrawAccessIcon(0x214, 0xAA, 1);
        CdArchive_UpdateRead();
        if (cd_archive_state.last_completed != 0) {
            break;
        }
        Sound_StepAndPollBgm();
        FlushCache(0);
        while (*D2_CHCR & D_CHCR_STR) {
        }
        sceGsSyncPath(0, 0);
    }
    return 1;
}
