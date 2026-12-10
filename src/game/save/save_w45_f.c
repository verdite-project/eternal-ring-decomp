/* Scripted projection matrix FOV scale setter. */
#include "common.h"
#include "save/save_w45_f.h"

void save_w45_f_set_fov_scale(ScriptCmd *cmd) {
    D_001FF100[0] = cmd->args[0].value.as_f32;
    cmd->opcode = 0;
    D_001FF100[5] = cmd->args[0].value.as_f32 * 0.5f;
}
