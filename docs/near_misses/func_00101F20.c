/* Comparison only. The fade draws use unwritten TEX0 and UV values. */
#include "common.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/save.h"
#include "game/ui.h"

#include "game_work.h"
#include "game/sound.h"
#include "sdk/libmc.h"

/* The title unit calls this without a prototype in scope. */
extern s32 TextLog_Flush(void);

enum {
    TITLE_IDLE = 0,
    TITLE_FADE_TRIANGLES = 4,
    TITLE_FADE_IN = 5,
    TITLE_FADE_OUT = 6
};

s32 func_00101F20(s32 skip_intro) {
    sceGsLoadImage load;
    s32 rgba[4];
    SpriteVertex verts[2];
    f32 tex_uv[4];
    SpriteVertex box[3];
    s32 colors[3][4];
    f32 box_uv[3][4];
    s32 frames;
    McSaveWork *save;
    s32 state;
    s32 fade;
    s32 cursor;
    s32 decided;
    s32 choice;
    s32 has_card;
    s32 had_card;
    s32 shown_cursor;
    s32 fade_out;
    s32 phase;
    s32 black;
    s32 new_alpha;
    s32 cont_alpha;
    s32 corner_pair;
    s32 i;
    s32 demo_toggle;
    s32 next_toggle;

    cursor = 0;
    demo_toggle = 0;
    if (skip_intro != 0) {
        goto title;
    }

intro:
    Movie_PlayFile(
            (const s8 *)"AGETEC.PSS", (uptr)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    Sound_ResetSpuAndReinit();
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = 0x100000000ULL;
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = 0x100000000ULL;
    game_dbuff_context2_clear_rgbaq[0] = 0x100000000ULL;
    game_dbuff_clear_rgbaq[0] = 0x100000000ULL;
    frames = 0;
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    while (1) {
        next_toggle = demo_toggle == 0;
        Display_SwapBuffers();
        Pad_Update();
        GamePad_Update();
        pad_buttons_pressed = ~pad_buttons_held;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
        PAD_DEBUG_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_debug_report);
        FlushCache(0);
        sceGsSetDefLoadImage(&load, 0x3B40, 1, 0, 0, 0, 16, 16);
        FlushCache(0);
        sceGsExecLoadImage(&load, tex_preload_limit + 0x280050);
        Menu_WaitForTransferInline();
        fade_out = (270 - frames) << 7;
        for (i = 0; i < 8; i++) {
            sceGsSetDefLoadImage(&load, 0x1A40, 16, 19, 0, 0, 0x400, 0x40);
            FlushCache(0);
            sceGsExecLoadImage(&load, tex_preload_limit + ((i << 16) + 0x200050));
            Menu_WaitForTransferInline();
            rgba[0] = 0x80;
            rgba[1] = 0x80;
            rgba[2] = 0x80;
            if (frames < 61) {
                rgba[3] = (frames << 7) / 60;
            } else if (frames < 211) {
                rgba[3] = 0x80;
            } else {
                rgba[3] = fade_out / 60;
            }

            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.008f;
            tex_uv[2] = 0.625f;
            tex_uv[3] = 1.0f;
            verts[0].pos_x = GS_SCREEN_ORIGIN_X * 16;
            verts[0].pos_y = (i * 32 + GS_SCREEN_ORIGIN_Y) * 16;
            verts[0].pos_z = 0x10;
            verts[0].pad = 0;
            verts[1].pos_x = (GS_SCREEN_ORIGIN_X + 640) * 16;
            verts[1].pos_y = (i * 32 + GS_SCREEN_ORIGIN_Y + 32) * 16;
            verts[1].pos_z = 0xF42400;
            verts[1].pad = 0;
            GifPrim_DrawNearestSprite(rgba, verts, 0x80076805A9341A40ULL, tex_uv, 0x302B4000);
            sceGsSyncPath(0, 0);
        }

        Sound_StepAndPollBgm();
        FlushCache(0);
        while (*D2_CHCR & D_CHCR_STR) {
        }

        sceGsSyncPath(0, 0);
        if ((pad_buttons_held & (PAD_CROSS | PAD_START)) &&
                (pad_buttons_pressed & (PAD_CROSS | PAD_START)) == (PAD_CROSS | PAD_START)) {
            break;
        }

        if (frames >= 270) {
            break;
        }

        frames++;
    }

    if (demo_toggle == 0) {
        Movie_PlayFile((const s8 *)"EROPEN.PSS", (uptr)(memory_main_pool_addr + 0x800000),
                0xA00000, 1);
    } else {
        Movie_PlayFile((const s8 *)"ERDEMO.PSS", (uptr)(memory_main_pool_addr + 0x800000),
                0xA00000, 1);
    }

    demo_toggle = next_toggle;
    Sound_ResetSpuAndReinit();
title:
    state = TITLE_FADE_IN;
    black = GsState_FogChannelInline(0.0f);
    GsState_SetFogColor(black, black, black);
    fade = 0;
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = 0x180000000ULL;
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = 0x180000000ULL;
    game_dbuff_context2_clear_rgbaq[0] = 0x180000000ULL;
    game_dbuff_clear_rgbaq[0] = 0x180000000ULL;
    frames = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    decided = 0;
    Memory_ZeroWords(&mc_save_work, sizeof(mc_save_work) / sizeof(u32));
    had_card = 0;
    while (1) {
        Display_SwapBuffers();
        Pad_Update();
        GamePad_Update();
        pad_buttons_pressed = ~pad_buttons_held;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
        PAD_DEBUG_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_debug_report);
        FlushCache(0);
        McSave_WatchPorts();
        if (MC_HAS_PS2_CARD) {
            has_card = 1;
            if (had_card != 1) {
                cursor = 1;
            }
        } else {
            has_card = 0;
        }

        if (!decided) {
            if (has_card) {
                if ((pad_buttons_held & PAD_UP) && (pad_buttons_pressed & PAD_UP)) {
                    cursor = 0;
                }

                if ((pad_buttons_held & PAD_DOWN) && (pad_buttons_pressed & PAD_DOWN) && cursor == 0) {
                    cursor = 1;
                }
            }

            if ((pad_buttons_held & PAD_CROSS) && (pad_buttons_pressed & PAD_CROSS)) {
                state = TITLE_FADE_TRIANGLES;
                fade = 0;
                decided = 1;
                choice = cursor;
            }

            if ((pad_buttons_held & PAD_START) && (pad_buttons_pressed & PAD_START)) {
                state = TITLE_FADE_TRIANGLES;
                fade = 0;
                decided = 1;
                choice = cursor;
            }
        }

        if (state == TITLE_IDLE) {
            fade = 0;
        }

        shown_cursor = has_card ? cursor : 0;
        if (state != TITLE_FADE_OUT) {
            for (i = 0; i < 8; i++) {
                sceGsSetDefLoadImage(&load, 0x1A40, 16, 0, 0, 0, 0x400, 0x40);
                FlushCache(0);
                sceGsExecLoadImage(&load, tex_preload_limit + (i << 18));
                Menu_WaitForTransferInline();
                rgba[0] = 0x80;
                rgba[1] = 0x80;
                rgba[2] = 0x80;
                rgba[3] = 0x80;
                tex_uv[0] = 0.0f;
                tex_uv[1] = 0.008f;
                tex_uv[2] = 0.625f;
                tex_uv[3] = 1.0f;
                verts[0].pos_x = GS_SCREEN_ORIGIN_X * 16;
                verts[0].pos_y = (i * 32 + GS_SCREEN_ORIGIN_Y) * 16;
                verts[0].pos_z = 0x10;
                verts[0].pad = 0;
                verts[1].pos_x = (GS_SCREEN_ORIGIN_X + 640) * 16;
                verts[1].pos_y = i * 32 + GS_SCREEN_ORIGIN_Y + 32;
                /* Scaling the lower edge separately keeps the UV setup inside the loop. */
                verts[1].pos_y *= 16;
                verts[1].pos_z = 0xF42400;
                verts[1].pad = 0;
                GifPrim_DrawNearestSprite(rgba, verts, 0x8007F405A8041A40ULL, tex_uv, 0x300B4000);
                sceGsSyncPath(0, 0);
            }
        }

        cursor = shown_cursor;
        phase = frames % 32;
        if (shown_cursor) {
            new_alpha = 0x80;
            cont_alpha = (phase > 16) ? (16 - phase) * 8 + 0x80 : phase * 8;
        } else {
            new_alpha = (phase > 16) ? (16 - phase) * 8 + 0x80 : phase * 8;
            cont_alpha = 0x80;
        }

        if (state != TITLE_FADE_OUT) {
            if (decided) {
                if (choice == 0) {
                    new_alpha = 0x80;
                    cont_alpha = 0;
                } else {
                    new_alpha = 0;
                    cont_alpha = 0x80;
                }
            }

            GsState_SetAlpha(2, 0, 0, 1, 0, 1);
            sceGsSetDefLoadImage(&load, 0x1A40, 4, 19, 0, 0, 0x100, 0x40);
            if (!has_card) {
                cont_alpha = 0;
            }

            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x100070);
            Menu_WaitForTransferInline();
            sceGsSetDefLoadImage(&load, 0x3B40, 1, 0, 0, 0, 16, 16);
            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x104070);
            Menu_WaitForTransferInline();
            rgba[3] = cont_alpha;
            verts[0].pos_x = 0x77E0;
            verts[0].pos_y = 0x8300;
            verts[1].pos_x = 0x87E0;
            verts[1].pos_y = 0x8400;
            verts[1].pos_z = 0xF427E8;
            rgba[0] = 0x80;
            rgba[1] = 0x80;
            rgba[2] = 0x80;
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.0f;
            tex_uv[2] = 1.0f;
            tex_uv[3] = 1.0f;
            verts[0].pos_z = 0x10;
            verts[0].pad = 0;
            verts[1].pad = 0;
            Texture_SendTexFlush();
            sceGsSyncPath(0, 0);
            GifPrim_DrawTexturedSprite(rgba, verts, 0x20076805A1311A40ULL, tex_uv, 0x302B4000);
            sceGsSyncPath(0, 0);
            sceGsSetDefLoadImage(&load, 0x1A40, 4, 19, 0, 0, 0x100, 0x40);
            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x104490);
            Menu_WaitForTransferInline();
            sceGsSetDefLoadImage(&load, 0x3B40, 1, 0, 0, 0, 16, 16);
            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x108490);
            Menu_WaitForTransferInline();
            rgba[3] = new_alpha;
            verts[0].pos_x = 0x77E0;
            verts[0].pos_y = 0x8200;
            verts[1].pos_x = 0x87E0;
            verts[1].pos_y = 0x8300;
            verts[1].pos_z = 0xF427E8;
            rgba[0] = 0x80;
            rgba[1] = 0x80;
            rgba[2] = 0x80;
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.0f;
            tex_uv[2] = 1.0f;
            tex_uv[3] = 1.0f;
            verts[0].pos_z = 0x10;
            verts[0].pad = 0;
            verts[1].pad = 0;
            Texture_SendTexFlush();
            sceGsSyncPath(0, 0);
            GifPrim_DrawTexturedSprite(rgba, verts, 0x20076805A1311A40ULL, tex_uv, 0x302B4000);
            sceGsSyncPath(0, 0);
        }

        if (state == TITLE_FADE_TRIANGLES) {
            s32 edge;
            s32 centre;
            u64 box_tex0;

            /* Retail reads both texture arguments here without an observed initialization. */
            (void)&box_tex0;
            fade += 8;
            centre = fade;
            if (centre <= 0) {
                centre = 0;
            }

            edge = fade - 255;
            if (edge <= 0) {
                edge = 0;
            }

            if (centre >= 255) {
                centre = 255;
            }

            if (edge >= 255) {
                fade = 0;
                state = TITLE_FADE_OUT;
                edge = 255;
            }

            GsState_SetAlpha(0, 2, 0, 1, 0, 1);
            sceGsSyncPath(0, 0);
            for (corner_pair = 0; corner_pair < 2; corner_pair++) {
                for (i = 0; i < 2; i++) {
                    if (corner_pair == 0) {
                        box[0].pos_x = 0x6C00;
                        box[0].pos_y = 0x7900;
                    } else {
                        box[0].pos_x = 0x9400;
                        box[0].pos_y = 0x8700;
                    }

                    if (i == 0) {
                        box[1].pos_x = 0x9400;
                        box[1].pos_y = 0x7900;
                    } else {
                        box[1].pos_x = 0x6C00;
                        box[1].pos_y = 0x8700;
                    }

                    box[1].pos_z = 0xFFFFFF;
                    box[0].pos_z = 0xFFFFFF;
                    box[1].pad = 0;
                    box[0].pad = 0;
                    box[2].pos_y = 0x8000;
                    box[2].pos_x = 0x8000;
                    box[2].pos_z = 0xFFFFFF;
                    box[2].pad = 0;
                    colors[0][2] = edge;
                    colors[0][1] = edge;
                    colors[0][0] = edge;
                    colors[1][2] = edge;
                    colors[1][1] = edge;
                    colors[1][0] = edge;
                    colors[2][2] = centre;
                    colors[2][1] = centre;
                    colors[2][0] = centre;
                    colors[2][3] = 0x80;
                    colors[1][3] = 0x80;
                    colors[0][3] = 0x80;
                    /* The implicit return type preserves the two loop counters. */
                    CALL_UNPROTOTYPED(s32, GifPrim_DrawShadedTriangle,
                            (s32(*)[4], SpriteVertex *, u64, f32(*)[4], u32))(
                            colors, box, box_tex0, box_uv, 0x3025C000);
                }
            }

            sceGsSyncPath(0, 0);
        } else if (state == TITLE_FADE_IN) {
            GsState_SetAlpha(0, 2, 0, 1, 0x80, 2);
            fade += 4;
            if (fade >= 255) {
                state = TITLE_IDLE;
                fade = 255;
            }

            Sprite_DrawFullscreenQuad(255 - fade, 255 - fade, 255 - fade, 0x80);
            sceGsSyncPath(0, 0);
        } else if (state == TITLE_FADE_OUT) {
            GsState_SetAlpha(0, 2, 0, 1, 0x80, 2);
            fade += 4;
            if (fade >= 255) {
                if (decided) {
                    break;
                }

                goto intro;
            }

            Sprite_DrawFullscreenQuad(255 - fade, 255 - fade, 255 - fade, 0x80);
            sceGsSyncPath(0, 0);
        }

        Sound_StepAndPollBgm();
        FlushCache(0);
        while (*D2_CHCR & D_CHCR_STR) {
        }

        sceGsSyncPath(0, 0);
        frames++;
        TextLog_Flush();
        had_card = has_card;
        if (frames == 1200) {
            fade = 0;
            state = TITLE_FADE_TRIANGLES;
        }
    }

