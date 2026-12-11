/*
 * func_00166A60 (0x166A60): near 6 of 32.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_00166A60(s32 ring_id) {
    if (ring_id >= 1 && ring_id <= 20) {
        return 0;
    }
    if (ring_id >= 21 && ring_id <= 40) {
        return 3;
    }
    if (ring_id >= 41 && ring_id <= 60) {
        return 2;
    }
    if (ring_id >= 61 && ring_id <= 80) {
        return 1;
    }
    if (ring_id >= 81 && ring_id <= 90) {
        return 4;
    }
    if (ring_id >= 91 && ring_id <= 100) {
        return 5;
    }
    return 6;
}
