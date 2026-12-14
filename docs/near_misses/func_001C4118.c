/*
 * func_001C4118 (0x1C4118): exact; waits on func_001C3118.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
s32 func_001C4118(void) {
    McSaveWork *work = &mc_save_work;
    s32 result = 200;

    if (work->sub_step == 0) {
        s32 check;

        work->pad_0C = 0;
        check = McSave_PollCardInfo();
        if (check == 0) {
            work->sub_step = 1;
        } else if (check != -1) {
            work->mc_state = 0;
            work->sync_done = 0;
            return check;
        }

        return 200;
    }

    if (work->mc_state == 0 && McSave_FormatCard() == 0) {
        work->mc_state = 16;
        work->sync_done = 0;
        work->info_checked = 0;
    }

    item_w44_h_draw_panel_default(64, 100, 460, 12, 255);
    item_act_h_draw_text_fmt_a(224, 110, "Formatting...");
    item_act_h_draw_text_fmt_a(96, 122, "Please do not remove MEMORY CARD(PS2).");
    if (work->mc_state == 16) {
        s32 status = work->sync_result;

        if (work->sync_done != 0) {
            if (status == 0) {
                work->sync_done = 0;
                work->info_checked = 1;
                result = 0;
                work->mc_state = 0;
            } else if (status < 0) {
                result = 3000;
            }
        }
    }

    return result;
}
