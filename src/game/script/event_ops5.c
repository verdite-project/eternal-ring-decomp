#include "script/event_ops.h"
#include "game/script.h"
#include "game/gfx.h"

void script_op_wait_entity_done(ScriptCmd *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);

    ModelAnim_StepActiveClip(entity);
    if (tex_ops_c_is_anim_finished(entity) != 0) {
        cmd->opcode = 0;
    }
}

void script_op_enable_flag(ScriptCmd *cmd) {
    D_001FFAA4[0] = 1;
    cmd->opcode = 0;
}

void script_op_disable_flag(ScriptCmd *cmd) {
    D_001FFAA4[0] = 0;
    cmd->opcode = 0;
}
