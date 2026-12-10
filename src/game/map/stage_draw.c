#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"
#include "sdk/libgraph.h"

void func_00128940(void) {
    D_0032F3A0[current_stage_id]();
    if (stage_control->unk_126 != 0) {
        sceGsSyncPath(0, 0);
        func_00110748(2, 0, 0, 1, 0, 1);
        func_001107F8(1, 0, 0xFF, 1, 0, 0, 1, 2, 1);
        GsState_SetFogColor(
                stage_control->fog.red, stage_control->fog.green, stage_control->fog.blue);
        GsState_SetTexA(0, 1, 0x80);
        func_001198E8();
    }
}
