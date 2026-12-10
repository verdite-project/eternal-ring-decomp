/* Scripted clock pause opcode. */
#include "common.h"
#include "save/save_w32_i.h"
#include "core/game.h"

void save_w32_i_set_clock_pause(ScriptCmd *cmd) {
    D_001FFAA3[0] = cmd->args[0].value.as_u8;
    game_clock_state.frames -= 1;
    cmd->opcode = 0;
}
