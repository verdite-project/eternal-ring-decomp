#include "script/event_ops.h"
#include "game/gfx.h"
#include "game/script.h"

void script_op_stop(ScriptCmd *cmd) {
    cmd->opcode = 0;
}

void script_op_set_entity_state(ScriptCmd *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);

    tex_ops_a_select_anim_slot((s32)entity, cmd->args[2].value.as_s32);
    cmd->opcode = 0;
}
