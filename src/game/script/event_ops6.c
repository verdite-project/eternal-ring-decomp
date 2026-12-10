#include "script/event_ops.h"
#include "actor.h"
#include "game/script.h"
#include "game/core.h"
#include "game/gfx.h"

void script_op_fade_color_lerp(ScriptOpContext *cmd) {
    game_work_state.unk_21C = 1;
    cmd->step += 1;
    game_work_state.unk_21D = (cmd->slots[0].value.as_s32 * cmd->step) / cmd->slots[2].value.as_s32;
    game_work_state.unk_21E = (cmd->slots[1].value.as_s32 * cmd->step) / cmd->slots[2].value.as_s32;
    if (cmd->step >= cmd->slots[2].value.as_s32) {
        cmd->active = 0;
    }
}

void script_op_set_camera_params(ScriptOpContext *cmd) {
    func_00119458(cmd->slots[0].value.as_s32);
    cmd->active = 0;
    game_camera.pos[0] = cmd->slots[1].value.as_f32;
    game_camera.pos[1] = cmd->slots[2].value.as_f32;
    game_camera.pos[2] = cmd->slots[3].value.as_f32;
    game_camera.rot[0] = cmd->slots[4].value.as_f32;
    game_camera.rot[1] = cmd->slots[5].value.as_f32;
}

void script_op_wait_input_mask(ScriptOpContext *cmd) {
    if ((pad_buttons_held & cmd->slots[0].value.as_s32) != 0) {
        cmd->active = 0;
    }
}

void script_op_set_entity_sub_flag(ScriptOpContext *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);
    s32 sub_idx = func_00114450((s32)entity, cmd->slots[2].value.as_s32);

    if ((entity->render_flags & 0x8000) == 0) {
        entity->bones[sub_idx].hidden = cmd->slots[3].value.as_u8;
        cmd->active = 0;
    }

    entity->bones[sub_idx].hidden = cmd->slots[3].value.as_u8;
    cmd->active = 0;
}

void script_op_move_entity_to(ScriptOpContext *cmd) {
    ModelInstance *entity =
            script_get_target_entity(cmd->slots[0].value.as_s32, cmd->slots[1].value.as_s32);

    if (func_00113460((s32)entity, cmd->slots[2].value.as_u8, cmd->slots[3].value.as_f32) == 1) {
        cmd->active = 0;
    }
}
