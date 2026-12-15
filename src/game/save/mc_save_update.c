/* The memory card session driver: one frame of the save or load screen, the card directory
   check and the background watch over both card ports. */
#include "common.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/item.h"
#include "game/input.h"
#include "sdk/libmc.h"

s32 McSave_UpdateScreen(void) {
    s32 result = 0;
    s32 next;

    item_w44_h_clear_icon_flag();
    next = mc_save_work.current_op;
    switch (next) {
    case -1:
        break;
    case 0:
        next = McSave_CheckCard();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 1:
        next = func_001C2448();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 2:
        item_w44_h_set_icon_flag();
        next = McSave_PickSlot();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 3:
        next = McSave_ConfirmSlot();
        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 4:
        if (mc_save_work.mode != 0) {
            next = func_001C3980();
        } else {
            next = func_001C3118();
        }

        mc_save_work.pending_op = mc_save_work.current_op;
        break;
    case 100:
        if (mc_save_work.mode != 0) {
            result = (McSave_ShowNoSavedData() == -1) ? -1 : 0;
        } else {
            next = McSave_AskFormat();
        }

        break;
    case 200:
        next = func_001C4118();
        break;
    case 300:
        next = McSave_AskCheckAgain();
        break;
    case 1000: {
        s32 answer = McSave_ShowCardSwitched();

        if (answer == -1) {
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            next = 0;
            mc_save_work.info_checked = 0;
        } else {
            result = (answer == -2) ? -1 : 0;
        }

        break;
    }
    case 2000:
        result = (McSave_ShowCardRemoved() == -1) ? -1 : 0;
        break;
    case 3000:
        result = (McSave_ShowFormatFailed() == -1) ? -1 : 0;
        break;
    case 4000:
        result = (McSave_ShowLoadFailed() == -1) ? -1 : 0;
        break;
    case 10000:
        result = (McSave_ShowCardRemoved() == -1) ? -1 : 0;
        break;
    case 20000:
        result = (McSave_ShowInsertCard() == -1) ? -1 : 0;
        break;
    case 21000:
        result = (McSave_ShowNoCard() == -1) ? -1 : 0;
        break;
    case 30000:
        result = (McSave_ShowNoSpace() == -1) ? -1 : 0;
        break;
    case 40000:
        if (mc_save_work.mode != 0) {
            McSave_DrawPromptBox(" Load Data failed.", 100, 15);
        } else {
            McSave_DrawPromptBox(" Save Data failed.", 100, 15);
        }

        if (pad_buttons_held & 0x2000) {
            result = (pad_buttons_pressed & 0x2000) ? -1 : 0;
        }

        break;
    }

    mc_save_work.current_op = next;
    if (mc_save_work.mc_state != 0 &&
            sceMcSync(1, &mc_save_work.sync_cmd, &mc_save_work.sync_result) == 1) {
        mc_save_work.sync_done = mc_save_work.sync_cmd;
    }

    if (mc_save_work.current_op == -1) {
        return -1;
    }

    if (mc_save_work.current_op == -2) {
        return 1;
    }

    mc_save_work.frame_counter++;

    return result;
}

