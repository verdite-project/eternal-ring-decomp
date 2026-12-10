/* The memory card info check: the first state of the save and load screen, and the silent
   re-check the later states run to notice a card that was pulled or swapped. */
#include "common.h"
#include "game/save.h"
#include "game/ui.h"

s32 McSave_CheckCard(void) {
    s32 result = 0;

    McSave_DrawPromptBox("Checking MEMORY CARD(PS2)...", 100, 18);
    if (mc_save_work.mc_state == 0 && McSave_RequestCardInfo() == 0) {
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 1;
    }

    if (mc_save_work.mc_state == 1 && mc_save_work.sync_done != 0) {
        s32 status = mc_save_work.sync_result;

        switch (status) {
        case 0:
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            result = 1;
            mc_save_work.info_checked = 0;
            break;
        case -1:
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            if (mc_save_work.info_checked == 0) {
                mc_save_work.info_checked = 1;
                result = 0;
            } else {
                result = 1000;
            }

            break;
        case -2:
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            switch (mc_save_work.card_type) {
            case 0:
                return 10000;
            case 1:
            case 3:
                return 20000;
            }

            mc_save_work.format_status = 1;
            result = 100;
            break;
        case -3:
            result = 2000;
            break;
        default:
            if (status <= -11) {
                result = 2000;
            }

            break;
        }
    }

    return result;
}

s32 McSave_PollCardInfo(void) {
    s32 result = -1;

    if (mc_save_work.mc_state == 0 && McSave_RequestCardInfo() == 0) {
        mc_save_work.sync_done = 0;
        mc_save_work.mc_state = 1;
    }

    if (mc_save_work.mc_state == 1 && mc_save_work.sync_done != 0) {
        s32 status = mc_save_work.sync_result;

        switch (status) {
        case 0:
            mc_save_work.mc_state = 0;
            result = 0;
            mc_save_work.sync_done = 0;
            break;
        case -1:
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            switch (mc_save_work.card_type) {
            case 0:
                return 2000;
            case 1:
            case 3:
                return 21000;
            }

            return 1000;
        case -2:
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            switch (mc_save_work.card_type) {
            case 0:
                return 2000;
            case 1:
            case 3:
                return 21000;
            case 2:
                if (mc_save_work.current_op == 200) {
                    return 0;
                }

                mc_save_work.format_status = 1;

                return 100;
            }

            return 21000;
        case -3:
            result = 2000;
            break;
        default:
            if (status < -10) {
                switch (mc_save_work.card_type) {
                case 0:
                    result = 2000;
                    break;
                case 1:
                case 3:
                    result = 21000;
                    break;
                default: /* a body of its own: sharing the case 1 body changes the tree */
                    result = 21000;
                    break;
                }
            }

            break;
        }
    }

    return result;
}
