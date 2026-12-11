/*
 * func_001C2448 (0x1C2448): near 13 of 433.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001C2448.headers.diff.
 */
s32 func_001C2448(void) {
    char path[0x80];
    char label[0x80];
    s32 result = 1;
    s32 slot;
    s32 status;
    s32 i;

    McSave_DrawPromptBox("Checking MEMORY CARD(PS2)...", 100, 18);
    switch (mc_save_work.card_type) {
    case 0:
        return 10000;
    case 1:
    case 3:
        return 20000;
    }

    if (mc_save_work.info_checked == 0) {
        for (slot = 0; slot < 8; slot++) {
            item_w44_h_format_label_text(slot, "");
        }

        if (mc_save_work.mc_state == 0 && McSave_RequestDir() == 0) {
            mc_save_work.info_checked = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.file_count = 0;
            mc_save_work.mc_state = 13;
        }

        if (mc_save_work.mc_state == 13 && mc_save_work.sync_done != 0) {
            status = mc_save_work.sync_result;
            if (status >= 0) {
                mc_save_work.file_count = status;
                if (mc_save_work.mode != 0 && status == 0) {
                    mc_save_work.active_slot = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.mc_state = 0;
                    return 100;
                }

                mc_save_work.active_slot = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 0;
                for (i = 0; i < mc_save_work.file_count; i++) {
                    mc_save_work.dir_to_slot[i] = -1;
                }
                for (slot = 0; slot < 8; slot++) {
                    mc_save_work.slot_to_dir[slot] = -1;
                    for (i = 0; i < mc_save_work.file_count; i++) {
                        if (slot == mc_save_work.dir[i].EntryName[13] - '0') {
                            break;
                        }
                    }
                    if (i != mc_save_work.file_count) {
                        mc_save_work.slot_to_dir[slot] = slot;
                        mc_save_work.dir_to_slot[i] = slot;
                    }
                }
                mc_save_work.info_checked = 1;
                result = 1;
                mc_save_work.sub_step = 0;
                mc_save_work.loaded_count = 0;
                mc_save_work.total_to_load = 0;
            } else {
                switch (status) {
                case -1:
                    result = 1000;
                    break;
                case -2:
                    result = 100;
                    mc_save_work.choice = 1;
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
        return result;
    }

    slot = 0;
top:
    {
        s32 none = -1;
        s32 dir = mc_save_work.slot_to_dir[slot];
        s32 step;
        s32 check;

        if (dir == none || mc_save_work.dir_to_slot[mc_save_work.loaded_count] != slot) {
            goto next;
        }

        step = mc_save_work.info_checked;
        if (step == 1) {
            if (mc_save_work.sub_step == 0) {
                mc_save_work.pad_0C = 0;
                check = McSave_PollCardInfo();
                if (check == 0) {
                    mc_save_work.sub_step = step;
                } else if (check != none) {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    return check;
                }
                return result;
            }
            if (mc_save_work.mc_state == 0) {
                sprintf(path, "%s%02d/icon.sys", "/BISLUS-20015", dir);
                if (McSave_OpenReadFile(path) == 0) {
                    mc_save_work.sync_done = 0;
                    mc_save_work.mc_state = 2;
                }
            }
            if (mc_save_work.mc_state == 2 && mc_save_work.sync_done != 0) {
                status = mc_save_work.sync_result;
                if (status >= 0) {
                    mc_save_work.info_checked = 2;
                    mc_save_work.mc_fd = status;
                    mc_save_work.sync_done = 0;
                    mc_save_work.mc_state = 0;
                } else {
                    switch (status) {
                    case -2:
                        mc_save_work.choice = 1;
                        result = 100;
                        break;
                    case -3:
                        result = 30000;
                        break;
                    case -4:
                        mc_save_work.info_checked = 1;
                        mc_save_work.loaded_count++;
                        mc_save_work.total_to_load++;
                        mc_save_work.mc_state = 0;
                        mc_save_work.sync_done = 0;
                        mc_save_work.sub_step = 0;
                        item_w44_h_format_label_text(slot, "Data Damaged.");
                        break;
                    case -5:
                        item_w44_h_format_label_text(slot, "Data Damaged.");
                        break;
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
        } else if (step == 2) {
            if (mc_save_work.sub_step == 1) {
                mc_save_work.pad_0C = 0;
                check = McSave_PollCardInfo();
                if (check == 0) {
                    mc_save_work.sub_step = step;
                } else if (check != none) {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    return check;
                }
                return result;
            }
            if (mc_save_work.mc_state == 0 && McSave_ReadFile(stage_asset_buf_a, 0x104) == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.mc_state = 5;
            }
            if (mc_save_work.mc_state == 5 && mc_save_work.sync_done != 0) {
                status = mc_save_work.sync_result;
                if (status >= 0) {
                    char *title = mc_save_work.slot_titles[slot];
                    sceMcIconSys *icon;
                    void *buf;

                    mc_save_work.info_checked = 3;
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(title, 17);
                    buf = stage_asset_buf_a;
                    icon = buf;
                    COPY_WORDS(title, icon->TitleName, 17);
                    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(label, 32);
                    sprintf(label, "No%1d LV%02d/%s", mc_save_work.slot_titles[slot][0x1F] - 0x4F,
                            (mc_save_work.slot_titles[slot][0x27] - 0x4F) * 10
                                    + (mc_save_work.slot_titles[slot][0x29] - 0x4F),
                            area_names[(s32)mc_save_work.slot_titles[slot][0x3F]]);
                    item_w44_h_format_label_text(slot, label);
                } else {
                    switch (status) {
                    case -1:
                        result = 1000;
                        break;
                    case -2:
                        result = 100;
                        mc_save_work.choice = 1;
                        break;
                    case -4:
                        item_w44_h_format_label_text(slot, "Data Damaged.");
                        break;
                    default:
                        if (status <= -11) {
                            result = 2000;
                        }
                        break;
                    }
                }
            }
        } else if (step == 3) {
            if (mc_save_work.sub_step == 2) {
                mc_save_work.pad_0C = 0;
                check = McSave_PollCardInfo();
                if (check == 0) {
                    mc_save_work.sub_step = step;
                } else if (check != none) {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    return check;
                }
                return result;
            }
            if (mc_save_work.mc_state == 0 && McSave_CloseFile() == 0) {
                mc_save_work.mc_state = 3;
                mc_save_work.sync_done = 0;
            }
            if (mc_save_work.mc_state == 3 && mc_save_work.sync_done != 0) {
                status = mc_save_work.sync_result;
                switch (status) {
                case 0:
                    mc_save_work.info_checked = 1;
                    mc_save_work.loaded_count++;
                    mc_save_work.total_to_load++;
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.sub_step = 0;
                    break;
                case -1:
                    result = 1000;
                    break;
                case -2:
                    result = 100;
                    mc_save_work.choice = 1;
                    break;
                case -4:
                    item_w44_h_format_label_text(slot, "Data Damaged.");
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
next:
    if (++slot < 8) {
        goto top;
    }

    if (mc_save_work.total_to_load == mc_save_work.file_count) {
        result = 2;
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        mc_save_work.sub_step = 0;
        mc_save_work.info_checked = 0;
    }

    return result;
}
