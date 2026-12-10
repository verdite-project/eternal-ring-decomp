#include "common.h"
#include "game/script.h"
#include "game/save.h"

void ScriptOp_SpinPropX(ScriptCmd *cmd) {
    ScriptWorkSpinProp *work = SCRIPT_CMD_WORK(cmd, ScriptWorkSpinProp);
    ModelInstance *prop;

    if (!(cmd->step & 1)) {
        work->angle_step = save_ui_a_deg_to_rad(work->angle_step);
        cmd->step |= 1;
    }

    prop = &stage_prop_model_slots[work->prop_index];
    prop->rot[0] += work->angle_step;
    prop->rot[0] += (prop->rot[0] > PI) ? -TWO_PI : ((prop->rot[0] < -PI) ? TWO_PI : 0.0f);
    work->frames_left--;
    if (work->frames_left == 0) {
        cmd->opcode = 0;
    }
}

void ScriptOp_SpinPropY(ScriptCmd *cmd) {
    ScriptWorkSpinProp *work = SCRIPT_CMD_WORK(cmd, ScriptWorkSpinProp);
    ModelInstance *prop;

    if (!(cmd->step & 1)) {
        work->angle_step = save_ui_a_deg_to_rad(work->angle_step);
        cmd->step |= 1;
    }

    prop = &stage_prop_model_slots[work->prop_index];
    prop->rot[1] += work->angle_step;
    prop->rot[1] += (prop->rot[1] > PI) ? -TWO_PI : ((prop->rot[1] < -PI) ? TWO_PI : 0.0f);
    work->frames_left--;
    if (work->frames_left == 0) {
        cmd->opcode = 0;
    }
}

void ScriptOp_SpinPropZ(ScriptCmd *cmd) {
    ScriptWorkSpinProp *work = SCRIPT_CMD_WORK(cmd, ScriptWorkSpinProp);
    ModelInstance *prop;

    if (!(cmd->step & 1)) {
        work->angle_step = save_ui_a_deg_to_rad(work->angle_step);
        cmd->step |= 1;
    }

    prop = &stage_prop_model_slots[work->prop_index];
    prop->rot[2] += work->angle_step;
    prop->rot[2] += (prop->rot[2] > PI) ? -TWO_PI : ((prop->rot[2] < -PI) ? TWO_PI : 0.0f);
    work->frames_left--;
    if (work->frames_left == 0) {
        cmd->opcode = 0;
    }
}

void ScriptOp_SpinEntityX(ScriptCmd *cmd) {
    ScriptWorkSpinEntity *work = SCRIPT_CMD_WORK(cmd, ScriptWorkSpinEntity);
    ModelInstance *entity;

    if (!(cmd->step & 1)) {
        work->angle_step = save_ui_a_deg_to_rad(work->angle_step);
        cmd->step |= 1;
    }

    entity = script_get_target_entity(work->kind, work->index);
    entity->rot[0] += work->angle_step;
    entity->rot[0] += (entity->rot[0] > PI) ? -TWO_PI : ((entity->rot[0] < -PI) ? TWO_PI : 0.0f);
    work->frames_left--;
    if (work->frames_left == 0) {
        cmd->opcode = 0;
    }
}

void ScriptOp_SpinEntityY(ScriptCmd *cmd) {
    ScriptWorkSpinEntity *work = SCRIPT_CMD_WORK(cmd, ScriptWorkSpinEntity);
    ModelInstance *entity;

    if (!(cmd->step & 1)) {
        work->angle_step = save_ui_a_deg_to_rad(work->angle_step);
        cmd->step |= 1;
    }

    entity = script_get_target_entity(work->kind, work->index);
    entity->rot[1] += work->angle_step;
    entity->rot[1] += (entity->rot[1] > PI) ? -TWO_PI : ((entity->rot[1] < -PI) ? TWO_PI : 0.0f);
    work->frames_left--;
    if (work->frames_left == 0) {
        cmd->opcode = 0;
    }
}

void ScriptOp_SpinEntityZ(ScriptCmd *cmd) {
    ScriptWorkSpinEntity *work = SCRIPT_CMD_WORK(cmd, ScriptWorkSpinEntity);
    ModelInstance *entity;

    if (!(cmd->step & 1)) {
        work->angle_step = save_ui_a_deg_to_rad(work->angle_step);
        cmd->step |= 1;
    }

    entity = script_get_target_entity(work->kind, work->index);
    entity->rot[2] += work->angle_step;
    entity->rot[2] += (entity->rot[2] > PI) ? -TWO_PI : ((entity->rot[2] < -PI) ? TWO_PI : 0.0f);
    work->frames_left--;
    if (work->frames_left == 0) {
        cmd->opcode = 0;
    }
}
