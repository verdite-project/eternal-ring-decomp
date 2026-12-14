/*
 * McSave_WatchPorts (0x1C1E38): near 8 of 158.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * In this draft the function is still called func_001C1E38.
 */
s32 func_001C1E38(void) {
    s32 has_data = 0;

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
                if (mc_save_work.card_type == 2) {
                    mc_save_work.slot_has_data[mc_save_work.port] = 1;
                    has_data = 1;
                } else {
                    if (mc_save_work.port == 0) {
                        mc_save_work.slot_has_data[0] = 0;
                        mc_save_work.card_free_kb[0] = 0;
                    } else {
                        mc_save_work.slot_has_data[1] = 0;
                        mc_save_work.card_free_kb[1] = 0;
                    }
                    has_data = 0;
                }
                break;
            case -2:
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 0;
                mc_save_work.current_op = 1;
                if (mc_save_work.card_type == 2) {
                    mc_save_work.slot_has_data[mc_save_work.port] = 1;
                    has_data = 1;
                } else {
                    has_data = 0;
                    mc_save_work.slot_has_data[mc_save_work.port] = 0;
                }
                break;
            default:
                mc_save_work.current_op = 1;
                mc_save_work.mc_state = 0;
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 0;
                if (mc_save_work.port == 0) {
                    mc_save_work.slot_has_data[0] = 0;
                    mc_save_work.card_free_kb[0] = 0;
                } else {
                    mc_save_work.slot_has_data[1] = 0;
                    mc_save_work.card_free_kb[1] = 0;
                }
                has_data = 0;
                break;
            }
        }
    } else if (mc_save_work.current_op == 1) {
        if (mc_save_work.card_type == 2 && mc_save_work.slot_has_data[mc_save_work.port] != 0) {
            s32 status = McSave_CheckDirectory();

            if (status != 1) {
                if (status == 2) {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.info_checked = 0;
                    mc_save_work.card_free_kb[mc_save_work.port]
                        = mc_save_work.free_blocks + mc_save_work.file_count * 100;
                } else {
                    mc_save_work.mc_state = 0;
                    mc_save_work.sync_done = 0;
                    mc_save_work.info_checked = 0;
                    mc_save_work.card_free_kb[mc_save_work.port] = 8000;
                }
                mc_save_work.current_op = 0;
                mc_save_work.port = mc_save_work.port == 0;
                mc_save_work.op_seq++;
            }
        } else {
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            mc_save_work.info_checked = 0;
            mc_save_work.card_free_kb[mc_save_work.port] = 0;
            mc_save_work.slot_has_data[mc_save_work.port] = 0;
            mc_save_work.current_op = 0;
            mc_save_work.port = mc_save_work.port == 0;
            mc_save_work.op_seq++;
        }
    }
    if (sceMcSync(1, &mc_save_work.sync_cmd, &mc_save_work.sync_result) == 1) {
        mc_save_work.sync_done = mc_save_work.sync_cmd;
    }
    return has_data;
}
