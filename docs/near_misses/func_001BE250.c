/*
 * func_001BE250 (0x1BE250): near 9.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_001BE250(ScriptCmd *cmd) {
    u16 i;
    s32 j;

    for (i = 0; i < 24; i++) {
        script_vm_contexts[i].script_id = 0;
        for (j = 15; j >= 0; j--) {
            script_vm_contexts[i].cmds[j].opcode = 0;
        }
    }

    cmd->opcode = 0;
}
