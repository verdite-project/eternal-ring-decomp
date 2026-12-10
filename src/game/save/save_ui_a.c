/* Scripted camera look-at position opcode handler. */
#include "common.h"
#include "save/save_ui_a.h"
#include "game/script.h"

void save_ui_a_camera_look_at_pos(ScriptCmd *cmd) {
    if ((cmd->step & 1) ||
            !ScriptCameraAim_Start(cmd, cmd->args[0].value.as_f32 - game_camera.pos[0],
                    cmd->args[1].value.as_f32 - game_camera.pos[1],
                    cmd->args[2].value.as_f32 - game_camera.pos[2])) {
        ScriptCameraAim_Step(cmd);
    }
}
