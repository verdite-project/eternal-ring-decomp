#include "common.h"
#include "game/script.h"
#include "game/core.h"

void ScriptOp_OpenMenu(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.menu_request = 1;
        cmd->step = 0x1;
    }

    if (game_work_state.menu_request == 0) {
        cmd->opcode = 0;
    }
}
