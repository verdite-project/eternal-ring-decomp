/* Scripted fog range event opcode handlers. */
#include "common.h"
#include "save/save_menu.h"
#include "game/math.h"
#include "game_work.h"

void script_op_set_fog_range(ScriptCmd *cmd) {
    StageFog *fog = &stage_control->fog;

    cmd->opcode = 0;
    fog->fog_near = cmd->args[0].value.as_f32;
    fog->fog_far = cmd->args[1].value.as_f32;
}

void script_op_reset_fog_range(ScriptCmd *cmd) {
    Vector_Copy(stage_control->fog.fog_vec, stage_loaded_fog_vec);
    cmd->opcode = 0;
}