card_check:
    frames = 0;
    if (choice != 0) {
        goto prompt_done;
    }

    /* The implicit return type keeps the initial card scan test before the loop. */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(
            &mc_save_work, sizeof(mc_save_work) / sizeof(u32));
    save = &mc_save_work;
    while ((s16)save->op_seq < 5) {
        McSave_WatchPorts();
    }

    if (MC_HAS_PS2_CARD && MC_HAS_SAVE_SPACE) {
        goto prompt_done;
    }

    while (1) {
        Display_SwapBuffers();
        Pad_Update();
        /* An implicit return type preserves the pad loads in the prompt loop. */
        CALL_UNPROTOTYPED(s32, GamePad_Update, (void))();
        pad_buttons_pressed = ~pad_buttons_held;
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
        FlushCache(0);
        sceGsSyncPath(0, 0);
        Sprite_DrawFullscreenOverlayBoth(0, 0, 0, 0x80);
        sceGsSyncPath(0, 0);
        if (!MC_HAS_PS2_CARD) {
            if (frames == 0) {
                McSave_DrawColoredPromptBox("Can't save without MEMORY CARD(PS2).", 100, 24);
                item_act_g_draw_element_icon(1, 0xDC, 0x8C, 0xFFFFFC, 0x80, 0x80);
                Hud_DrawText(0xFA, 0x8C, "OK");
                item_act_g_draw_element_icon(0, 0x12C, 0x8C, 0xFFFFFC, 0x80, 0x80);
                Hud_DrawText(0x14A, 0x8C, "Re-check");
            }
        } else if (frames == 0) {
            UiPanel_DrawFrameAtDepth(0x50, 0x64, 0xFFFFFA, 0x1A4, 0xC, 0xFF);
            Hud_DrawText(0x6C, 0x6E, "Not enough space for save.");
            Hud_DrawText(0xCC, 0x7A, "Min. 100KB needed.");
            item_act_g_draw_element_icon(0, 0xDC, 0xA0, 0xFFFFFC, 0x80, 0x80);
            Hud_DrawText(0xFA, 0xA0, "OK");
            item_act_g_draw_element_icon(1, 0x12C, 0xA0, 0xFFFFFC, 0x80, 0x80);
            Hud_DrawText(0x14A, 0xA0, "Re-check");
        }

        if ((pad_buttons_held & PAD_CROSS) && (pad_buttons_pressed & PAD_CROSS)) {
            frames++;
        }

        if ((pad_buttons_held & PAD_CIRCLE) && (pad_buttons_pressed & PAD_CIRCLE)) {
            frames--;
        }

        if (frames >= 4) {
            break;
        }

        if (frames < -3) {
            break;
        }

        if (frames > 0) {
            frames++;
        }

        if (frames < 0) {
            frames--;
        }

        Sound_StepAndPollBgm();
        FlushCache(0);
        while (*D2_CHCR & D_CHCR_STR) {
        }

        sceGsSyncPath(0, 0);
        TextLog_Flush();
    }

prompt_done:
    if (frames < 0) {
        goto card_check;
    }

    sceMcSync(0, &mc_save_work.sync_cmd, &mc_save_work.sync_result);

    return choice;
}
