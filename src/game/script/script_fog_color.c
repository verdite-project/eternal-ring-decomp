#include "common.h"
#include "game_work.h"
#include "game/gfx.h"
#include "game/script.h"

/* The script command that sets the fog colour: the GS clear colour of both frame buffers in both
 * contexts and the stage fog colour. */

void Script_SetFogColor(ScriptCmd *cmd) {
    ScriptCmdFloats *fargs = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);
    StageSettings *fog = &stage_control->settings;

    game_dbuff_clear_rgbaq[0] = (u64)fargs->args[0].value | ((u64)fargs->args[1].value << 8) |
                                ((u64)fargs->args[2].value << 16) | ((u64)0x80 << 24) |
                                ((u64)1 << 32);
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] =
            (u64)fargs->args[0].value | ((u64)fargs->args[1].value << 8) |
            ((u64)fargs->args[2].value << 16) | ((u64)0x80 << 24) | ((u64)1 << 32);
    game_dbuff_context2_clear_rgbaq[0] =
            (u64)fargs->args[0].value | ((u64)fargs->args[1].value << 8) |
            ((u64)fargs->args[2].value << 16) | ((u64)0x80 << 24) | ((u64)1 << 32);
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] =
            (u64)fargs->args[0].value | ((u64)fargs->args[1].value << 8) |
            ((u64)fargs->args[2].value << 16) | ((u64)0x80 << 24) | ((u64)1 << 32);
    fog->fog_red = fargs->args[0].value;
    fog->fog_green = fargs->args[1].value;
    fog->fog_blue = fargs->args[2].value;
    cmd->opcode = 0;
}
