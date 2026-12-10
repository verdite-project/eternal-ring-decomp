#include "common.h"
#include "game/script.h"
#include "game/core.h"
#include "include_asm.h"

/* Retail calls the writer without its prototype in scope: the f32 result goes over as a
   double. */
extern void save_w32_j_write_target_f32(ScriptArg *target, f64 value);

void func_001BF5E8(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 4;
        game_work_state.fade_level = 0;
        game_work_state.fade_speed = cmd->args[0].value.as_u8;
        cmd->step = 1;
    }

    if (game_work_state.fade_level >= 0xFF) {
        cmd->opcode = 0;
    }
}

void func_001BF638(ScriptCmd *cmd) {
    if (cmd->step == 0) {
        game_work_state.fade_mode = 5;
        game_work_state.fade_level = 0;
        game_work_state.fade_speed = cmd->args[0].value.as_u8;
        cmd->step = 1;
    }

    if (game_work_state.fade_level >= 0xFF) {
        cmd->opcode = 0;
    }
}

void ScriptOp_GetCameraDistanceSq(ScriptCmd *cmd) {
    f32 delta[4];

    delta[0] = cmd->args[0].value.as_f32 - game_camera.pos[0];
    delta[2] = cmd->args[2].value.as_f32 - game_camera.pos[2];
    /* retail calls the writer without its prototype: the result goes over as a double */
    CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
            &cmd->args[3], delta[0] * delta[0] + delta[2] * delta[2]);
    cmd->opcode = 0;
}

INCLUDE_ASM(func_001BF700);
