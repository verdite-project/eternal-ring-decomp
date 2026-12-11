/*
 * func_001BFAC8 (0x1BFAC8): near 16 of 251.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001BFAC8.headers.diff.
 */
/* The script command that turns the player's view toward a point. */
#include "common.h"
#include "game/script.h"
#include "game/core.h"
#include "game/math.h"
#include "game_work.h"

void func_001BFAC8(ScriptCmd *cmd) {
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
        player_render_work.look_at.unk_01 = 2;
        player_render_work.look_at.unk_03 = 1;
        player_render_work.look_at.unk_00 = 1;
        player_render_work.look_at.unk_02 = 1;
        player_render_work.look_at.unk_10[0] = game_camera.pos[0];
        player_render_work.look_at.unk_10[1] = game_camera.pos[1];
        player_render_work.look_at.unk_10[2] = game_camera.pos[2];
        player_render_work.look_at.unk_08 = 0.1f;
        player_render_work.look_at.target_pos[0] = floats->args[0].value;
        player_render_work.look_at.unk_38 = ints->args[4].value;
        player_render_work.look_at.target_pos[1] = floats->args[1].value;
        player_render_work.look_at.target_pos[3] = 1.0f;
        player_render_work.look_at.target_pos[2] = floats->args[2].value;
        player_render_work.look_at.unk_30 = 0.0f;
        player_render_work.look_at.unk_0C = 0.0f;
        player_render_work.look_at.unk_34 = floats->args[3].value = DEG_TO_RAD(floats->args[3].value);
        player_render_work.look_at.unk_01 = 4;
        work->prev_pitch = game_camera.rot[0];
        work->frame++;
        work->prev_yaw = game_camera.rot[1];
        return;
    }

    yaw = Vec_AngleXZ(game_camera.pos, player_render_work.look_at.target_pos);
    pitch_diff = Vec_AnglePitch(game_camera.pos, player_render_work.look_at.target_pos)
                 - game_camera.rot[0];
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

    if (turn < player_render_work.look_at.unk_34
                       * (f32)((player_render_work.look_at.unk_38 * player_render_work.look_at.unk_38
                                + player_render_work.look_at.unk_38)
                               / 2)
        && player_render_work.look_at.unk_34 < player_render_work.look_at.unk_0C) {
        player_render_work.look_at.unk_0C -= player_render_work.look_at.unk_34;
    }
    if (!(player_render_work.look_at.unk_38 < work->frame)) {
        player_render_work.look_at.unk_0C += player_render_work.look_at.unk_34;
    }
    if (player_render_work.look_at.unk_0C < player_render_work.look_at.unk_30) {
        player_render_work.look_at.unk_0C = player_render_work.look_at.unk_30;
    }
    work->frame++;
    work->prev_pitch = turn;

    if (yaw_abs < 0.02f) {
        if (pitch_diff < 0.02f) {
            player_render_work.look_at.unk_00 = 0;
            player_render_work.look_at.unk_02 = 0;
            player_render_work.look_at.unk_03 = 0;
            cmd->opcode = 0;
        }
    } else if (6.26f < yaw_abs && pitch_diff < 0.02f) {
        player_render_work.look_at.unk_00 = 0;
        player_render_work.look_at.unk_02 = 0;
        player_render_work.look_at.unk_03 = 0;
        player_render_work.look_at.unk_01 = 0;
        cmd->opcode = 0;
    }

    if (turn < 0.02f) {
        work->near_frames++;
        if (work->near_frames >= 301) {
            player_render_work.look_at.unk_00 = 0;
            player_render_work.look_at.unk_02 = 0;
            player_render_work.look_at.unk_03 = 0;
            player_render_work.look_at.unk_01 = 0;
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
        player_render_work.look_at.unk_00 = 0;
        player_render_work.look_at.unk_02 = 0;
        player_render_work.look_at.unk_03 = 0;
        player_render_work.look_at.unk_01 = 0;
        cmd->opcode = 0;
    }

    work->total_frames++;
    if (work->total_frames >= 2400) {
        player_render_work.look_at.unk_00 = 0;
        player_render_work.look_at.unk_02 = 0;
        player_render_work.look_at.unk_03 = 0;
        player_render_work.look_at.unk_01 = 0;
        cmd->opcode = 0;
    }

    work->prev_pitch = game_camera.rot[0];
    work->prev_yaw = game_camera.rot[1];
}
