#include "common.h"
#include "game/script.h"
#include "game/save.h"
#include "sdk/math.h"

void ScriptOp_AimCameraAtEntity(ScriptCmd *cmd) {
    ModelInstance *entity;

    if (!(cmd->step & 1)) {
        cmd->step = 0;
        entity = script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
        if (entity == NULL) {
            cmd->opcode = 0;

            return;
        }

        if (ScriptCameraAim_Start(cmd, entity->pos[0] - game_camera.pos[0],
                    entity->pos[1] - cmd->args[2].value.as_f32 - game_camera.pos[1],
                    entity->pos[2] - game_camera.pos[2])) {
            return;
        }
    }

    ScriptCameraAim_Step(cmd);
}

s32 ScriptCameraAim_Start(ScriptCmd *cmd, f32 delta_x, f32 delta_y, f32 delta_z) {
    ScriptWorkCameraAim *work = SCRIPT_CMD_WORK(cmd, ScriptWorkCameraAim);
    f32 pitch;
    f32 yaw;
    f32 dist;
    f32 speed;

    if (cmd->args[3].value.as_f32 == 0.0f) {
        goto done;
    }

    game_camera.rot[0] -= (f32)(s32)(game_camera.rot[0] / TWO_PI) * TWO_PI;
    game_camera.rot[1] -= (f32)(s32)(game_camera.rot[1] / TWO_PI) * TWO_PI;
    pitch = atan2f(-delta_y, sqrtf(delta_x * delta_x + delta_z * delta_z));
    work->step_pitch = pitch;
    work->target_pitch = pitch;
    work->step_pitch = pitch - game_camera.rot[0];
    work->step_pitch -=
            (work->step_pitch > PI) ? TWO_PI : ((work->step_pitch < -PI) ? -TWO_PI : 0.0f);
    yaw = atan2f(-delta_x, -delta_z);
    work->step_yaw = yaw;
    work->target_yaw = yaw;
    work->step_yaw = yaw - game_camera.rot[1];
    work->step_yaw -= (work->step_yaw > PI) ? TWO_PI : ((work->step_yaw < -PI) ? -TWO_PI : 0.0f);
    dist = sqrtf(work->step_pitch * work->step_pitch + work->step_yaw * work->step_yaw);
    speed = save_ui_a_deg_to_rad(cmd->args[3].value.as_f32);
    cmd->args[3].value.as_f32 = speed;
    if (dist <= TWO_PI / 1024.0f) {
done:
        cmd->opcode = 0;

        return 1;
    }

    work->step_pitch = speed * work->step_pitch / dist;
    work->step_yaw = speed * work->step_yaw / dist;
    work->timer = 0;
    if (cmd->args[4].value.as_s32 < 2) {
        cmd->args[4].value.as_s32 = 1;
    }

    work->step |= 1;

    return 0;
}

void ScriptCameraAim_Step(ScriptCmd *cmd) {
    ScriptWorkCameraAim *work = SCRIPT_CMD_WORK(cmd, ScriptWorkCameraAim);
    s32 frames = cmd->args[4].value.as_s32;

    work->timer++;
    if (work->timer < frames) {
        f32 ratio;

        if (frames <= 0) {
            cmd->opcode = 0;

            return;
        }

        ratio = (f32)work->timer / (f32)frames;
        game_camera.rot[0] += work->step_pitch * ratio;
        game_camera.rot[1] += work->step_yaw * ratio;
    } else {
        game_camera.rot[0] += work->step_pitch;
        game_camera.rot[1] += work->step_yaw;
    }

    if (ScriptCameraAim_GetRemainingSq(cmd) <=
            cmd->args[3].value.as_f32 * cmd->args[3].value.as_f32) {
        cmd->opcode = 0;
        game_camera.rot[0] = work->target_pitch;
        game_camera.rot[1] = work->target_yaw;
    } else if (work->timer >= 0x4B0) {
        cmd->opcode = 0;
    }
}
