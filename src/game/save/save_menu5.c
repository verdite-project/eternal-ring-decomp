/* Scripted controller rumble event opcode handler. */
#include "common.h"
#include "save/save_menu.h"

void script_op_set_rumble(ScriptCmd *cmd) {
    if (cmd->args[1].value.as_s32 >= 0x20) {
        cmd->args[1].value.as_s32 = 0x20;
    }

    cmd->opcode = 0;
    player_render_work.rumble_power = cmd->args[0].value.as_u16;
    player_render_work.rumble_timer = cmd->args[1].value.as_u16;
}
