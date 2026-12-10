#include "common.h"
#include "game/gfx.h"
#include "game/script.h"

/* A script command that runs ModelAnim_StepActiveClip on a target entity for args[2] frames. */

void func_001BE7E8(ScriptCmd *cmd) {
    /* retail called it without a prototype: the int return decides the registers */
    CALL_UNPROTOTYPED(s32, ModelAnim_StepActiveClip, (ModelInstance *))(
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32));
    if (--cmd->args[2].value.as_s32 <= 0) {
        cmd->opcode = 0;
    }
}
