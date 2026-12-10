#include "common.h"
#include "game/core.h"
#include "game/script.h"

/* Script commands that start the full-screen fade (GameWork.fade_mode 2 or 1, step args[0])
 * and wait until it reaches 0xFF. */

void func_001BE8A8(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 2;
        game_work_state.fade_level = 0;
        game_work_state.fade_speed = cmd->args[0].value.as_u8;
        cmd->step = 1;
    }

    if (game_work_state.fade_level >= 0xFF) {
        cmd->opcode = 0;
    }
}

void func_001BE8F8(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 1;
        game_work_state.fade_level = 0;
        game_work_state.fade_speed = cmd->args[0].value.as_u8;
        cmd->step = 1;
    }

    if (game_work_state.fade_level >= 0xFF) {
        cmd->opcode = 0;
    }
}
