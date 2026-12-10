/* The memory card unformat request and the wait for its result. */
#include "common.h"
#include "game/save.h"

s32 McSave_RunUnformat(void) {
    s32 result = 0;

    if (mc_save_work.mc_state == 0 && McSave_UnformatCard() == 0) {
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 17;
        mc_save_work.info_checked = 0;
    }

    if (mc_save_work.mc_state == 17) {
        s32 status = mc_save_work.sync_result;

        if (mc_save_work.sync_done != 0) {
            if (status == 0) {
                mc_save_work.mc_state = 0;
                mc_save_work.info_checked = 1;
                result = -1;
                mc_save_work.sync_done = 0;
            } else if (status < 0) {
                result = 3000;
            }
        }
    }

    return result;
}
