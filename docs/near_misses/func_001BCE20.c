/*
 * func_001BCE20 (0x1BCE20): near 9 of 73.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_001BCE20(s32 script_id, s32 target) {
    u8 reserved[0x50]; /* unused: retail reserves the stack space */
    ScriptVm *vm = NULL;
    u32 i;
    u32 word;
    u32 arg;
    u32 j;

    (void)reserved;
    for (i = 0; i < 24; i++) {
        if (script_vm_contexts[i].script_id == 0) {
            vm = &script_vm_contexts[i];
            break;
        }
    }

    if (vm == NULL) {
        D_001FF990[0] = 1;
        return 0;
    }

    vm->target = target;
    vm->script_id = script_id;
    vm->code = D_0035C550;
    while (1) {
        word = *vm->code;
        arg = word & 0xFFFF;
        if ((word >> 16) == 0x190 && arg == script_id) {
            break;
        }
        vm->code = script_vm_skip_op(vm->code);
    }

    for (j = 0; j < 16; j++) {
        vm->cmds[j].opcode = 0;
    }

    return i;
}
