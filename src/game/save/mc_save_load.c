/* Saving to and loading from the memory card: the card states, the file calls, the prompts and the
   save data image. */
#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/input.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/save.h"
#include "game/ui.h"
#include "include_asm.h"
#include "sdk/eekernel.h"
#include "sdk/libmc.h"
#include "sdk/stdio.h"
#include "sdk/string.h"

/* retail calls it with the text alone and no prototype in scope (implicit int) */
extern s32 item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, const char *text);

/* retail called the memory helpers without a prototype in scope (implicit int) */
#define COPY_WORDS CALL_UNPROTOTYPED(s32, Memory_CopyWords, (void *, const void *, s32))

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

            mc_save_work.choice = 1;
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

                mc_save_work.choice = 1;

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

s32 McSave_RequestDir(void) {
    return sceMcGetDir(
            mc_save_work.port, mc_save_work.slot, "/BISLUS-20015??", 0, 8, mc_save_work.dir);
}

void McSave_Noop(void) {}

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

    for (slot = 0; slot < 8; slot++) {
        s32 none = -1;
        s32 dir = mc_save_work.slot_to_dir[slot];
        s32 step;
        s32 check;

        if (dir == none || mc_save_work.dir_to_slot[mc_save_work.loaded_count] != slot) {
            continue;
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
                            (mc_save_work.slot_titles[slot][0x27] - 0x4F) * 10 +
                                    (mc_save_work.slot_titles[slot][0x29] - 0x4F),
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
            /* never read; retail has these 16 zero bytes after the strings, before the jump table */
            static const s32 unused[4] __attribute__((unused)) = { 0 };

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

    if (mc_save_work.total_to_load == mc_save_work.file_count) {
        result = 2;
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
        mc_save_work.sub_step = 0;
        mc_save_work.info_checked = 0;
    }

    return result;
}

s32 McSave_PickSlot(void) {
    u8 unused[0x80]; /* retail reserves a 0x80-byte frame it never reads */
    s32 result = 2;
    s32 choice;

    (void)unused;
    item_w44_h_draw_footer_icons(0);
    choice = item_w44_h_poll_menu_choice(0);
    if (mc_save_work.mode != 0) {
        if (choice > 0) {
            if (mc_save_work.slot_to_dir[choice - 1] != -1) {
                mc_save_work.active_slot = choice - 1;
                result = 3;
                mc_save_work.choice = 0;
                mc_save_work.info_checked = 0;
            }
        } else if (choice == -1) {
            result = -1;
        }
    } else if (choice > 0) {
        mc_save_work.choice = 0;
        mc_save_work.active_slot = choice - 1;
        result = 3;
        mc_save_work.info_checked = 0;
    } else if (choice == -1) {
        result = -1;
    }

    return result;
}

s32 McSave_ConfirmSlot(void) {
    s32 result = 3;
    s32 alpha;

    item_w44_h_draw_footer_icons(0);
    alpha = mc_save_work.frame_counter % 64;
    if (alpha > 32) {
        alpha = 64 - alpha;
    }

    alpha *= 4;
    item_w44_h_poll_menu_choice(-1);
    if (mc_save_work.info_checked == 0 &&
            mc_save_work.slot_to_dir[mc_save_work.active_slot] != -1) {
        mc_save_work.info_checked = 1;
        if (mc_save_work.mode == 0) {
            mc_save_work.choice = 1;
        }
    }

    if (mc_save_work.info_checked == 0) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(120, 120, 330, 32, 255);
            item_act_h_draw_text_fmt_a(134, 125, "Load?");
        } else {
            item_w44_h_draw_panel_default(136, 120, 290, 32, 255);
            item_act_h_draw_text_fmt_a(150, 125, "Save?");
        }

        CALL_UNPROTOTYPED(s32, Hud_DrawSolidRectangle, (s32, s32, s32, s32, s32, s32))(
                248, mc_save_work.choice * 16 + 144, 152, 12, 0x202080, alpha);
        if (mc_save_work.choice == 0) {
            item_act_h_draw_text_fmt_a(276, 144, " Yes ");
            item_act_h_draw_text_fmt_a(276, 160, "_444 No ");
        } else {
            item_act_h_draw_text_fmt_a(276, 144, "_444 Yes ");
            item_act_h_draw_text_fmt_a(276, 160, " No ");
        }

        if ((pad_buttons_held & 0x10) != 0 && (pad_buttons_pressed & 0x10) != 0) {
            mc_save_work.choice = mc_save_work.choice == 0;
        }

        if ((pad_buttons_held & 0x40) != 0 && (pad_buttons_pressed & 0x40) != 0) {
            mc_save_work.choice = mc_save_work.choice == 0;
        }

        if ((pad_buttons_held & 0x4000) != 0 && (pad_buttons_pressed & 0x4000) != 0) {
            if (mc_save_work.choice == 0) {
                mc_save_work.info_checked = 0;
                result = 4;
                mc_save_work.sub_step = 0;
            } else {
                result = 2;
                mc_save_work.info_checked = mc_save_work.sub_step = mc_save_work.sync_done =
                        mc_save_work.mc_state = 0;
            }
        }

        if ((pad_buttons_held & 0x2000) != 0 && (pad_buttons_pressed & 0x2000) != 0) {
            result = 2;
            mc_save_work.info_checked = mc_save_work.sub_step = mc_save_work.sync_done =
                    mc_save_work.mc_state = 0;
        }
    } else if (mc_save_work.info_checked == 1) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(120, 120, 330, 32, 255);
            item_act_h_draw_text_fmt_a(134, 125, "Load?");
        } else {
            item_w44_h_draw_panel_default(128, 120, 310, 32, 255);
            item_act_h_draw_text_fmt_a(142, 125, "Overwrite?");
        }

        CALL_UNPROTOTYPED(s32, Hud_DrawSolidRectangle, (s32, s32, s32, s32, s32, s32))(
                248, mc_save_work.choice * 16 + 144, 152, 12, 0x202080, alpha);
        if (mc_save_work.choice == 0) {
            item_act_h_draw_text_fmt_a(276, 144, " Yes ");
            item_act_h_draw_text_fmt_a(276, 160, "_444 No ");
        } else {
            item_act_h_draw_text_fmt_a(276, 144, "_444 Yes ");
            item_act_h_draw_text_fmt_a(276, 160, " No ");
        }

        if ((pad_buttons_held & 0x10) != 0 && (pad_buttons_pressed & 0x10) != 0) {
            mc_save_work.choice = mc_save_work.choice == 0;
        }

        if ((pad_buttons_held & 0x40) != 0 && (pad_buttons_pressed & 0x40) != 0) {
            mc_save_work.choice = mc_save_work.choice == 0;
        }

        if ((pad_buttons_held & 0x4000) != 0 && (pad_buttons_pressed & 0x4000) != 0) {
            if (mc_save_work.choice == 0) {
                mc_save_work.info_checked = 0;
                result = 4;
                mc_save_work.sub_step = 0;
            } else {
                result = 2;
                mc_save_work.info_checked = mc_save_work.sub_step = mc_save_work.sync_done =
                        mc_save_work.mc_state = 0;
            }
        }

        if ((pad_buttons_held & 0x2000) != 0 && (pad_buttons_pressed & 0x2000) != 0) {
            result = 2;
            mc_save_work.info_checked = mc_save_work.sub_step = mc_save_work.sync_done =
                    mc_save_work.mc_state = 0;
        }
    }

    return result;
}

