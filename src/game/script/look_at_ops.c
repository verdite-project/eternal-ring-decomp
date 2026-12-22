#include "common.h"
#include "game/script.h"
#include "game/gfx.h"
#include "game/core.h"
#include "game_work.h"

void ScriptOp_AdvanceEntityAnim(ScriptCmd *cmd) {
    ScriptCmdInts *ints = SCRIPT_CMD_WORK(cmd, ScriptCmdInts);
    ModelInstance *entity = script_get_target_entity(ints->args[0].value, ints->args[1].value);
    s32 frames;

    ModelAnim_StepActiveClip(entity);
    frames = ints->args[2].value;
    if (frames == -1) {
        while (ModelAnim_IsClipFinished(entity) == 0) {
            ModelAnim_StepActiveClip(entity);
        }
    } else {
        ints->args[2].value = frames - 1;
        while (ints->args[2].value != 0) {
            ModelAnim_StepActiveClip(entity);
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

    player_render_work.cam_path.look_active = 1;
    player_render_work.cam_path.look_at[0] = floats->args[0].value;
    player_render_work.cam_path.turn_ramp = ints->args[5].value;
    player_render_work.cam_path.look_at[1] = floats->args[1].value;
    player_render_work.cam_path.look_at[2] = floats->args[2].value;
    player_render_work.cam_path.look_at[3] = 1.0f;
    player_render_work.cam_path.turn_speed_min = player_render_work.cam_path.turn_speed =
            floats->args[3].value;
    player_render_work.cam_path.turn_accel = floats->args[4].value;
    player_render_work.cam_path.unk_03 = 0;
    cmd->opcode = 0;
}

void ScriptOp_ShowItemModel(ScriptCmd *cmd) {
    player_render_work.interaction_target = &stage_item_model_slots[cmd->args[0].value.as_s32];
    player_render_work.pickup_index = cmd->args[0].value.as_u8;
    player_render_work.pickup_source = 0xFF;
    game_work_state.clock_pause_b = 1;
    game_work_state.cam_anchor_flag_b = 2;
    cmd->opcode = 0;
}
