/* One frame of the memory card unformat session. */
#include "common.h"
#include "game/save.h"
#include "sdk/libmc.h"

s32 McSave_UpdateUnformat(void) {
    if (mc_save_work.current_op == 0) {
        mc_save_work.current_op = McSave_RunUnformat();
    }

    if (mc_save_work.mc_state != 0 &&
            sceMcSync(1, &mc_save_work.sync_cmd, &mc_save_work.sync_result) == 1) {
        mc_save_work.sync_done = mc_save_work.sync_cmd;
    }

    return (mc_save_work.current_op == -1) ? -1 : 0;
}
