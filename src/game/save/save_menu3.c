/* Scripted actor motion event opcode handler. */
#include "common.h"
#include "save/save_menu.h"
#include "game/core.h"

void script_op_set_actor_motion(ScriptMenuCmd *cmd) {
    func_00110C00(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32, 0);
    cmd->active = 0;
}
