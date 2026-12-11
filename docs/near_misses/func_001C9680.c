/*
 * func_001C9680 (0x1C9680): exact, blocked by rule.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001C9680.headers.diff.
 */
void func_001C9680(void) {
    StageFog *fog = &stage_control->fog;
    u64 rgba;
    u64 *clear_rgbaq;
    s8 row[4];
    s32 i;
    s32 j;
    s8 first;

    if ((pad_debug_buttons_held & 0x10) && (pad_debug_buttons_pressed & 0x10)) {
        for (i = 0; i < 4; i++) {
            row[i] = D_0034D1B8[0][i];
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                D_0034D1B8[i][j] = D_0034D1B8[i + 1][j];
            }
        }
        for (i = 0; i < 4; i++) {
            D_0034D1B8[3][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x40) && (pad_debug_buttons_pressed & 0x40)) {
        for (i = 0; i < 4; i++) {
            row[i] = D_0034D1B8[3][i];
        }
        for (i = 3; i > 0; i--) {
            for (j = 0; j < 4; j++) {
                D_0034D1B8[i][j] = D_0034D1B8[i - 1][j];
            }
        }
        for (i = 0; i < 4; i++) {
            D_0034D1B8[0][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x20) && (pad_debug_buttons_pressed & 0x20)) {
        for (i = 0; i < 4; i++) {
            first = D_0034D1B8[i][3];
            for (j = 3; j > 0; j--) {
                D_0034D1B8[i][j] = D_0034D1B8[i][j - 1];
            }
            D_0034D1B8[i][0] = first;
        }
    }

    if ((pad_debug_buttons_held & 0x80) && (pad_debug_buttons_pressed & 0x80)) {
        for (i = 0; i < 4; i++) {
            first = D_0034D1B8[i][0];
            for (j = 0; j < 3; j++) {
                D_0034D1B8[i][j] = D_0034D1B8[i][j + 1];
            }
            D_0034D1B8[i][3] = first;
        }
    }

    if (pad_debug_buttons_held & 0x1000) {
        if (D_0034D1B8[0][0] != 0) {
            fog->fog_near += 0.1f;
        }
        if (D_0034D1B8[0][1] != 0) {
            fog->fog_far += 100.0f;
        }
        if (D_0034D1B8[1][0] != 0) {
            fog->red++;
        }
        if (D_0034D1B8[1][1] != 0) {
            fog->green++;
        }
        if (D_0034D1B8[1][2] != 0) {
            fog->blue++;
        }
        if ((pad_debug_buttons_pressed & 0x1000) && D_0034D1B8[2][0] != 0) {
            ((u8 *)fog)[0xA2]++;
        }
    }

    if (pad_debug_buttons_held & 0x4000) {
        if (D_0034D1B8[0][0] != 0) {
            fog->fog_near -= 0.1f;
        }
        if (D_0034D1B8[0][1] != 0) {
            fog->fog_far -= 100.0f;
        }
        if (D_0034D1B8[1][0] != 0) {
            fog->red--;
        }
        if (D_0034D1B8[1][1] != 0) {
            fog->green--;
        }
        if (D_0034D1B8[1][2] != 0) {
            fog->blue--;
        }
        if ((pad_debug_buttons_pressed & 0x4000) && D_0034D1B8[2][0] != 0) {
            ((u8 *)fog)[0xA2]--;
        }
    }

    clear_rgbaq = game_dbuff_clear_rgbaq;
    rgba = (u64)(f32)(s32)fog->red | (u64)(f32)(s32)fog->green << 8 | (u64)(f32)(s32)fog->blue << 16
            | 0x80000000 | 0x100000000;
    clear_rgbaq[0] = rgba;
    clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = rgba;
    game_dbuff_context2_clear_rgbaq[0] = rgba;
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = rgba;
}
