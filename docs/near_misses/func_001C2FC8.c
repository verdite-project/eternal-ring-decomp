/*
 * func_001C2FC8 (0x1C2FC8): exact, blocked by rule; waits on func_001C2448.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_001C2FC8(void) {
    char path[0x80];

    if (mc_save_work.slot_to_dir[mc_save_work.active_slot] == -1) {
        sprintf(path, "%s%02d", "/BISLUS-20015", mc_save_work.active_slot);
        return sceMcMkdir(mc_save_work.port, mc_save_work.slot, path);
    }
}
