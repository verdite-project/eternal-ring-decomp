#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"
#include "sdk/libgraph.h"

void func_00128940(void) {
    stage_draw_table[current_stage_id]();
    if (stage_control->settings.shadows_enabled != 0) {
        sceGsSyncPath(0, 0);
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(2, 0, 0, 1, 0, 1);
        CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
                1, 0, 0xFF, 1, 0, 0, 1, 2, 1);
        GsState_SetFogColor(stage_control->settings.fog_red, stage_control->settings.fog_green,
                stage_control->settings.fog_blue);
        GsState_SetTexA(0, 1, 0x80);
        Stage_DrawActorShadows();
    }
}
