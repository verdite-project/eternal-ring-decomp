/* Scripted clock pause opcode. */
#include "common.h"
#include "save/save_w32_i.h"
#include "core/game.h"

void save_w32_i_set_clock_pause(SaveW32ICmd *cmd) {
    D_001FFAA3[0] = cmd->slots[0].value.as_u8;
    game_clock_state.frames -= 1;
    cmd->active = 0;
}
