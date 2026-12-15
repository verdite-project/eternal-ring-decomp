#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/eeregs.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/debug.h"
#include "game/enemy.h"
#include "game/libdev.h"
#include "game/script.h"
#include "game/display.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/map.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/ui.h"

s32 main(void) {
    s32 from_ending;
    s32 choice;
    s32 result;

    from_ending = 0;
    game_frame_counter = 0;
    Boot_InitHardware();
    Display_Init();
    Texture_SendTexFlush();
    Boot_InitSubsystems();
    GamePad_Init();
    sceGsSyncV(0);
    sceGsSyncV(0);
card_check:
    choice = 0;
    /* Retail assumes an integer return before checking the card scan. */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(
            &mc_save_work, sizeof(mc_save_work) / sizeof(u32));
    while ((s16)mc_save_work.op_seq < 5) {
        McSave_WatchPorts();
    }

    if (!((mc_save_work.slot_has_data[0] != 0 || mc_save_work.slot_has_data[1] != 0) &&
                (mc_save_work.card_free_kb[0] >= 100 || mc_save_work.card_free_kb[1] >= 100))) {
        while (1) {
            Display_SwapBuffers();
            Pad_Update();
            /* Retail assumes an integer return before reading the pad state. */
            CALL_UNPROTOTYPED(s32, GamePad_Update, (void))();
            pad_buttons_pressed = ~pad_buttons_held;
            PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
            FlushCache(0);
            sceGsSyncPath(0, 0);
            Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
            sceGsSyncPath(0, 0);
            if (mc_save_work.slot_has_data[0] == 0 && mc_save_work.slot_has_data[1] == 0) {
                if (choice == 0) {
                    McSave_DrawColoredPromptBox("Can't save without MEMORY CARD(PS2).", 100, 0x18);
                    item_act_g_draw_element_icon(1, 0xDC, 0x8C, 0xFFFFFC, 0x80, 0x80);
                    Hud_DrawText(0xFA, 0x8C, "OK");
                    item_act_g_draw_element_icon(0, 0x12C, 0x8C, 0xFFFFFC, 0x80, 0x80);
                    Hud_DrawText(0x14A, 0x8C, "Re-check");
                }
            } else if (choice == 0) {
                UiPanel_DrawFrameAtDepth(0x50, 100, 0xFFFFFA, 0x1A4, 0xC, 0xFF);
                Hud_DrawText(0x6C, 0x6E, "Not enough space for save.");
                Hud_DrawText(0xCC, 0x7A, "Min. 100KB needed.");
                item_act_g_draw_element_icon(0, 0xDC, 0xA0, 0xFFFFFC, 0x80, 0x80);
                Hud_DrawText(0xFA, 0xA0, "OK");
                item_act_g_draw_element_icon(1, 0x12C, 0xA0, 0xFFFFFC, 0x80, 0x80);
                Hud_DrawText(0x14A, 0xA0, "Re-check");
            }

            if ((pad_buttons_held & PAD_CROSS) && (pad_buttons_pressed & PAD_CROSS)) {
                choice++;
            }

            if ((pad_buttons_held & PAD_CIRCLE) && (pad_buttons_pressed & PAD_CIRCLE)) {
                choice--;
            }

            if (choice >= 4) {
                break;
            }

            if (choice < -3) {
                break;
            }

            if (choice > 0) {
                choice++;
            }

            if (choice < 0) {
                choice--;
            }

            Sound_StepAndPollBgm();
            FlushCache(0);
            while (*D2_CHCR & D_CHCR_STR) {
            }

            sceGsSyncPath(0, 0);
            TextLog_Flush();
        }
    }

    if (choice < 0) {
        goto card_check;
    }

title:
    Texture_PreloadArea();
menu:
    result = func_00101F20(from_ending);
    if (result != 1) {
        System_ClearWorkBuffers();
        Movie_PlayText0();
        save_camera_anchor.active_flag = 0x47;
        item_w29_c_load_stage_data(equipped_model_buf, 1);
        item_w29_c_init_stage_model(&equipped_weapon_model, equipped_model_buf, 1);
        ring_icon_flags[1] = 1;
        item_icon_flags[1] = 1;
        goto new_game;
    }

    System_ClearWorkBuffers();
    sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 0, 0, 1);
    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 0, result);
    Vram_BackupFrame();
    result = RingMenu_Run(2);
    sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 3, 0x31, 1);
    from_ending = 1;
    if (result != -2) {
        goto menu;
    }

    core_w44_b_init_stage_resources();
    goto load_stage;
