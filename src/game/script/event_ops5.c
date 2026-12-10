#include "script/event_ops.h"
#include "game/script.h"
#include "game/gfx.h"

void script_op_wait_entity_done(ScriptOpContext *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);

    func_001132B0(entity);
    if (tex_ops_c_is_anim_finished(entity) != 0) {
        cmd->active = 0;
    }
}

void script_op_enable_flag(ScriptOpContext *cmd) {
    D_001FFAA4[0] = 1;
    cmd->active = 0;
}

void script_op_disable_flag(ScriptOpContext *cmd) {
    D_001FFAA4[0] = 0;
    cmd->active = 0;
}
