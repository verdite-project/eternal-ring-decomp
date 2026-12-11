/*
 * func_001BBC00 (0x1BBC00): near 38.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_001BBC00(s16 *stats, s16 *elem_power) {
    s32 power[16];
    s32 i;
    s32 sum;
    s32 value;
    s32 level;
    s32 scale;
    s32 negative;

    craft_clear_preview();
    for (i = 0; i < 8; i++) {
        value = elem_power[i];
        negative = 0;
        scale = 0x1000;
        if (value == 0) {
            power[i] = 0;
            continue;
        }
        if (value < 0) {
            negative = 1;
            value = ABS(value);
        }
        level = stats[i];
        if (level < 0) {
            scale = level * 8 + 0x1000;
            level = ABS(level);
        }
        scale += level * scale * 9 / 500;
        power[i] = value * scale;
        if (negative) {
            power[i] = -power[i] / 4;
        }
    }
    sum = 0;
    for (i = 0; i < 7; i++) {
        value = power[i];
        if (value < 0) {
            value /= 2;
        }
        if (value > 0 && power[i] != 0) {
            sum += value;
        }
    }
    sum /= 0x1000;
    return (sum > -1) ? sum : 0;
}
