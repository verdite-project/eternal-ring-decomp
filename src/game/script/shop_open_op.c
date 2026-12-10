#include "common.h"
#include "game/script.h"
#include "game/core.h"

void ScriptOp_OpenShop(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.menu_request = 0xA;
        cmd->step = 0xA;
    }

    if (game_work_state.menu_request == 0) {
        cmd->opcode = 0;
    }
}