new_game:
    Movie_UnusedStub();
    save_camera_anchor.mode_flag = 1;
    save_camera_anchor.vec0[0] = 0.0f;
    save_camera_anchor.vec0[1] = -150.0f;
    save_camera_anchor.vec0[2] = 0.0f;
    save_camera_anchor.vec0[3] = 1.0f;
    save_camera_anchor.vec1[0] = 0.0f;
    save_camera_anchor.vec1[1] = 0.0f;
    save_camera_anchor.vec1[2] = 0.0f;
    save_camera_anchor.vec1[3] = 1.0f;
    Player_UpdateElemPower();
load_stage:
    /* Retail assumes an integer return before reading the saved camera anchor. */
    CALL_UNPROTOTYPED(s32, core_w43_i_init_player_render, (void))();
    current_stage_id = save_camera_anchor.active_flag;
    Memory_ConfigureArenas((s8)save_camera_anchor.mode_flag);
    Hud_Reset();
    /* Retail assumes an integer return before loading the stage arena. */
    CALL_UNPROTOTYPED(s32, core_w43_i_reset_camera_vectors, (void))();
    memory_arena->primary_base = Stage_LoadFile(current_stage_id, memory_arena->primary_base);
    if (memory_arena->primary_base == NULL) {
        goto load_stage;
    }

    Sound_LoadStageSeVoice();
    Sound_LoadStageBgm();
    /* Retail assumes an integer return before checking the streamed audio file. */
    CALL_UNPROTOTYPED(s32, Stage_BeginPlay, (s32))(current_stage_id);
    if (voice_stream_located == 0) {
        while (sceCdSearchFile(&voice_stream_file, "\\VOICE\\VOICEALL.ADX;1") == 0) {
        }

        voice_stream_located = 1;
    }

    Sound_PlayStreamedChunk(current_stage_id);
    core_w32_d_reset_stage_and_spells();
    game_work_state.unk_26C = 0;
    game_work_state.cam_anchor_flag_a = 0;
    /* Retail assumes an integer return here before the frame loop. */
    CALL_UNPROTOTYPED(s32, Sprite_DrawFullscreenOverlayBoth, (s32, s32, s32, s32))(0, 0, 0, 0x80);
    while (1) {
        if (D_0035B844 != 0) {
            D_0035B844--;
        }

        /* Retail assumes an integer return before checking for a stage change. */
        CALL_UNPROTOTYPED(s32, Display_SwapBuffers, (void))();
        if (game_work_state.cam_anchor_flag_b == 1 && player_render_work.death_frames == 0) {
            break;
        }

        Pad_Update();
        GamePad_Update();
        pad_buttons_held = PAD_REPORT_HELD(pad_report);
        pad_debug_buttons_held = PAD_REPORT_HELD(pad_debug_report);
        if (game_work_state.cam_anchor_flag_b == 4) {
            break;
        }

        if (game_work_state.cam_anchor_flag_b == 3) {
            break;
        }

        if (game_work_state.menu_request == 0 && game_work_state.clock_pause_b == 0 &&
                player_render_work.swings_left == 0 && game_work_state.unk_26C == 0 &&
                (pad_buttons_held & PAD_START) && (pad_buttons_pressed & PAD_START)) {
            RingSelectBar_Hide();
            game_work_state.unk_26C = 1;
        }

        if (game_work_state.cam_anchor_flag_b == 0) {
            GameLoop_BeginFrame();
            if (D_0035B844 == 0) {
                if (game_work_state.unk_26C == 0) {
                    TimeOfDay_Tick();
                }

                TimeOfDay_UpdateLight();
                func_001BD028();
            }

            if (game_work_state.menu_request == 0) {
                Player_UpdateControls();
            }

            Stage_CullModelsByArea(current_stage_id);
            Player_FindInteractionTarget();
            Stage_Update();
            tex_ops_c_run_active_callbacks();
            Spell_UpdateAll();
            func_001BA038();
            /* Retail assumes an integer return before the stage lookup. */
            CALL_UNPROTOTYPED(s32, particle_update_all, (void))();
            if (stage_params[current_stage_id].filter_collision_by_side != 0) {
                func_0011E488();
            } else {
                Collision_MoveActors();
            }

            shockwave_update_all();
            ItemDrop_Update();
        }

        Stage_DrawOpaqueModels(current_stage_id);
        Sound_StepAndPollBgm();
        func_00128940();
        Stage_DrawTranslucentModelsAndOverlays(current_stage_id);
        sceGsSyncPath(0, 0);
        if (game_work_state.menu_request == 1) {
            func_0016E638(memory_arena->icon_tex_buf, memory_arena->tail_base);
            game_work_state.menu_request = 2;
        }

        if (game_work_state.menu_request == 2 && func_0016E7C8() == -1) {
            game_work_state.menu_request = 0;
        }

        if (game_work_state.menu_request == 0xA) {
            player_render_work.items_bought = 0;
            ShopMenu_Init(current_stage_id != 0x46, memory_arena->tail_base);
            game_work_state.menu_request = 0x14;
        }

        if (game_work_state.menu_request == 0x14 && ShopMenu_Run() == -1) {
            game_work_state.menu_request = 0;
            Sound_PlayStreamedChunk(current_stage_id);
        }

        if (game_work_state.cam_anchor_flag_b == 0) {
            game_work_state.message_result = MessageWindow_Update();
        } else if (game_work_state.cam_anchor_flag_b == 2 && Player_UpdateItemPickup() != 0) {
            game_work_state.cam_anchor_flag_b = 0;
            game_work_state.clock_pause_b = 0;
        }

        if (game_work_state.cam_anchor_flag_b != 1 &&
                (game_work_state.fade_mode != 3 || game_work_state.fade_level < 0xC8) &&
                game_work_state.unk_26C == 0) {
            Hud_DrawStatusGauges();
        }

        if (game_work_state.unk_26C != 0) {
            game_work_state.unk_26C++;
        }

        if (game_work_state.clock_pause_b == 0 && player_render_work.swings_left == 0 &&
                game_work_state.unk_26C >= 3) {
            sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 0, 0, 1);
            GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 0, 1);
            /* Retail assumes an integer return before checking the dialog trigger. */
            CALL_UNPROTOTYPED(s32, Vram_BackupFrame, (void))();
            if (game_work_state.dialog_trigger == 1) {
                result = RingMenu_Run(1);
            } else {
                result = RingMenu_Run(0);
            }

            sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 3, 0x30, 1);
            pad_buttons_pressed = 0;
            pad_buttons_held = 0;
            Vram_RestoreFrame();
            Ring_UpdateAccessoryFlags();
            game_work_state.dialog_trigger = 0;
            game_work_state.unk_26C = 0;
            game_work_state.clock_pause_b = 0;
            if (result == -2) {
                /* Retail assumes an integer return before marking the reload. */
                CALL_UNPROTOTYPED(s32, Sprite_DrawFullscreenOverlayBoth, (s32, s32, s32, s32))(
                        0, 0, 0, 0x80);
                game_work_state.cam_anchor_flag_b = 4;
            }

            Sound_PlayStreamedChunk(current_stage_id);
        } else {
            FlushCache(0);
            sceGsSyncPath(0, 0);
            CdArchive_UpdateRead();
            game_frame_counter++;
            if (player_render_work.unk_1BC != 0) {
                player_render_work.unk_1BC--;
            }

            game_work_state.unk_290++;
            pad_buttons_pressed = ~pad_buttons_held;
            pad_debug_buttons_pressed = ~pad_debug_buttons_held;
            game_work_state.previous_message_result = game_work_state.message_result;
        }
    }

    if (game_work_state.cam_anchor_flag_b == 1) {
        if (save_camera_anchor.active_flag != 1000) {
            Pad_SetRumble(0, 0, 0);
            core_w44_d_sync_slot_transforms();
            game_loop_c_clear_effect_slots();
            stage_clear_effect_slots();
            shockwave_clear_all();
            game_work_state.cam_anchor_flag_b = 0;
            Sound_FreeStageBanks();
            stage_control = NULL;
            goto load_stage;
        }
    } else if (game_work_state.cam_anchor_flag_b == 3) {
        from_ending = 1;
        Pad_SetRumble(0, 0, 0);
        shockwave_clear_all();
        Sound_FreeStageBanks();
        stage_control = NULL;
        goto title;
    } else if (game_work_state.cam_anchor_flag_b == 4) {
        Pad_SetRumble(0, 0, 0);
        game_loop_c_clear_effect_slots();
        stage_clear_effect_slots();
        shockwave_clear_all();
        game_work_state.cam_anchor_flag_b = 0;
        Sound_FreeStageBanks();
        stage_control = NULL;
        core_w44_b_init_stage_resources();
        goto load_stage;
    } else {
        Pad_SetRumble(0, 0, 0);
        core_w44_d_sync_slot_transforms();
        game_loop_c_clear_effect_slots();
        stage_clear_effect_slots();
        shockwave_clear_all();
        Sound_FreeStageBanks();
        stage_control = NULL;
        goto new_game;
    }

    from_ending = 0;
    Sound_FreeStageBanks();
    Pad_SetRumble(0, 0, 0);
    stage_control = NULL;
    Movie_PlayEndingStaff();
    goto title;
}
