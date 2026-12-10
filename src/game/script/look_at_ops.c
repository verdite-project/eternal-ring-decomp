#include "common.h"
#include "game/script.h"
#include "game/core.h"
#include "game_work.h"
#include "include_asm.h"

INCLUDE_ASM(func_001BF840);
INCLUDE_ASM(func_001BF8E0);

void func_001BF940(ScriptCmd *cmd) {
    player_render_work.unk_F8 = &stage_item_model_slots[cmd->args[0].value.as_s32];
    player_render_work.unk_160 = cmd->args[0].value.as_u8;
    player_render_work.unk_161 = 0xFF;
    game_work_state.clock_pause_b = 1;
    game_work_state.cam_anchor_flag_b = 2;
    cmd->opcode = 0;
}