s32 McSave_CreateSlotDirectory(void) {
    char path[0x80];
    McSaveWork *work = &mc_save_work;
    s32 slot = work->active_slot;
    s32 *dirs = work->slot_to_dir;
    uptr table_offset = (uptr)dirs - (uptr)work;
    /* The signed distance back to slot zero keeps one lookup base for the read and return. */
    sptr to_first = (sptr)dirs - (sptr)&dirs[slot];
    uptr slot_base = (uptr)work - to_first;
    McSlotDirectoryAddress directory;

    directory.addr = slot_base + table_offset;
    if (*directory.entry == -1) {
        sprintf(path, "%s%02d", "/BISLUS-20015", slot);

        return sceMcMkdir(work->port, work->slot, path);
    }

    /* An existing directory leaves the slot base as the result, not a card status. */
    return (s32)slot_base;
}

s32 McSave_OpenWriteFile(char *path) {
    return sceMcOpen(mc_save_work.port, mc_save_work.slot, path, 0x203);
}

s32 McSave_OpenReadFile(char *path) {
    return sceMcOpen(mc_save_work.port, mc_save_work.slot, path, 1);
}

s32 McSave_WriteFile(void *buf, s32 size) {
    return sceMcWrite(mc_save_work.mc_fd, buf, size);
}

