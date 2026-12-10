#include "common.h"
#include "game/script.h"
#include "game/gfx.h"
#include "game/save.h"
#include "sdk/math.h"
#include "include_asm.h"

f32 ScriptCameraAim_GetRemainingSq(ScriptCmd *cmd) {
    ScriptWorkCameraAim *work = SCRIPT_CMD_WORK(cmd, ScriptWorkCameraAim);
    f32 pitch = work->target_pitch - game_camera.rot[0];
    f32 yaw;

    pitch -= (pitch > PI) ? TWO_PI : ((pitch < -PI) ? -TWO_PI : 0.0f);
    yaw = work->target_yaw - game_camera.rot[1];
    yaw -= (yaw > PI) ? TWO_PI : ((yaw < -PI) ? -TWO_PI : 0.0f);

    return pitch * pitch + yaw * yaw;
}

void ScriptOp_MoveEntityBy(ScriptCmd *cmd) {
    ScriptCmdInts *ints = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ScriptCmdFloats *floats = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);
    ModelInstance *entity = script_get_target_entity(ints->args[0].value, ints->args[1].value);

    if (entity != NULL) {
        entity->pos[0] += floats->args[2].value;
        entity->pos[1] += floats->args[3].value;
        entity->pos[2] += floats->args[4].value;
        if (ints->args[6].value & 0xF) {
            ModelAnim_StepActiveClip(entity);
        }

        ints->args[5].value--;
        if (ints->args[5].value != 0) {
            return;
        }
    }

    cmd->opcode = 0;
}

void ScriptOp_WalkEntityToPoint(ScriptCmd *cmd) {
    ScriptWorkTurn *work = SCRIPT_CMD_WORK(cmd, ScriptWorkTurn);
    ScriptCmdInts *ints = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ScriptCmdFloats *floats = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);
    ModelInstance *entity;
    f32 target;
    f32 delta;
    f32 turn;
    f32 walk;
    f32 rot;
    f32 dz;
    f32 dx;

    if (!(work->step & 1)) {
        work->timer = 0;
        work->duration = ints->args[6].value;
        work->step |= 1;
        floats->args[5].value = save_ui_a_deg_to_rad(floats->args[5].value);
    }

    entity = script_get_target_entity(ints->args[0].value, ints->args[1].value);
    if (entity == NULL) {
        goto done;
    }

    target = atan2f(
            -(floats->args[8].value - entity->pos[0]), -(floats->args[9].value - entity->pos[2]));
    work->remaining_yaw = target;
    work->target_yaw = target;
    delta = target - entity->rot[1];
    work->remaining_yaw = delta;
    delta -= (delta > PI) ? TWO_PI : ((delta < -PI) ? -TWO_PI : 0.0f);
    work->remaining_yaw = delta;
    turn = floats->args[5].value;
    if (!(work->remaining_yaw > 0.0f)) {
        turn = -turn;
    }

    work->step_yaw = turn;
    if (work->timer < ints->args[4].value) {
        if (ints->args[4].value <= 0) {
            goto done;
        }

        entity->rot[1] += turn * ((f32)work->timer / (f32)ints->args[4].value);
    } else {
        entity->rot[1] += turn;
    }

    if (work->timer < ints->args[2].value) {
        if (ints->args[2].value <= 0) {
            goto done;
        }

        walk = floats->args[3].value * ((f32)work->timer / (f32)ints->args[2].value);
    } else {
        walk = floats->args[3].value;
    }

    work->timer++;
    if (ints->args[7].value & 0xF) {
        ModelAnim_StepActiveClip(entity);
    }

    delta = work->remaining_yaw;
    if (!(delta > 0.0f)) {
        delta = -delta;
    }

    work->remaining_yaw = delta;
    if (delta < floats->args[5].value) {
        entity->rot[1] = work->target_yaw;
    }

    rot = entity->rot[1];
    rot += (rot > PI) ? -TWO_PI : ((rot < -PI) ? TWO_PI : 0.0f);
    entity->rot[1] = rot;
    dx = floats->args[8].value - entity->pos[0];
    dz = floats->args[9].value - entity->pos[2];
    if (dx * dx + dz * dz < floats->args[10].value * floats->args[10].value) {
        switch (ints->args[11].value) {
        case 0:
            goto walk_on;
        case 1: {
            f32 frames = work->duration;

            entity->pos[0] = entity->pos[0] + dx / frames;
            entity->pos[2] = entity->pos[2] + (floats->args[9].value - entity->pos[2]) / frames;
            break;
        }
        case 2:
            goto done;
        }
    } else {
walk_on:
        entity->pos[0] -= walk * sinf(rot);
        entity->pos[2] -= walk * cosf(entity->rot[1]);
    }

    work->duration--;
    if (work->duration != 0) {
        return;
    }

    if (ints->args[11].value == 1) {
        entity->pos[0] = floats->args[8].value;
        entity->pos[2] = floats->args[9].value;
    }

done:
    cmd->opcode = 0;
}

void ScriptOp_TurnEntityToCamera(ScriptCmd *cmd) {
    ScriptWorkTurn *work = SCRIPT_CMD_WORK(cmd, ScriptWorkTurn);
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
    f32 prev_rem;
    f32 yaw;

    if (entity == NULL) {
        cmd->opcode = 0;

        return;
    }

    if (!(work->step & 1)) {
        f32 target;
        f32 delta;
        f32 speed;

        target = atan2f(
                -(game_camera.pos[0] - entity->pos[0]), -(game_camera.pos[2] - entity->pos[2]));
        work->remaining_yaw = target;
        work->target_yaw = target;
        delta = target - entity->rot[1];
        work->remaining_yaw = delta;
        delta -= (delta > PI) ? TWO_PI : ((delta < -PI) ? -TWO_PI : 0.0f);
        work->remaining_yaw = delta;
        cmd->args[3].value.as_f32 = save_ui_a_deg_to_rad(cmd->args[3].value.as_f32);
        speed = cmd->args[3].value.as_f32;
        if (!(work->remaining_yaw > 0.0f)) {
            speed = -speed;
        }

        work->step_yaw = speed;
        work->timer = 0;
        if (cmd->args[2].value.as_s32 < 2) {
            cmd->args[2].value.as_s32 = 1;
        }

        work->step |= 1;
    }

    prev_rem = work->remaining_yaw;
    if (work->timer < cmd->args[2].value.as_s32) {
        f32 ratio = (f32)work->timer / (f32)cmd->args[2].value.as_s32;

        work->timer += 1;
        entity->rot[1] += work->step_yaw * ratio;
        work->remaining_yaw -= work->step_yaw * ratio;
    } else {
        entity->rot[1] += work->step_yaw;
        work->remaining_yaw -= work->step_yaw;
    }

    if ((prev_rem * work->remaining_yaw) <= 0.0f) {
        cmd->opcode = 0;
        yaw = work->target_yaw;
    } else {
        f32 cur_yaw = entity->rot[1];

        yaw = cur_yaw + ((cur_yaw > PI) ? -TWO_PI : ((cur_yaw < -PI) ? TWO_PI : 0.0f));
    }

    entity->rot[1] = yaw;
}
