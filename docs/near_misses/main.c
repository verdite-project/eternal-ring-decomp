/*
 * main (0x1000C0): first full draft, 241 off on an opcode-aligned diff (735 against 732
 * instructions). Not part of the build (docs/NEAR_MISSES.md says how to try it).
 * Needs the header change in main.headers.diff. The six string symbols are declared here
 * instead of being defined: they belong to this file in retail.
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/eeregs.h"
#include "game/core.h"
#include "game/debug.h"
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

s32 func_00101F20(s32 mode);
u8 *func_00116450(s32 stage, u8 *arena);
void func_00117630(s32 stage);
void func_00117FC0(s32 stage);
void func_00119FE0(void);
void func_0011E488(void);
void func_0011F818(void);
void func_001245A8(void);
s32 func_001750F0(void);
void func_00178C60(GameWork *work);
void func_0017DA70(void);
void func_001BA038(void);
extern s8 D_00353E00[];
extern s8 D_00353E28[];
extern s8 D_00353E38[];
extern s8 D_00353E58[];
extern s8 D_00353E70[];
extern s8 D_0035B800[];
extern s8 D_0021E741;
extern s8 D_0021E731;
extern struct sceCdlFILE D_00340940;

int main(void) {
    s32 from_ending;
    s32 choice;
    s32 stage;
    s32 result;
    s32 mode;

    from_ending = 0;
    game_frame_counter = 0;
    Boot_InitHardware();
    Display_Init();
    Texture_SendTexFlush();
    Boot_InitSubsystems();
    GamePad_Init();
    sceGsSyncV(0);
    sceGsSyncV(0);

    do {
        choice = 0;
        Memory_ZeroWords(&mc_save_work, 0x140);
        while ((s16)mc_save_work.op_seq < 5) {
            McSave_WatchPorts();
        }
        if (!((mc_save_work.slot_has_data[0] != 0 || mc_save_work.slot_has_data[1] != 0) &&
                (mc_save_work.card_free_kb[0] >= 100 || mc_save_work.card_free_kb[1] >= 100))) {
            while (1) {
                Display_SwapBuffers();
                Pad_Update();
                GamePad_Update();
                pad_buttons_pressed = ~pad_buttons_held;
                PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
                FlushCache(0);
                sceGsSyncPath(0, 0);
                Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
                sceGsSyncPath(0, 0);
                if (mc_save_work.slot_has_data[0] == 0 && mc_save_work.slot_has_data[1] == 0) {
                    if (choice == 0) {
                        McSave_DrawColoredPromptBox(D_00353E00, 100, 0x18);
                        item_act_g_draw_element_icon(1, 0xDC, 0x8C, 0xFFFFFC, 0x80, 0x80);
                        func_00177858(0xFA, 0x8C, D_0035B800);
                        item_act_g_draw_element_icon(0, 0x12C, 0x8C, 0xFFFFFC, 0x80, 0x80);
                        func_00177858(0x14A, 0x8C, D_00353E28);
                    }
                } else if (choice == 0) {
                    func_00175DD8(0x50, 100, 0xFFFFFA, 0x1A4, 0xC, 0xFF);
                    func_00177858(0x6C, 0x6E, D_00353E38);
                    func_00177858(0xCC, 0x7A, D_00353E58);
                    item_act_g_draw_element_icon(0, 0xDC, 0xA0, 0xFFFFFC, 0x80, 0x80);
                    func_00177858(0xFA, 0xA0, D_0035B800);
                    item_act_g_draw_element_icon(1, 0x12C, 0xA0, 0xFFFFFC, 0x80, 0x80);
                    func_00177858(0x14A, 0xA0, D_00353E28);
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
    } while (choice < 0);

    while (1) {
        Texture_PreloadArea();
        while (1) {
            result = func_00101F20(from_ending);
            if (result != 1) {
                System_ClearWorkBuffers();
                Movie_PlayText0();
                save_camera_anchor.active_flag = 0x47;
                item_w29_c_load_stage_data(D_0035B864, 1);
                item_w29_c_init_stage_model(&D_00204360, D_0035B864, 1);
                D_0021E741 = 1;
                D_0021E731 = 1;
                goto new_game;
            }
            System_ClearWorkBuffers();
            sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 0, 0, 1);
            GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 0, result);
            Vram_BackupFrame();
            result = RingMenu_Run(2);
            sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 3, 0x31, 1);
            from_ending = 1;
            if (result == -2) {
                break;
            }
        }
        core_w44_b_init_stage_resources();
        goto load_stage;

    new_game:
        Movie_UnusedStub();
        save_camera_anchor.vec1[3] = 1.0f;
        save_camera_anchor.mode_flag = 1;
        save_camera_anchor.vec0[1] = -150.0f;
        save_camera_anchor.vec0[0] = 0.0f;
        save_camera_anchor.vec0[2] = 0.0f;
        save_camera_anchor.vec0[3] = 1.0f;
        save_camera_anchor.vec1[0] = 0.0f;
        save_camera_anchor.vec1[1] = 0.0f;
        save_camera_anchor.vec1[2] = 0.0f;
        Player_UpdateElemPower();

    load_stage:
        do {
            core_w43_i_init_player_render();
            current_stage_id = save_camera_anchor.active_flag;
            Memory_ConfigureArenas((s8)save_camera_anchor.mode_flag);
            Hud_Reset();
            core_w43_i_reset_camera_vectors();
            memory_arena->primary_base = func_00116450(current_stage_id, memory_arena->primary_base);
        } while (memory_arena->primary_base == NULL);
        Sound_LoadStageSeVoice();
        Sound_LoadStageBgm();
        Stage_BeginPlay();
        stage = current_stage_id;
        if (D_0035C1D0 == 0) {
            while (sceCdSearchFile(&D_00340940, D_00353E70) == 0) {
            }
            D_0035C1D0 = 1;
        }
        Sound_PlayStreamedChunk(stage);
        core_w32_d_reset_stage_and_spells();
        game_work_state.unk_26C = 0;
        game_work_state.cam_anchor_flag_a = 0;
        Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
        goto frame_end;

        do {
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
                    player_render_work.pad_C0[1] == 0 && game_work_state.unk_26C == 0 &&
                    (pad_buttons_held & PAD_START) && (pad_buttons_pressed & PAD_START)) {
                item_act_f_close_quick_item_bar();
                game_work_state.unk_26C = 1;
            }
            stage = current_stage_id;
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
                    func_00119FE0();
                }
                Stage_CullModelsByArea();
                func_001245A8();
                Stage_Update();
                tex_ops_c_run_active_callbacks();
                func_0017DA70();
                func_001BA038();
                particle_update_all();
                if (D_001F5910[current_stage_id].unk_00 != 0) {
                    func_0011E488();
                } else {
                    func_0011F818();
                }
                shockwave_update_all();
                ItemDrop_Update();
            }
            func_00117630(stage);
            Sound_StepAndPollBgm();
            func_00128940();
            func_00117FC0(current_stage_id);
            sceGsSyncPath(0, 0);
            if (game_work_state.menu_request == 1) {
                func_0016E638((u8 *)memory_arena->pad_28[1], memory_arena->tail_base);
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
            if (game_work_state.menu_request == 0x14 && func_001750F0() == -1) {
                game_work_state.menu_request = 0;
                Sound_PlayStreamedChunk(current_stage_id);
            }
            if (game_work_state.cam_anchor_flag_b == 0) {
                *(s32 *)&game_work_state.pad_168[0x98] = MessageWindow_Update();
            } else if (game_work_state.cam_anchor_flag_b == 2 && CALL_UNPROTOTYPED(s32, Player_UpdateItemPickup, (GameWork *))(&game_work_state) != 0) {
                game_work_state.clock_pause_b = 0;
                game_work_state.cam_anchor_flag_b = 0;
            }
            if (game_work_state.cam_anchor_flag_b != 1 &&
                    (game_work_state.fade_mode != 3 || game_work_state.fade_level < 0xC8) &&
                    game_work_state.unk_26C == 0) {
                func_00178C60(&game_work_state);
            }
            if (game_work_state.unk_26C != 0) {
                game_work_state.unk_26C++;
            }
            if (game_work_state.clock_pause_b == 0 && player_render_work.pad_C0[1] == 0 &&
                    game_work_state.unk_26C >= 3) {
                sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 0, 0, 1);
                GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 0, 1);
                Vram_BackupFrame();
                mode = 0;
                if (game_work_state.dialog_trigger == 1) {
                    mode = 1;
                }
                result = RingMenu_Run(mode);
                sceGsSetDefDBuff(&game_dbuff, 0, 640, 224, 3, 0x30, 1);
                pad_buttons_pressed = 0;
                pad_buttons_held = 0;
                Vram_RestoreFrame();
                Ring_UpdateAccessoryFlags();
                game_work_state.dialog_trigger = 0;
                game_work_state.unk_26C = 0;
                game_work_state.clock_pause_b = 0;
                if (result == -2) {
                    Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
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
                (*(s32 *)game_work_state.pad_290)++;
                pad_buttons_pressed = ~pad_buttons_held;
                pad_debug_buttons_pressed = ~pad_debug_buttons_held;
                *(s32 *)&game_work_state.pad_168[0x9C] = *(s32 *)&game_work_state.pad_168[0x98];
            }
        frame_end:
            if (D_0035B844 != 0) {
                D_0035B844--;
            }
            Display_SwapBuffers();
        } while (game_work_state.cam_anchor_flag_b != 1 || (u16)player_render_work.unk_170 != 0);

        if (game_work_state.cam_anchor_flag_b == 1) {
            if (save_camera_anchor.active_flag == 1000) {
                from_ending = 0;
                Sound_FreeStageBanks();
                Pad_SetRumble(0, 0, 0);
                stage_control = NULL;
                Movie_PlayEndingStaff();
                continue;
            }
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
        if (game_work_state.cam_anchor_flag_b == 3) {
            from_ending = 1;
            Pad_SetRumble(0, 0, 0);
            shockwave_clear_all();
            Sound_FreeStageBanks();
            stage_control = NULL;
            continue;
        }
        if (game_work_state.cam_anchor_flag_b == 4) {
            Pad_SetRumble(0, 0, 0);
            game_loop_c_clear_effect_slots();
            stage_clear_effect_slots();
            shockwave_clear_all();
            game_work_state.cam_anchor_flag_b = 0;
            Sound_FreeStageBanks();
            stage_control = NULL;
            core_w44_b_init_stage_resources();
            goto load_stage;
        }
        Pad_SetRumble(0, 0, 0);
        core_w44_d_sync_slot_transforms();
        game_loop_c_clear_effect_slots();
        stage_clear_effect_slots();
        shockwave_clear_all();
        Sound_FreeStageBanks();
        stage_control = NULL;
        goto new_game;
    }
}
