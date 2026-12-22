#include "script/event_ops.h"
#include "actor.h"
#include "game/script.h"
#include "game/core.h"
#include "game/gfx.h"

void script_op_fade_color_lerp(ScriptCmd *cmd) {
    game_work_state.unk_21C = 1;
    cmd->step += 1;
    game_work_state.unk_21D = (cmd->args[0].value.as_s32 * cmd->step) / cmd->args[2].value.as_s32;
    game_work_state.unk_21E = (cmd->args[1].value.as_s32 * cmd->step) / cmd->args[2].value.as_s32;
    if (cmd->step >= cmd->args[2].value.as_s32) {
        cmd->opcode = 0;
    }
}

void ScriptOp_SetStageLayerAndCamera(ScriptCmd *cmd) {
    Stage_SelectTextureTable(cmd->args[0].value.as_s32);
    cmd->opcode = 0;
    game_camera.pos[0] = cmd->args[1].value.as_f32;
    game_camera.pos[1] = cmd->args[2].value.as_f32;
    game_camera.pos[2] = cmd->args[3].value.as_f32;
    game_camera.rot[0] = cmd->args[4].value.as_f32;
    game_camera.rot[1] = cmd->args[5].value.as_f32;
}

void script_op_wait_input_mask(ScriptCmd *cmd) {
    if ((pad_buttons_held & cmd->args[0].value.as_s32) != 0) {
        cmd->opcode = 0;
    }
}

void script_op_set_entity_sub_flag(ScriptCmd *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
    s32 sub_idx = Model_FindPartBone(entity, cmd->args[2].value.as_s32);

    if ((entity->render_flags & 0x8000) == 0) {
        entity->bones[sub_idx].hidden = cmd->args[3].value.as_u8;
        cmd->opcode = 0;
    }

    entity->bones[sub_idx].hidden = cmd->args[3].value.as_u8;
    cmd->opcode = 0;
}

void script_op_move_entity_to(ScriptCmd *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);

    if (ModelAnim_BlendToClip(entity, cmd->args[2].value.as_u8, cmd->args[3].value.as_f32) == 1) {
        cmd->opcode = 0;
    }
}
