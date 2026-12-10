#include "common.h"
#include "game/script.h"
#include "game/gfx.h"
#include "game/core.h"
#include "game_work.h"

void ScriptOp_AdvanceEntityAnim(ScriptCmd *cmd) {
    ScriptCmdInts *ints = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ModelInstance *entity = script_get_target_entity(ints->args[0].value, ints->args[1].value);
    s32 frames;

    func_001132B0(entity);
    frames = ints->args[2].value;
    if (frames == -1) {
        while (tex_ops_c_is_anim_finished(entity) == 0) {
            func_001132B0(entity);
        }
    } else {
        ints->args[2].value = frames - 1;
        while (ints->args[2].value != 0) {
            func_001132B0(entity);
            frames = ints->args[2].value;
            frames--;
            ints->args[2].value = frames;
        }
    }
    cmd->opcode = 0;
}

void ScriptOp_SetLookAtTarget(ScriptCmd *cmd) {
    ScriptCmdInts *ints = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ScriptCmdFloats *floats = SCRIPT_CMD_WORK(cmd, ScriptCmdFloats);

    player_render_work.look_at.unk_02 = 1;
    player_render_work.look_at.target_pos[0] = floats->args[0].value;
    player_render_work.look_at.unk_38 = ints->args[5].value;
    player_render_work.look_at.target_pos[1] = floats->args[1].value;
    player_render_work.look_at.target_pos[2] = floats->args[2].value;
    player_render_work.look_at.target_pos[3] = 1.0f;
    player_render_work.look_at.unk_30 = player_render_work.look_at.unk_0C = floats->args[3].value;
    player_render_work.look_at.unk_34 = floats->args[4].value;
    player_render_work.look_at.unk_03 = 0;
    cmd->opcode = 0;
}

void ScriptOp_ShowItemModel(ScriptCmd *cmd) {
    player_render_work.unk_F8 = &stage_item_model_slots[cmd->args[0].value.as_s32];
    player_render_work.unk_160 = cmd->args[0].value.as_u8;
    player_render_work.unk_161 = 0xFF;
    game_work_state.clock_pause_b = 1;
    game_work_state.cam_anchor_flag_b = 2;
    cmd->opcode = 0;
}
