/* Debug guard printf helper. */
#include "common.h"
#include "core/game_sys.h"
#include "game/core.h"

s32 stage_debug_guard_log(s32 code, s32 result_val) {
    if (System_GuardCheckStubA() != 0) {
        printf(D_0035B950, code);
        printf(D_003541F0);
    }

    return result_val;
}
