/*
 * func_001BD158 (0x1BD158): near 11.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_001BD158(ScriptVm *vm) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < 16; i++) {
        s32 opcode = vm->cmds[i].opcode;

        if (opcode != 0) {
            if (!(opcode & 0x8000)) {
                if (opcode >= 0xC8) {
                    D_0034CE30[opcode - 0xC8](&vm->cmds[i]);
                } else if (opcode >= 0x64) {
                    D_0034CCA0[opcode - 0x64](&vm->cmds[i]);
                } else {
                    D_0034CA10[opcode](&vm->cmds[i]);
                }
            }

            count++;
        }
    }

    return count;
}