s32 McSave_ReadFile(void *buf, s32 size) {
    return sceMcRead(mc_save_work.mc_fd, buf, size);
}

s32 McSave_CloseFile(void) {
    return sceMcClose(mc_save_work.mc_fd);
}

s32 func_001C3118(void) {
    McSaveWork *work = &mc_save_work;
    char path[0x80];
    s32 result = 4;
    s32 status;
    s32 check;

    item_w44_h_draw_panel_default(64, 100, 460, 12, 255);
    item_act_h_draw_text_fmt_a(244, 110, "Saving...");
    item_act_h_draw_text_fmt_a(96, 122, "Please do not remove MEMORY CARD(PS2).");
    if (work->sub_step == 0) {
        mc_save_work.pad_0C = 0;
        check = McSave_PollCardInfo();
        if (check == 0) {
            work->sub_step = 1;
        } else if (check != -1) {
            work->mc_state = 0;
            work->sync_done = 0;

            return check;
        }

        return result;
    }

    if (work->mc_state == 0 && work->info_checked == 0) {
        if (work->slot_to_dir[work->active_slot] == -1) {
            if (work->free_blocks < MC_SAVE_SLOT_KB) {
                return 30000;
            }

            if (McSave_CreateSlotDirectory() == 0) {
                work->sync_done = 0;
                work->mc_state = 11;
            }
        } else {
            work->info_checked = 1;
        }
    }

    if (work->info_checked == 0) {
        if (work->mc_state == 11 && work->sync_done != 0) {
            status = work->sync_result;
            switch (status) {
            case 0:
                work->sync_done = 0;
                work->info_checked = 1;
                work->mc_state = 0;
                break;
            case -2:
                work->choice = 1;
                result = 100;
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
    } else if (work->info_checked == 1) {
        if (work->sub_step == 1) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 2;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0) {
            if (mc_save_work.slot_to_dir[work->active_slot] == -1) {
                work->slot_to_dir[work->active_slot] = work->active_slot;
            }

            sprintf(path, "%s%02d/%s", "/BISLUS-20015", work->slot_to_dir[work->active_slot],
                    "ETERNAL.ICO");
            if (McSave_OpenWriteFile(path) == 0) {
                work->sync_done = 0;
                work->mc_state = 2;
            }
        }

        if (work->mc_state == 2 && work->sync_done != 0) {
            status = mc_save_work.sync_result;
            if (status >= 0) {
                work->info_checked = 2;
                work->mc_fd = status;
                work->sync_done = 0;
                work->mc_state = 0;
            } else {
                switch (status) {
                case -2:
                    work->choice = 1;
                    result = 100;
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
    } else if (work->info_checked == 2) {
        if (work->sub_step == 2) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 3;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0) {
            McSave_CallbackStubA();
            if (McSave_WriteFile(stage_asset_buf_c, 0x9120) == 0) {
                work->sync_done = 0;
                work->mc_state = 6;
            }
        }

        if (work->mc_state == 6 && work->sync_done != 0) {
            status = work->sync_result;
            if (status >= 0) {
                work->sync_done = 0;
                work->info_checked = 3;
                work->mc_state = 0;
            } else {
                switch (status) {
                case -1:
                    result = 1000;
                    break;
                case -2:
                    work->choice = 1;
                    result = 100;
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
    } else if (work->info_checked == 3) {
        if (work->sub_step == 3) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 4;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0 && McSave_CloseFile() == 0) {
            work->mc_state = 3;
            work->sync_done = 0;
        }

        if (work->mc_state == 3 && work->sync_done != 0) {
            status = work->sync_result;
            switch (status) {
            case 0:
                work->sync_done = 0;
                work->info_checked = 4;
                work->mc_state = 0;
                break;
            case -1:
                result = 1000;
                break;
            case -2:
                work->choice = 1;
                result = 100;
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
    } else if (work->info_checked == 4) {
        if (work->sub_step == 4) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 5;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0) {
            sprintf(path, "%s%02d/icon.sys", "/BISLUS-20015", work->slot_to_dir[work->active_slot]);
            if (McSave_OpenWriteFile(path) == 0) {
                work->sync_done = 0;
                work->mc_state = 2;
            }
        }

        if (work->mc_state == 2 && work->sync_done != 0) {
            status = work->sync_result;
            if (status >= 0) {
                work->mc_fd = status;
                work->info_checked = 5;
                work->sync_done = 0;
                work->mc_state = 0;
            } else {
                switch (status) {
                case -2:
                    work->choice = 1;
                    result = 100;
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
    } else if (work->info_checked == 5) {
        if (work->sub_step == 5) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 6;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0) {
            McSave_BuildIconSys();
            if (McSave_WriteFile(stage_asset_buf_a, sizeof(sceMcIconSys)) == 0) {
                work->sync_done = 0;
                work->mc_state = 6;
            }
        }

        if (work->mc_state == 6 && work->sync_done != 0) {
            status = work->sync_result;
            if (status >= 0) {
                work->sync_done = 0;
                work->info_checked = 6;
                work->mc_state = 0;
            } else {
                switch (status) {
                case -1:
                    result = 1000;
                    break;
                case -2:
                    work->choice = 1;
                    result = 100;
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
    } else if (work->info_checked == 6) {
        if (work->sub_step == 6) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 7;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0 && McSave_CloseFile() == 0) {
            work->mc_state = 3;
            work->sync_done = 0;
        }

        if (work->mc_state == 3 && work->sync_done != 0) {
            status = work->sync_result;
            switch (status) {
            case 0:
                work->info_checked = 7;
                mc_save_work.mc_state = 0;
                work->sync_done = 0;
                break;
            case -1:
                result = 1000;
                break;
            case -2:
                work->choice = 1;
                result = 100;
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
    } else if (work->info_checked == 7) {
        if (work->sub_step == 7) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 8;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0) {
            sprintf(path, "%s%02d%s%02d", "/BISLUS-20015", work->slot_to_dir[work->active_slot],
                    "/BISLUS-20015", work->slot_to_dir[work->active_slot]);
            if (McSave_OpenWriteFile(path) == 0) {
                work->sync_done = 0;
                work->mc_state = 2;
            }
        }

        if (work->mc_state == 2 && work->sync_done != 0) {
            status = work->sync_result;
            if (status >= 0) {
                work->mc_fd = status;
                work->info_checked = 8;
                work->sync_done = 0;
                work->mc_state = 0;
            } else {
                switch (status) {
                case -2:
                    work->choice = 1;
                    result = 100;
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
    } else if (work->info_checked == 8) {
        if (work->sub_step == 8) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 9;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0) {
            SaveData_PackBuffer();
            if (McSave_WriteFile(stage_asset_buf_a, 0xE800) == 0) {
                work->sync_done = 0;
                work->mc_state = 6;
            }
        }

        if (work->mc_state == 6 && work->sync_done != 0) {
            status = work->sync_result;
            if (status >= 0) {
                work->sync_done = 0;
                work->info_checked = 9;
                work->mc_state = 0;
            } else {
                switch (status) {
                case -1:
                    result = 1000;
                    break;
                case -2:
                    work->choice = 1;
                    result = 100;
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
    } else if (work->info_checked == 9) {
        if (work->sub_step == 9) {
            mc_save_work.pad_0C = 0;
            check = McSave_PollCardInfo();
            if (check == 0) {
                work->sub_step = 10;
            } else if (check != -1) {
                work->mc_state = 0;
                work->sync_done = 0;

                return check;
            }

            return result;
        }

        if (work->mc_state == 0 && McSave_CloseFile() == 0) {
            work->mc_state = 3;
            work->sync_done = 0;
        }

        if (work->mc_state == 3 && work->sync_done != 0) {
            status = work->sync_result;
            switch (status) {
            case 0:
                result = -2;
                break;
            case -1:
                result = 1000;
                break;
            case -2:
                work->choice = 1;
                result = 100;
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

s32 McSave_AskFormat(void) {
    s32 result;
    s32 alpha;

    alpha = mc_save_work.frame_counter % 64;
    if (alpha > 32) {
        alpha = 64 - alpha;
    }

    alpha *= 4;
    item_w44_h_draw_footer_icons(0);
    item_w44_h_draw_panel_default(50, 100, 480, 36, 255);
    item_act_h_draw_text_fmt_a(104, 105, "MEMORY CARD(PS2) is not formatted.");
    item_act_h_draw_text_fmt_a(172, 117, "Do you wish to format?");
    CALL_UNPROTOTYPED(s32, Hud_DrawSolidRectangle, (s32, s32, s32, s32, s32, s32))(
            240, mc_save_work.choice * 14 + 134, 152, 12, 0x202080, alpha);
    if (mc_save_work.choice == 0) {
        item_act_h_draw_text_fmt_a(272, 134, " Yes ");
        item_act_h_draw_text_fmt_a(272, 148, "_444 No ");
    } else {
        item_act_h_draw_text_fmt_a(272, 134, "_444 Yes ");
        item_act_h_draw_text_fmt_a(272, 148, " No ");
    }

    result = 100;
    if ((pad_buttons_held & 0x10) != 0 && (pad_buttons_pressed & 0x10) != 0) {
        mc_save_work.choice = mc_save_work.choice == 0;
    }

    if ((pad_buttons_held & 0x40) != 0 && (pad_buttons_pressed & 0x40) != 0) {
        mc_save_work.choice = mc_save_work.choice == 0;
    }

    if ((pad_buttons_held & 0x4000) != 0 && (pad_buttons_pressed & 0x4000) != 0) {
        if (mc_save_work.choice == 0) {
            mc_save_work.sub_step = 0;
            result = 200;
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
        } else {
            mc_save_work.mc_state = 0;
            result = 300;
            mc_save_work.sync_done = 0;
        }
    }

    if ((pad_buttons_held & 0x2000) != 0 && (pad_buttons_pressed & 0x2000) != 0) {
        result = 300;
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
    }

    return result;
}

s32 McSave_AskCheckAgain(void) {
    s32 result = 300;
    s32 alpha;

    alpha = mc_save_work.frame_counter % 64;
    if (alpha > 32) {
        alpha = 64 - alpha;
    }

    alpha *= 4;
    item_w44_h_draw_footer_icons(0);
    item_w44_h_draw_panel_default(24, 100, 520, 36, 255);
    item_act_h_draw_text_fmt_a(56, 105, "MEMORY CARD(PS2) must be formatted to save.");
    item_act_h_draw_text_fmt_a(120, 117, "Check MEMORY CARD(PS2) again?");
    CALL_UNPROTOTYPED(s32, Hud_DrawSolidRectangle, (s32, s32, s32, s32, s32, s32))(
            240, mc_save_work.choice * 14 + 134, 152, 12, 0x202080, alpha);
    if (mc_save_work.choice == 0) {
        item_act_h_draw_text_fmt_a(272, 134, " Yes ");
        item_act_h_draw_text_fmt_a(272, 148, "_444 No ");
    } else {
        item_act_h_draw_text_fmt_a(272, 134, "_444 Yes ");
        item_act_h_draw_text_fmt_a(272, 148, " No ");
    }

    if ((pad_buttons_held & 0x10) != 0 && (pad_buttons_pressed & 0x10) != 0) {
        mc_save_work.choice = mc_save_work.choice == 0;
    }

    if ((pad_buttons_held & 0x40) != 0 && (pad_buttons_pressed & 0x40) != 0) {
        mc_save_work.choice = mc_save_work.choice == 0;
    }

    if ((pad_buttons_held & 0x4000) != 0 && (pad_buttons_pressed & 0x4000) != 0) {
        if (mc_save_work.choice == 0) {
            mc_save_work.mc_state = 0;
            mc_save_work.sync_done = 0;
            result = 0;
            mc_save_work.info_checked = 0;
        } else {
            mc_save_work.mc_state = 0;
            result = -1;
            mc_save_work.sync_done = 0;
        }
    }

    if ((pad_buttons_held & 0x2000) != 0 && (pad_buttons_pressed & 0x2000) != 0) {
        result = -1;
        mc_save_work.mc_state = 0;
        mc_save_work.sync_done = 0;
    }

    return result;
}

s32 McSave_FormatCard(void) {
    return sceMcFormat(mc_save_work.port, mc_save_work.slot);
}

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

s32 McSave_ShowCardSwitched(void) {
    s32 result = 0;

    CALL_UNPROTOTYPED(s32, item_w44_h_draw_footer_icons, (s32))(1);
    if (mc_save_work.pending_op == 4 && mc_save_work.info_checked != 0) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(56, 100, 460, 12, 255);
            item_act_h_draw_text_fmt_a(156, 110, "MEMORY CARD(PS2) switched.");
            item_act_h_draw_text_fmt_a(226, 122, "Load failed.");
        } else {
            item_w44_h_draw_panel_default(40, 100, 500, 12, 255);
            item_act_h_draw_text_fmt_a(152, 110, "MEMORY CARD(PS2) switched.");
            item_act_h_draw_text_fmt_a(120, 122, "Validity of data not guaranteed.");
        }

        if ((pad_buttons_held & 0x2000) != 0) {
            result = !(pad_buttons_pressed & 0x2000) ? 0 : -2;
        }
    } else {
        item_w44_h_draw_panel_default(64, 100, 460, 12, 255);
        item_act_h_draw_text_fmt_a(164, 110, "MEMORY CARD(PS2) switched.");
        item_act_h_draw_text_fmt_a(244, 122, "Check again.");
        if ((pad_buttons_held & 0x2000) != 0) {
            result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
        }
    }

    return result;
}

s32 McSave_ShowCardRemoved(void) {
    s32 result = 0;

    CALL_UNPROTOTYPED(s32, item_w44_h_draw_footer_icons, (s32))(1);
    if (mc_save_work.pending_op == 0) {
        if (mc_save_work.card_type == 1 || mc_save_work.card_type == 3) {
            McSave_DrawPromptBox("Please insert MEMORY CARD(PS2)", 100, 20);
        } else {
            McSave_DrawPromptBox("No MEMORY CARD(PS2) detected.", 100, 17);
        }
    } else if (mc_save_work.pending_op == 4 && mc_save_work.info_checked != 0) {
        if (mc_save_work.mode != 0) {
            item_w44_h_draw_panel_default(72, 100, 440, 12, 255);
            item_act_h_draw_text_fmt_a(162, 110, "MEMORY CARD(PS2) removed.");
            item_act_h_draw_text_fmt_a(232, 122, "Load failed.");
        } else {
            item_w44_h_draw_panel_default(40, 100, 500, 12, 255);
            item_act_h_draw_text_fmt_a(152, 110, "MEMORY CARD(PS2) removed.");
            item_act_h_draw_text_fmt_a(120, 122, "Validity of data not guaranteed.");
        }
    } else {
        McSave_DrawPromptBox("MEMORY CARD(PS2) removed.", 100, 18);
    }

    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowFormatFailed(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Format failed.", 100, 13);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowLoadFailed(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Load Data failed.", 100, 15);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoSavedData(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("No saved data.", 100, 15);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowInsertCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("Please insert MEMORY CARD(PS2)", 100, 19);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoCard(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    McSave_DrawPromptBox("No MEMORY CARD(PS2) detected.", 100, 20);
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

s32 McSave_ShowNoSpace(void) {
    s32 result = 0;

    item_w44_h_draw_footer_icons(1);
    item_w44_h_draw_panel_default(80, 100, 420, 12, 255);
    item_act_h_draw_text_fmt_a(160, 110, "Not enough space for save.");
    item_act_h_draw_text_fmt_a(200, 122, "Min. 100KB needed.");
    if ((pad_buttons_held & 0x2000) != 0) {
        result = !(pad_buttons_pressed & 0x2000) ? 0 : -1;
    }

    return result;
}

void McSave_DrawPromptBox(const char *text, s32 text_y, s32 char_count) {
    s32 box_x = (30 - char_count) * 8;

    item_w44_h_draw_panel_default(box_x, text_y, (char_count + 1) * 20 + 10, 0, 255);
    item_act_h_draw_text_fmt_a(box_x + 14, text_y + 10, text);
}

void McSave_DrawColoredPromptBox(const char *text, s32 text_y, s32 char_count) {
    s32 box_x = (30 - char_count) * 8;

    UiPanel_DrawFrameAtDepth(box_x, text_y, 0xFFFFFA, (char_count + 1) * 20 + 10, 0, 255);
    Hud_DrawText(box_x + 14, text_y + 10, text);
}

void SaveData_PackBuffer(void) {
    void *buf = stage_asset_buf_a;
    SavePackBuffer *pack = buf;

    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(pack, 0x3A00);
    core_w44_d_sync_slot_transforms();
    Vector_Copy(save_camera_anchor.vec0, game_camera.pos);
    Vector_Copy(save_camera_anchor.vec1, game_camera.rot);
    save_camera_anchor.active_flag = current_stage_id;
    COPY_WORDS(pack->clock_state, &game_clock_state, 6);
    COPY_WORDS(pack->render_work, &player_render_work, 0x80);
    COPY_WORDS(pack->game_work, &game_work_state, 0x140);
    COPY_WORDS(pack->field_state_a, stage_world_flags, 0x640);
    COPY_WORDS(pack->field_state_b, stage_field_state_b, 0x190);
    COPY_WORDS(pack->entity_spawn_flags, stage_entity_spawn_flags,
            sizeof(StageEntitySpawnFlags) / sizeof(u32));
    COPY_WORDS(pack->camera_anchor, &save_camera_anchor, 0x10);
    COPY_WORDS(pack->map_state_a, stage_prop_placements, 0x1400);
    COPY_WORDS(pack->map_state_b, stage_actor_placements, 0x1400);
    COPY_WORDS(pack->item_flags_a, ring_icon_flags, 4);
    COPY_WORDS(pack->item_flags_b, item_icon_flags, 0x20);
    COPY_WORDS(pack->ring_counts, ring_owned_counts, 0x20);
    COPY_WORDS(pack->magic_levels, magic_level_table, 0x10);
    pack->valid = 1;
    FlushCache(0);
}

s32 SaveData_UnpackBuffer(void) {
    void *buf = stage_asset_buf_a;
    SavePackBuffer *pack = buf;

    if (pack->valid != 1) {
        return 1;
    }

    COPY_WORDS(&game_clock_state, pack->clock_state, 6);
    COPY_WORDS(&player_render_work, pack->render_work, 0x80);
    COPY_WORDS(&game_work_state, pack->game_work, 0x140);
    COPY_WORDS(stage_world_flags, pack->field_state_a, 0x640);
    COPY_WORDS(stage_field_state_b, pack->field_state_b, 0x190);
    COPY_WORDS(stage_entity_spawn_flags, pack->entity_spawn_flags,
            sizeof(StageEntitySpawnFlags) / sizeof(u32));
    COPY_WORDS(&save_camera_anchor, pack->camera_anchor, 0x10);
    COPY_WORDS(stage_prop_placements, pack->map_state_a, 0x1400);
    COPY_WORDS(stage_actor_placements, pack->map_state_b, 0x1400);
    COPY_WORDS(ring_icon_flags, pack->item_flags_a, 4);
    COPY_WORDS(item_icon_flags, pack->item_flags_b, 0x20);
    COPY_WORDS(ring_owned_counts, pack->ring_counts, 0x20);
    COPY_WORDS(magic_level_table, pack->magic_levels, 0x10);
    game_work_state.dialog_trigger = 0;
    game_work_state.ring_menu_open_timer = 0;
    game_work_state.clock_pause_b = 0;

    return 0;
}

void McSave_BuildIconSys(void) {
    char *names[3] = { "ETERNAL.ICO", "ETERNAL.ICO", "ETERNAL.ICO" };
    sceVu0IVECTOR bg_color[4] = { { 0x80, 0, 0, 0 }, { 0, 0x80, 0, 0 }, { 0, 0, 0x80, 0 },
        { 0x80, 0x80, 0x80, 0 } };
    sceVu0FVECTOR light_dir[3] = { { 0.5f, 0.5f, 0.5f, 0.0f }, { 0.0f, -0.4f, -0.1f, 0.0f },
        { -0.5f, -0.5f, 0.5f, 0.0f } };
    sceVu0FVECTOR light_color[3] = { { 0.48f, 0.48f, 0.03f, 0.0f }, { 0.5f, 0.33f, 0.2f, 0.0f },
        { 0.14f, 0.14f, 0.38f, 0.0f } };
    sceVu0FVECTOR ambient = { 0.5f, 0.5f, 0.5f, 0.0f };
    void *buf = stage_asset_buf_a;
    sceMcIconSys *icon = buf;
    void *filename;
    s32 i;

    /* Retail calls the clear routine with an implicit integer result. */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(icon, sizeof(*icon) / sizeof(u32));
    {
        const char *signature = "PS2D";
        void *reserved = &icon->Reserv1;
        u8 *terminator = reserved;

        /* The literal keeps the four-byte copy aligned. The terminator occupies the first reserved byte. */
        memcpy(icon->Head, "PS2D", sizeof(icon->Head));
        *terminator = signature[sizeof(icon->Head)];
    }
    mc_icon_title[0x1F] = mc_save_work.slot_to_dir[mc_save_work.active_slot] + 0x50;
    mc_icon_title[0x27] = game_work_state.level / 10 + 0x4F;
    mc_icon_title[0x29] = game_work_state.level % 10 + 0x4F;
    mc_icon_title[0x3F] = game_work_state.dialog_id;
    COPY_WORDS(icon->TitleName, mc_icon_title, sizeof(icon->TitleName) / sizeof(u32));
    icon->OffsLF = 0x20;
    icon->TransRate = 0x60;
    for (i = 0; i < 4; i++) {
        Vector_CopyQuadword(icon->BgColor[i], bg_color[i]);
    }

    for (i = 0; i < 3; i++) {
        Vector_Copy(icon->LightDir[i], light_dir[i]);
    }

    for (i = 0; i < 3; i++) {
        Vector_Copy(icon->LightColor[i], light_color[i]);
    }

    Vector_Copy(icon->Ambient, ambient);
    filename = icon->FnameView;
    strcpy(filename, names[0]);
    filename = icon->FnameCopy;
    strcpy(filename, names[1]);
    filename = icon->FnameDel;
    strcpy(filename, names[2]);
}
