#include "common.h"
#include "game/script.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game_work.h"

/* Each store recomputes the clear RGBAQ word, as retail does. */
void ScriptOp_RestoreStageColors(ScriptCmd *cmd) {
    Vector_CopyQuadword(&stage_control->settings.fog_red, stage_fog_color);
    game_dbuff_clear_rgbaq[0] = GS_CLEAR_RGBAQ(stage_clear_color);
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = GS_CLEAR_RGBAQ(stage_clear_color);
    game_dbuff_context2_clear_rgbaq[0] = GS_CLEAR_RGBAQ(stage_clear_color);
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = GS_CLEAR_RGBAQ(stage_clear_color);
    cmd->opcode = 0;
}