s32 McSave_CheckDirectory(void) {
    u8 unused[0x80]; /* retail reserves a 0x80-byte frame it never reads */
    s32 result = 1;

    (void)unused;
    switch (mc_save_work.card_type) {
    case 0:
        return 10000;
    case 1:
    case 3:
        return 20000;
    }

    if (mc_save_work.info_checked == 0) {
        if (mc_save_work.mc_state == 0 && McSave_RequestDir() == 0) {
            mc_save_work.info_checked = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.file_count = 0;
            mc_save_work.mc_state = 13;
        }

        if (mc_save_work.mc_state == 13 && mc_save_work.sync_done != 0) {
            s32 status = mc_save_work.sync_result;

            if (status >= 0) {
                mc_save_work.file_count = status;
                mc_save_work.info_checked = 1;
                result = 2;
                mc_save_work.active_slot = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 0;
                mc_save_work.sub_step = 0;
                mc_save_work.loaded_count = 0;
                mc_save_work.total_to_load = 0;
            } else {
                switch (status) {
                case -1:
                    result = 1000;
                    break;
                case -2:
                    if (mc_save_work.card_type == MC_CARD_TYPE_PS2) {
                        result = 3;
                        mc_save_work.ps2_card_present[mc_save_work.port] = 1;
                    } else {
                        result = 2000;
                        mc_save_work.ps2_card_present[mc_save_work.port] = 0;
                    }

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
        }
    }

    return result;
}

s32 McSave_WatchPorts(void) {
    s32 card_detected = 0;

    if (mc_save_work.current_op == 0) {
        if (mc_save_work.mc_state == 0 && McSave_RequestCardInfo() == 0) {
            mc_save_work.sync_done = 0;
            mc_save_work.mc_state = 1;
        }

        if (mc_save_work.mc_state == 1 && mc_save_work.sync_done != 0) {
            switch (mc_save_work.sync_result) {
            case 0:
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 0;
                mc_save_work.current_op = 1;
                if (mc_save_work.card_type == MC_CARD_TYPE_PS2) {
                    mc_save_work.ps2_card_present[mc_save_work.port] = 1;
                    card_detected = 1;
                } else {
                    if (mc_save_work.port == 0) {
                        mc_save_work.ps2_card_present[0] = 0;
                        mc_save_work.save_space_kb[0] = 0;
                    } else {
                        mc_save_work.ps2_card_present[1] = 0;
                        mc_save_work.save_space_kb[1] = 0;
                    }

                    card_detected = 0;
                }

                break;
            case -2:
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 0;
                mc_save_work.current_op = 1;
                if (mc_save_work.card_type == MC_CARD_TYPE_PS2) {
                    mc_save_work.ps2_card_present[mc_save_work.port] = 1;
                    card_detected = 1;
                } else {
                    card_detected = 0;
                    mc_save_work.ps2_card_present[mc_save_work.port] = 0;
                }

                break;
            default:
                mc_save_work.current_op = 1;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 0;
                if (mc_save_work.port == 0) {
                    mc_save_work.ps2_card_present[0] = 0;
                    mc_save_work.save_space_kb[0] = 0;
                } else {
                    mc_save_work.ps2_card_present[1] = 0;
                    mc_save_work.save_space_kb[1] = 0;
                }

                card_detected = 0;
                break;
            }
        }
    } else if (mc_save_work.current_op == 1) {
        if (mc_save_work.card_type == MC_CARD_TYPE_PS2 &&
                mc_save_work.ps2_card_present[mc_save_work.port] != 0) {
            s32 status = McSave_CheckDirectory();

            if (status != 1) {
                if (status == 2) {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.info_checked = 0;
                    mc_save_work.save_space_kb[mc_save_work.port] =
                            mc_save_work.free_blocks + mc_save_work.file_count * MC_SAVE_SLOT_KB;
                    mc_save_work.current_op = 0;
                    mc_save_work.port = mc_save_work.port == 0;
                } else {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.info_checked = 0;
                    mc_save_work.save_space_kb[mc_save_work.port] = 8000;
                    mc_save_work.current_op = 0;
                    mc_save_work.port = mc_save_work.port == 0;
                }

                mc_save_work.op_seq++;
            }
        } else {
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.info_checked = 0;
            mc_save_work.save_space_kb[mc_save_work.port] = 0;
            mc_save_work.ps2_card_present[mc_save_work.port] = 0;
            mc_save_work.current_op = 0;
            mc_save_work.port = mc_save_work.port == 0;
            mc_save_work.op_seq++;
        }
    }

    if (sceMcSync(1, &mc_save_work.sync_cmd, &mc_save_work.sync_result) == 1) {
        mc_save_work.sync_done = mc_save_work.sync_cmd;
    }

    return card_detected;
}

s32 McSave_RequestCardInfo(void) {
    return sceMcGetInfo(mc_save_work.port, mc_save_work.slot, &mc_save_work.card_type,
            &mc_save_work.free_blocks, &mc_save_work.card_format);
}
