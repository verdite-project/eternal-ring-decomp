/*
 * func_001BCF68 (0x1BCF68): exact, blocked by rule.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_001BCF68(ScriptVm *vm) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (vm->cmds[i].opcode == 0) {
            return i;
        }
    }

    if (i == 16) {
        D_001FF991[0] = 1;
        return 0;
    }
}
