/*
 * func_001C3980 (0x1C3980): exact; waits on func_001C2448 and func_001C3118.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_001C3980(void) {
    char path[0x80];
    s32 result = 4;
    s32 status;
    s32 check;
    s32 step;

    item_w44_h_draw_panel_default(64, 100, 460, 12, 255);
    item_act_h_draw_text_fmt_a(244, 110, "Loading...");
    item_act_h_draw_text_fmt_a(96, 122, "Please do not remove MEMORY CARD(PS2).");
    step = mc_save_work.info_checked;
    if (step == 0) {
        if (mc_save_work.sub_step == 0) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                mc_save_work.sub_step = 1;
            } else if (check != -1) {
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                return check;
            }

            return result;
        }

        if (mc_save_work.mc_state == 0) {
            if (mc_save_work.slot_to_dir[mc_save_work.active_slot] == -1) {
                mc_save_work.slot_to_dir[mc_save_work.active_slot] = mc_save_work.active_slot;
            }

            sprintf(path, "%s%02d%s%02d", "/BISLUS-20015",
                    mc_save_work.slot_to_dir[mc_save_work.active_slot], "/BISLUS-20015",
                    mc_save_work.slot_to_dir[mc_save_work.active_slot]);
            if (McSave_OpenReadFile(path) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 2;
            }
        }

        if (mc_save_work.mc_state == 2 && mc_save_work.sync_done != 0) {
            status = mc_save_work.sync_result;
            if (status >= 0) {
                mc_save_work.mc_fd = status;
                mc_save_work.info_checked = 1;
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 0;
            } else {
                switch (status) {
                case -2:
                    result = 1000;
                    break;
                case -3:
                    result = 30000;
                    break;
                case -4:
                case -5:
                case -7:
                    result = 40000;
                    break;
                default:
                    if (status <= -11) {
                        result = 2000;
                    }

                    break;
                }
            }
        }
    } else if (step == 1) {
        if (mc_save_work.sub_step == 1) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                mc_save_work.sub_step = 2;
            } else if (check != -1) {
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                return check;
            }

            return result;
        }

        if (mc_save_work.mc_state == 0) {
            CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(stage_asset_buf_a, 0x3A00);
            if (McSave_ReadFile(stage_asset_buf_a, 0xE800) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 5;
            }
        }

        if (mc_save_work.mc_state == 5 && mc_save_work.sync_done != 0) {
            status = mc_save_work.sync_result;
            if (status >= 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 2;
                mc_save_work.mc_state = 0;
            } else {
                switch (status) {
                case -1:
                    result = 1000;
                    break;
                case -2:
                    result = 1000;
                    break;
                case -3:
                    result = 30000;
                    break;
                case -4:
                    result = 40000;
                    break;
                default:
                    if (status <= -11) {
                        result = 2000;
                    }

                    break;
                }
            }
        }
    } else if (step == 2) {
        if (mc_save_work.sub_step == 2) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                mc_save_work.sub_step = 3;
            } else if (check != -1) {
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                return check;
            }

            return result;
        }

        if (mc_save_work.mc_state == 0 && McSave_CloseFile() == 0) {
            mc_save_work.sync_done = 0;
            mc_save_work.mc_state = 3;
        }

        if (mc_save_work.mc_state == 3 && mc_save_work.sync_done != 0) {
            status = mc_save_work.sync_result;
            switch (status) {
            case 0:
                FlushCache(0);
                if (SaveData_UnpackBuffer() == 0) {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.info_checked = 0;
                    result = -2;
                } else {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.info_checked = 0;
                    result = 4000;
                }

                break;
            case -1:
                result = 1000;
                break;
            case -2:
                break;
            case -4:
                result = 40000;
                break;
            default:
                if (status <= -11) {
                    result = 2000;
                }

                break;
            }
        }
    }

    return result;
}
