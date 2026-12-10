#include "common.h"
#include "game/script.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game_work.h"

/* The GS RGBAQ word of the stage clear colour (alpha 0x80, q 1), recomputed for each store as
   retail does. */
#define STAGE_CLEAR_RGBAQ()                                       \
    ((u64)stage_clear_color[0] | (u64)stage_clear_color[1] << 8 | \
            (u64)stage_clear_color[2] << 16 | 0x80000000 | 0x100000000)

void ScriptOp_RestoreStageColors(ScriptCmd *cmd) {
    Vector_CopyQuadword(&stage_control->fog_red, stage_fog_color);
    game_dbuff_clear_rgbaq[0] = STAGE_CLEAR_RGBAQ();
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = STAGE_CLEAR_RGBAQ();
    game_dbuff_context2_clear_rgbaq[0] = STAGE_CLEAR_RGBAQ();
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = STAGE_CLEAR_RGBAQ();
    cmd->opcode = 0;
}
