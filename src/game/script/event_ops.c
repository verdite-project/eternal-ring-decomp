#include "script/event_ops.h"
#include "game/libdev.h"
#include "game/effect.h"
#include "game/script.h"

void script_op_nop(ScriptOpContext *cmd) {}

void script_op_wait(ScriptOpContext *cmd) {
    cmd->slots[0].value.as_s32 -= 1;
    if (cmd->slots[0].value.as_s32 <= 0) {
        cmd->active = 0;
    }
}

void script_op_run_async_task(ScriptOpContext *cmd) {
    if (cmd->step == 0) {
        cmd->step = 1;
        cmd->handle = func_001BCE20(cmd->slots[0].value.as_s32, 0);
        if (cmd->slots[1].value.as_s32 == 1) {
            cmd->active = 0;
        }
    } else if (script_vm_is_active(cmd->handle) == 0) {
        cmd->active = 0;
    }
}

void script_op_reset_state(ScriptOpContext *cmd) {
    D_0034B6E0.state = 0;
    D_0034B6E0.busy = 0;
    func_0017BC40();
    cmd->active = 0;
}
