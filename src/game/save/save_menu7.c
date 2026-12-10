/* Scripted effect spawn event opcode handler. */
#include "common.h"
#include "save/save_menu.h"
#include "sdk/string.h"
#include "game/effect.h"

void script_op_spawn_effect(ScriptCmd *cmd) {
    f32 pos[4];
    f32 rot[4];

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    pos[0] = cmd->args[1].value.as_f32;
    pos[1] = cmd->args[2].value.as_f32;
    pos[2] = cmd->args[3].value.as_f32;
    rot[0] = cmd->args[4].value.as_f32;
    rot[1] = cmd->args[5].value.as_f32;
    rot[2] = cmd->args[6].value.as_f32;
    /* retail calls it without the prototype: the id goes as a whole word */
    CALL_UNPROTOTYPED(Spell *, effect_w29_b_spawn_spell, ())(
            cmd->args[0].value.as_s32, pos, rot, 0, cmd->args[7].value.as_s32);
    cmd->opcode = 0;
}
