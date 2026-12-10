/* Scripted modulo random opcode. */
#include "common.h"
#include "save/save_w32_i.h"
#include "sdk/stdlib.h"

void save_w32_i_eval_rand_mod(ScriptCmd *cmd) {
    save_w32_j_write_target_s32(&cmd->args[1], rand() % cmd->args[0].value.as_s32);
    cmd->opcode = 0;
}
