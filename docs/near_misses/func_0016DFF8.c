/*
 * func_0016DFF8 (0x16DFF8): exact; waits on func_001694A0.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_0016DFF8(s32 pos_x, s32 pos_y, s16 *elem_power) {
    char elem_names[8][16] = {
        "_855Fire", "_763Earth", "_585Wind", "_478Water", "_882Light", "_527Dark", "_666Neutral", "",
    };
    char text[0x20];
    s32 i;
    s32 x;
    s32 color;

    (void)elem_names;
    for (i = 0; i < 7; i++) {
        x = pos_x + i * 56 + 48;
        StatusPanel_DrawStatBadge(i, x, pos_y + 6);
        sprintf(text, "~%3d", elem_power[i]);
        color = StatusPanel_PickStatColor(elem_power[i]);
        func_001689C0(x - 28, pos_y + 16, text, color, 0xF0);
    }
}
