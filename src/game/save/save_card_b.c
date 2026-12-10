/* Scripted target entity yaw rotation opcode handler. */
#include "common.h"
#include "save/save_card_b.h"
#include "actor.h"
#include "game/save.h"
#include "game/script.h"
#include "game/gfx.h"

void save_card_b_rotate_entity_yaw(ScriptCmd *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
    f32 prev_rem;
    f32 yaw;

    if (entity == NULL) {
        cmd->opcode = 0;

        return;
    }

    if (!(cmd->step & 1)) {
        f32 target_rad;
        f32 delta_yaw;
        f32 wrap_offset;
        f32 step;

        cmd->args[2].value.as_f32 = save_ui_a_deg_to_rad(cmd->args[2].value.as_f32);
        cmd->args[4].value.as_f32 = save_ui_a_deg_to_rad(cmd->args[4].value.as_f32);
        target_rad = cmd->args[2].value.as_f32;
        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->remaining_yaw = target_rad;
        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->target_yaw = target_rad;
        delta_yaw = target_rad - entity->rot[1];
        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->remaining_yaw = delta_yaw;
        delta_yaw -= (delta_yaw > PI) ? TWO_PI : ((delta_yaw < -PI) ? -TWO_PI : 0.0f);
        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->remaining_yaw = delta_yaw;
        step = cmd->args[4].value.as_f32;
        if (!(delta_yaw > 0.0f)) {
            step = -step;
        }

        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->step_yaw = step;
        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->timer = 0;
        if (cmd->args[3].value.as_s32 < 2) {
            cmd->args[3].value.as_s32 = 1;
        }

        cmd->step |= 1;
    }

    if (cmd->args[5].value.as_s32 & 0xF) {
        ModelAnim_StepActiveClip(entity);
    }

    prev_rem = SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->remaining_yaw;
    if (SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->timer < cmd->args[3].value.as_s32) {
        f32 ratio =
                (f32)SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->timer / (f32)cmd->args[3].value.as_s32;

        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->timer += 1;
        entity->rot[1] += SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->step_yaw * ratio;
        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->remaining_yaw -=
                SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->step_yaw * ratio;
    } else {
        entity->rot[1] += SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->step_yaw;
        SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->remaining_yaw -=
                SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->step_yaw;
    }

    if ((prev_rem * SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->remaining_yaw) <= 0.0f) {
        cmd->opcode = 0;
        yaw = SCRIPT_CMD_WORK(cmd, ScriptWorkTurn)->target_yaw;
    } else {
        f32 cur_yaw = entity->rot[1];

        yaw = cur_yaw + ((cur_yaw > PI) ? -TWO_PI : ((cur_yaw < -PI) ? TWO_PI : 0.0f));
    }

    entity->rot[1] = yaw;
}
