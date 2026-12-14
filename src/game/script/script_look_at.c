#include "common.h"
#include "game/core.h"
#include "game/math.h"
#include "game/script.h"
#include "game_work.h"

void ScriptOp_TurnViewToPoint(ScriptCmd *cmd) {
    ScriptWorkLookAt *work = SCRIPT_CMD_WORK(cmd, ScriptWorkLookAt);
    ScriptCmdInts *ints = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ScriptCmdFloats *floats = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);
    f32 yaw;
    f32 pitch_diff;
    f32 yaw_abs;
    f32 turn;
    f32 pitch_moved;
    f32 yaw_moved;

    if (work->frame == 0) {
        player_render_work.cam_path.mode = 2;
        player_render_work.cam_path.active = 1;
        player_render_work.cam_path.unk_03 = 1;
        player_render_work.cam_path.look_active = 1;
        player_render_work.cam_path.target[0] = game_camera.pos[0];
        player_render_work.cam_path.target[1] = game_camera.pos[1];
        player_render_work.cam_path.target[2] = game_camera.pos[2];
        player_render_work.cam_path.speed = 0.1f;
        player_render_work.cam_path.look_at[0] = floats->args[0].value;
        player_render_work.cam_path.turn_ramp = ints->args[4].value;
        player_render_work.cam_path.look_at[1] = floats->args[1].value;
        player_render_work.cam_path.look_at[2] = floats->args[2].value;
        player_render_work.cam_path.look_at[3] = 1.0f;
        player_render_work.cam_path.turn_speed_min = 0.0f;
        player_render_work.cam_path.turn_speed = 0.0f;
        player_render_work.cam_path.turn_accel = floats->args[3].value =
                DEG_TO_RAD(floats->args[3].value);
        player_render_work.cam_path.mode = 4;
        work->prev_pitch = game_camera.rot[0];
        work->prev_yaw = game_camera.rot[1];
        work->frame++;

        return;
    }

    yaw = Vec_AngleXZ(game_camera.pos, player_render_work.cam_path.look_at);
    pitch_diff = Vec_AnglePitch(game_camera.pos, player_render_work.cam_path.look_at) -
                 game_camera.rot[0];
    if (!(pitch_diff > 0.0f)) {
        pitch_diff = -pitch_diff;
    }

    yaw -= game_camera.rot[1];
    yaw_abs = yaw;
    if (!(yaw_abs > 0.0f)) {
        yaw_abs = -yaw_abs;
    }

    if (yaw_abs >= PI) {
        if (yaw < -0.0f) {
            turn = yaw + TWO_PI;
        } else {
            turn = TWO_PI - yaw;
        }
    } else {
        turn = yaw_abs;
    }

    if (turn < player_render_work.cam_path.turn_accel *
                            (f32)((player_render_work.cam_path.turn_ramp *
                                                  player_render_work.cam_path.turn_ramp +
                                          player_render_work.cam_path.turn_ramp) /
                                    2) &&
            player_render_work.cam_path.turn_accel < player_render_work.cam_path.turn_speed) {
        player_render_work.cam_path.turn_speed -= player_render_work.cam_path.turn_accel;
    }

    if (!(player_render_work.cam_path.turn_ramp < work->frame)) {
        player_render_work.cam_path.turn_speed += player_render_work.cam_path.turn_accel;
    }

    if (player_render_work.cam_path.turn_speed < player_render_work.cam_path.turn_speed_min) {
        player_render_work.cam_path.turn_speed = player_render_work.cam_path.turn_speed_min;
    }

    work->frame++;
    work->prev_pitch = turn;
    if (yaw_abs < 0.02f) {
        if (pitch_diff < 0.02f) {
            player_render_work.cam_path.active = 0;
            player_render_work.cam_path.look_active = 0;
            player_render_work.cam_path.unk_03 = 0;
            cmd->opcode = 0;
        }
    } else if (6.26f < yaw_abs && pitch_diff < 0.02f) {
        player_render_work.cam_path.active = 0;
        player_render_work.cam_path.look_active = 0;
        player_render_work.cam_path.unk_03 = 0;
        player_render_work.cam_path.mode = 0;
        cmd->opcode = 0;
    }

    if (turn < 0.02f) {
        work->near_frames++;
        if (work->near_frames >= 301) {
            player_render_work.cam_path.active = 0;
            player_render_work.cam_path.look_active = 0;
            player_render_work.cam_path.unk_03 = 0;
            player_render_work.cam_path.mode = 0;
            cmd->opcode = 0;
        }
    }

    pitch_moved = work->prev_pitch - game_camera.rot[0];
    yaw_moved = work->prev_yaw - game_camera.rot[1];
    if (!(pitch_moved > 0.0f)) {
        pitch_moved = -pitch_moved;
    }

    if (!(yaw_moved > 0.0f)) {
        yaw_moved = -yaw_moved;
    }

    if (pitch_moved < 0.02f || 6.26f < pitch_moved) {
        work->stall_frames++;
    }

    if (yaw_moved < 0.02f || 6.26f < yaw_moved) {
        work->stall_frames++;
    }

    if (work->stall_frames >= 600) {
        player_render_work.cam_path.active = 0;
        player_render_work.cam_path.look_active = 0;
        player_render_work.cam_path.unk_03 = 0;
        player_render_work.cam_path.mode = 0;
        cmd->opcode = 0;
    }

    work->total_frames++;
    if (work->total_frames >= 2400) {
        player_render_work.cam_path.active = 0;
        player_render_work.cam_path.look_active = 0;
        player_render_work.cam_path.unk_03 = 0;
        player_render_work.cam_path.mode = 0;
        cmd->opcode = 0;
    }

    work->prev_pitch = game_camera.rot[0];
    work->prev_yaw = game_camera.rot[1];
}
