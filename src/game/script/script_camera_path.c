#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/math.h"
#include "game/script.h"

/* The script command that moves the camera to a point along CameraPath (PlayerRenderWork),
 * turning it towards the point or the look-at target; it gives up after 600 nearly still frames. */

void Script_MoveCameraTo(ScriptCmd *cmd) {
    ScriptCmdFloats *fargs = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);
    ScriptCmdInts *iargs = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ScriptWorkCameraPath *work = SCRIPT_CMD_WORK(cmd, ScriptWorkCameraPath);
    f32 dx;
    f32 dz;
    f32 dist;
    f32 yaw;
    f32 pitch;
    f32 abs_diff;
    f32 turn;
    s32 n;

    if (work->step == 0) {
        player_render_work.cam_path.active = 1;
        player_render_work.cam_path.target[0] = fargs->args[0].value;
        player_render_work.cam_path.target[1] = fargs->args[1].value;
        player_render_work.cam_path.target[2] = fargs->args[2].value;
        player_render_work.cam_path.speed = fargs->args[3].value;
        if (player_render_work.cam_path.look_active == 0) {
            player_render_work.cam_path.turn_speed = fargs->args[6].value;
            player_render_work.cam_path.turn_ramp = iargs->args[8].value;
            player_render_work.cam_path.turn_speed_min = fargs->args[6].value;
            player_render_work.cam_path.turn_accel = fargs->args[7].value;
        }

        player_render_work.cam_path.unk_03 = 0;
        player_render_work.cam_path.mode = cmd->args[9].value.as_u8;
        work->step++;

        return;
    }

    dx = game_camera.pos[0] - work->prev_pos[0];
    dx = (dx > 0.0f) ? dx : -dx;
    dz = game_camera.pos[2] - work->prev_pos[2];
    dz = (dz > 0.0f) ? dz : -dz;
    if (dx < 2.0f || dz < 2.0f) {
        work->stuck++;
    }

    if (work->stuck >= 601) {
        player_render_work.cam_path.active = 0;
        player_render_work.cam_path.look_active = 0;
        cmd->opcode = 0;
    }

    dist = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_path.target);
    n = iargs->args[5].value;
    if (dist < fargs->args[4].value * (f32)((n * n + n) / 2)) {
        if (fargs->args[4].value < player_render_work.cam_path.speed) {
            player_render_work.cam_path.speed -= fargs->args[4].value;
        }
    }

    if (work->step <= iargs->args[5].value) {
        player_render_work.cam_path.speed += fargs->args[4].value;
    }

    if (player_render_work.cam_path.speed < fargs->args[3].value) {
        player_render_work.cam_path.speed = fargs->args[3].value;
    }

    if (player_render_work.cam_path.look_active != 0) {
        yaw = Vec_AngleXZ(game_camera.pos, player_render_work.cam_path.look_at);
        pitch = Vec_AnglePitch(game_camera.pos, player_render_work.cam_path.look_at) -
                game_camera.rot[0];
        pitch = (pitch > 0.0f) ? pitch : -pitch;
    } else {
        yaw = Vec_AngleXZ(game_camera.pos, player_render_work.cam_path.target);
    }

    yaw -= game_camera.rot[1];
    abs_diff = (yaw > 0.0f) ? yaw : -yaw;
    if (abs_diff >= PI) {
        if (yaw < D_0035C384[0]) {
            turn = yaw + TWO_PI;
        } else {
            turn = TWO_PI - yaw;
        }
    } else {
        turn = abs_diff;
    }

    n = player_render_work.cam_path.turn_ramp;
    if (turn < player_render_work.cam_path.turn_accel * (f32)((n * n + n) / 2)) {
        if (player_render_work.cam_path.turn_accel < player_render_work.cam_path.turn_speed) {
            player_render_work.cam_path.turn_speed -= player_render_work.cam_path.turn_accel;
        }
    }

    if (work->step <= player_render_work.cam_path.turn_ramp) {
        player_render_work.cam_path.turn_speed += player_render_work.cam_path.turn_accel;
    }

    if (player_render_work.cam_path.turn_speed < player_render_work.cam_path.turn_speed_min) {
        player_render_work.cam_path.turn_speed = player_render_work.cam_path.turn_speed_min;
    }

    work->prev_pos[0] = turn;
    work->step++;
    if (dist < 1.0f) {
        if (player_render_work.cam_path.look_active == 0) {
            player_render_work.cam_path.active = 0;
            player_render_work.cam_path.look_active = 0;
            cmd->opcode = 0;
        } else if ((abs_diff < 0.01f || 6.283f < abs_diff) && pitch < 0.02f) {
            player_render_work.cam_path.active = 0;
            player_render_work.cam_path.look_active = 0;
            cmd->opcode = 0;
        }
    }

    work->prev_pos[0] = game_camera.pos[0];
    work->prev_pos[1] = game_camera.pos[1];
    work->prev_pos[2] = game_camera.pos[2];
}
