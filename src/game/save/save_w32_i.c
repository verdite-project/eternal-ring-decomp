/* Scripted math and camera anchor opcodes. */
#include "common.h"
#include "save/save_w32_i.h"
#include "game/math.h"
#include "sdk/math.h"

void save_w32_i_clear_active(ScriptCmd *cmd) {
    cmd->opcode = 0;
}

void save_w32_i_eval_atan2(ScriptCmd *cmd) {
    /* retail called this without a prototype: the float goes over as a double */
    CALL_UNPROTOTYPED(void, save_w32_j_write_target_f32, (ScriptArg *, f64))(
            &cmd->args[2], atan2f(cmd->args[0].value.as_f32, cmd->args[1].value.as_f32));
    cmd->opcode = 0;
}

void save_w32_i_project_screen(ScriptCmd *cmd) {
    f32 world_pos[4];
    s32 screen_out[4];

    world_pos[0] = cmd->args[0].value.as_f32;
    world_pos[1] = cmd->args[1].value.as_f32;
    world_pos[2] = cmd->args[2].value.as_f32;
    Vu0_ProjectWorldToScreen(world_pos, screen_out);
    save_w32_j_write_target_s32(&cmd->args[3], screen_out[0]);
    save_w32_j_write_target_s32(&cmd->args[4], screen_out[1]);
    save_w32_j_write_target_s32(&cmd->args[5], screen_out[2]);
    cmd->opcode = 0;
}

void save_w32_i_set_camera_anchor(ScriptCmd *cmd) {
    save_camera_anchor.active_flag = cmd->args[0].value.as_s32;
    save_camera_anchor.mode_flag = cmd->args[6].value.as_u8;
    save_camera_anchor.vec0[0] = cmd->args[1].value.as_f32;
    save_camera_anchor.vec0[1] = cmd->args[2].value.as_f32;
    save_camera_anchor.vec0[2] = cmd->args[3].value.as_f32;
    save_camera_anchor.vec1[0] = cmd->args[4].value.as_f32;
    save_camera_anchor.vec1[1] = cmd->args[5].value.as_f32;
    game_work_state.cam_anchor_flag_a = 1;
    game_work_state.cam_anchor_flag_b = 1;
    cmd->opcode = 0;
}
