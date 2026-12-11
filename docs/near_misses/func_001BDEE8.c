/*
 * func_001BDEE8 (0x1BDEE8): near 10.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
u32 *func_001BDEE8(ScriptVm *vm, u32 *code) {
    u32 word = *code++;
    s32 count = word & 0xFFFF;
    u32 opcode = word >> 16;
    s32 slot = func_001BCF68(vm);
    ScriptArg *arg;

    vm->cmds[slot].opcode = opcode;
    for (arg = vm->cmds[slot].args; count != 0; count--) {
        func_001BDAC0(vm, code, arg);
        code += 2;
        arg++;
    }

    Script_FillWords(&vm->cmds[slot].step, 8, 0);
    return code;
}
