#include "script/event_ops.h"
#include "game/item.h"
#include "game/sound.h"

void script_op_set_pair(ScriptCmd *cmd) {
    Sound_StopOrFadeSeSlot(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32);
    cmd->opcode = 0;
}

void script_op_set_packed_pair(ScriptCmd *cmd) {
    sound_ops_a_play_se_simple(cmd->args[0].value.as_s32,
            (cmd->args[2].value.as_s32 << 16) | cmd->args[1].value.as_s32);
    cmd->opcode = 0;
}

void script_op_get_packed_pair(ScriptCmd *cmd) {
    s32 result = sound_ops_a_play_se_loop(cmd->args[0].value.as_s32,
            (cmd->args[2].value.as_s32 << 16) | cmd->args[1].value.as_s32);

    save_w32_j_write_target_s32(&cmd->args[3], result);
    cmd->opcode = 0;
}

void script_op_query_range_a(ScriptCmd *cmd) {
    u8 stack_pad[0x10];
    s32 result = Sound_PlaySeAtPoint(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32,
            cmd->args[2].value.as_s32, cmd->args[3].value.as_f32, cmd->args[4].value.as_f32,
            cmd->args[5].value.as_f32, cmd->args[6].value.as_f32);

    (void)stack_pad;
    save_w32_j_write_target_s32(&cmd->args[7], result);
    cmd->opcode = 0;
}

void script_op_query_range_b(ScriptCmd *cmd) {
    u8 stack_pad[0x10];
    s32 result = Sound_PlaySeLoopAtPoint(cmd->args[0].value.as_s32, cmd->args[1].value.as_s32,
            cmd->args[2].value.as_s32, cmd->args[3].value.as_f32, cmd->args[4].value.as_f32,
            cmd->args[5].value.as_f32, cmd->args[6].value.as_f32);

    (void)stack_pad;
    save_w32_j_write_target_s32(&cmd->args[7], result);
    cmd->opcode = 0;
}

void script_op_clear_flags(ScriptCmd *cmd) {
    Sound_FadeOutAndStopAll();
    cmd->opcode = 0;
}

void script_op_set_range_params(ScriptCmd *cmd) {
    sound_ops_a_set_se_pos(cmd->args[0].value.as_s32, cmd->args[1].value.as_f32,
            cmd->args[2].value.as_f32, cmd->args[3].value.as_f32, cmd->args[4].value.as_f32);
    cmd->opcode = 0;
}

void script_op_trigger_action_a(ScriptCmd *cmd) {
    func_00164198();
    cmd->opcode = 0;
}

void script_op_trigger_action_b(ScriptCmd *cmd) {
    Sound_BeginBgmFadeOut();
    cmd->opcode = 0;
}
