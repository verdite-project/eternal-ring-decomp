/*
 * func_0011B9D0 (0x11B9D0): near 3.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
f32 func_0011B9D0(f32 *from, f32 *to, f32 angle, f32 max_step) {
    f32 diff;
    f32 abs_diff;
    f32 wrap;
    f32 step;

    abs_diff = Vec_AngleXZ(from, to) - angle;
    diff = abs_diff;
    if (!(abs_diff > 0.0f)) {
        abs_diff = -abs_diff;
    }
    step = diff;
    if (!(abs_diff < max_step)) {
        if (abs_diff < PI) {
            step = (diff < -0.0f) ? -max_step : max_step;
        } else if (diff < -0.0f) {
            abs_diff = diff + TWO_PI;
            step = (abs_diff < max_step) ? abs_diff : max_step;
        } else {
            abs_diff = TWO_PI - diff;
            step = (abs_diff < max_step) ? -abs_diff : -max_step;
        }
    }

    (void)wrap;
    return step;
}
