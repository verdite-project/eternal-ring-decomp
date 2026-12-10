#include "common.h"
#include "game/core.h"
#include "game/script.h"

/* The script command that takes the fade colour (script_op_fade_color_lerp) back to zero. */

void Script_ClearFadeColor(ScriptCmd *cmd) {
    ScriptWorkFadeColor *work = SCRIPT_CMD_WORK(cmd, ScriptWorkFadeColor);

    if (work->from_a == 0) {
        work->from_a = game_work_state.unk_21D;
        work->from_b = game_work_state.unk_21E;
    }

    work->step++;
    game_work_state.unk_21D =
            (work->from_a * (cmd->args[0].value.as_s32 - work->step)) / cmd->args[0].value.as_s32;
    game_work_state.unk_21E =
            (work->from_b * (cmd->args[0].value.as_s32 - work->step)) / cmd->args[0].value.as_s32;
    if (work->step >= cmd->args[0].value.as_s32) {
        game_work_state.unk_21C = 0;
        cmd->opcode = 0;
    }
}
