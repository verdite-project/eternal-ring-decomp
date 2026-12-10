#include "script/event_ops.h"
#include "game/libdev.h"
#include "game/effect.h"
#include "game/script.h"

void script_op_nop(ScriptCmd *cmd) {}

void script_op_wait(ScriptCmd *cmd) {
    cmd->args[0].value.as_s32 -= 1;
    if (cmd->args[0].value.as_s32 <= 0) {
        cmd->opcode = 0;
    }
}

void script_op_run_async_task(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        cmd->step = 1;
        cmd->state = func_001BCE20(cmd->args[0].value.as_s32, 0);
        if (cmd->args[1].value.as_s32 == 1) {
            cmd->opcode = 0;
        }
    } else if (script_vm_is_active(cmd->state) == 0) {
        cmd->opcode = 0;
    }
}

void script_op_reset_state(ScriptCmd *cmd) {
    D_0034B6E0.state = 0;
    D_0034B6E0.busy = 0;
    func_0017BC40();
    cmd->opcode = 0;
}
