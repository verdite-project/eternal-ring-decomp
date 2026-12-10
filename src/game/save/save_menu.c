/* Scripted fog range event opcode handlers. */
#include "common.h"
#include "save/save_menu.h"
#include "game/math.h"
#include "game_work.h"

void script_op_set_fog_range(ScriptMenuCmd *cmd) {
    StageFog *fog = &stage_control->fog;

    cmd->active = 0;
    fog->fog_near = cmd->slots[0].value.as_f32;
    fog->fog_far = cmd->slots[1].value.as_f32;
}

void script_op_reset_fog_range(ScriptMenuCmd *cmd) {
    Vector_Copy(stage_control->fog.fog_vec, D_001FF310);
    cmd->active = 0;
}
