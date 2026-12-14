/*
 * func_001C3118 (0x1C3118): exact; waits on func_001C2448.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001C3118.headers.diff.
 */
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
            if (work->free_blocks < 100) {
                return 30000;
            }

            if (func_001C2FC8() == 0) {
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

            sprintf(path, "%s%02d/%s", "/BISLUS-20015", work->slot_to_dir[work->active_slot], "ETERNAL.ICO");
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
            func_001C4B40();
            if (McSave_WriteFile(stage_asset_buf_a, 0x3D0) == 0) {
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
            sprintf(path, "%s%02d%s%02d", "/BISLUS-20015", work->slot_to_dir[work->active_slot], "/BISLUS-20015", work->slot_to_dir[work->active_slot]);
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
