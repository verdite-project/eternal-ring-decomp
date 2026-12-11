/*
 * func_00110C00 (0x110C00): near 9 of 44.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_00110C00(s32 hour, s32 minute, s32 second) {
    u32 frames;
    s32 now_hour;
    s32 now_minute;
    s32 now_second;
    s32 now;
    s32 delta;

    frames = game_clock_state.frames;
    now_second = frames % 60;
    now_minute = frames / 60 % 60;
    now_hour = (frames / 3600 + 12) % 24;
    target = minute * 60 + second + (hour + 12) * 3600;
    now = now_second + now_minute * 60 + (now_hour + 12) * 3600;
    if (now < hour) {
        delta = hour - now;
    } else {
        delta = 86400 - (now - hour);
    }
    game_clock_state.frames += delta;
}
