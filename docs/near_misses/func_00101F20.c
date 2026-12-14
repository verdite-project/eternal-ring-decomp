/*
 * func_00101F20 (0x101F20): near 1,088 of 1,149.
 * First full draft, kept for reference; not part of the build.
 */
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
extern u8 *memory_main_pool_addr;
extern char *tex_preload_limit;
extern void func_00108518(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
extern void func_00108E00(s32 (*colors)[4], SpriteVertex *verts, u64 prim, f32 *tex_uv, u32 tex0_hi);
extern s32 TextLog_Flush(void);
#define TITLE_CARD_HAS_DATA (*(u64 *)&mc_save_work.total_to_load & 0xFFFF00000000ULL)
/* The string literals of the retail function, left out here: write each back as
   the literal it stands for, in the order of first use, when trying the draft. */
extern const char TITLE_MOVIE_LOGO[];
extern const char TITLE_MOVIE_OPENING[];
extern const char TITLE_MOVIE_DEMO[];
extern const char TITLE_TEXT_NO_CARD[];
extern const char TITLE_TEXT_OK[];
extern const char TITLE_TEXT_RECHECK[];
extern const char TITLE_TEXT_NO_SPACE[];
extern const char TITLE_TEXT_MIN_SPACE[];

s32 func_00101F20(s32 skip_intro) {
    sceGsLoadImage load;
    s32 rgba[4];
    SpriteVertex verts[2];
    f32 tex_uv[4];
    SpriteVertex box[3];
    s32 colors[3][4];
    f32 box_uv[4];
    u64 box_prim;
    s32 frames;
    s32 state;
    s32 fade;
    s32 cursor;
    s32 decided;
    s32 choice;
    s32 card;
    s32 prev_card;
    s32 shown_cursor;
    s32 early;
    s32 fade_in;
    s32 fade_out;
    s32 phase;
    s32 new_alpha;
    s32 cont_alpha;
    s32 outer;
    s32 inner;
    s32 i;
    s32 demo_toggle;
    s32 next_toggle;
    /* never read: gives the frame retail's size */
    s32 unused[4];

    cursor = 0;
    demo_toggle = 0;
    if (skip_intro != 0) {
        goto title;
    }

intro:
    Movie_PlayFile((const s8 *)TITLE_MOVIE_LOGO, (u32)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    Sound_ResetSpuAndReinit();
    game_dbuff_clear_rgbaq[30] = 0x100000000ULL;
    game_dbuff_context2_clear_rgbaq[30] = 0x100000000ULL;
    game_dbuff_clear_rgbaq[0] = 0x100000000ULL;
    game_dbuff_context2_clear_rgbaq[0] = 0x100000000ULL;
    frames = 0;
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    next_toggle = demo_toggle == 0;
    while (1) {
        Display_SwapBuffers();
        Pad_Update();
        early = frames < 61;
        GamePad_Update();
        pad_buttons_pressed = ~pad_buttons_held;
        pad_debug_buttons_pressed = ~pad_debug_buttons_held;
        PAD_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_report);
        PAD_DEBUG_BUTTONS_HELD_LOW = PAD_REPORT_HELD(pad_debug_report);
        FlushCache(0);
        sceGsSetDefLoadImage(&load, 0x3B40, 1, 0, 0, 0, 16, 16);
        FlushCache(0);
        sceGsExecLoadImage(&load, tex_preload_limit + 0x280050);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        fade_out = (270 - frames) << 7;
        fade_in = frames << 7;
        for (i = 0; i < 8; i++) {
            sceGsSetDefLoadImage(&load, 0x1A40, 16, 19, 0, 0, 0x400, 0x40);
            FlushCache(0);
            sceGsExecLoadImage(&load, tex_preload_limit + (i << 16) + 0x200050);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }

            rgba[0] = 0x80;
            rgba[1] = 0x80;
            rgba[2] = 0x80;
            if (early) {
                rgba[3] = fade_in / 60;
            } else if (frames < 211) {
                rgba[3] = 0x80;
            } else {
                rgba[3] = fade_out / 60;
            }

            verts[0].pos_x = 0x6C00;
            verts[0].pos_y = (i * 32 + 0x790) * 16;
            verts[0].pos_z = 0x10;
            verts[0].pad = 0;
            verts[1].pos_x = 0x9400;
            verts[1].pos_y = (i * 32 + 0x7B0) * 16;
            verts[1].pos_z = 0xF42400;
            verts[1].pad = 0;
            tex_uv[0] = 0.0f;
            tex_uv[1] = 0.008f;
            tex_uv[2] = 0.625f;
            tex_uv[3] = 1.0f;
            func_00109398(rgba, verts, 0x80076805A9341A40ULL, tex_uv, 0x302B4000);
            sceGsSyncPath(0, 0);
        }

        Sound_StepAndPollBgm();
        FlushCache(0);
        while (*D2_CHCR & D_CHCR_STR) {
        }

        sceGsSyncPath(0, 0);
        if ((pad_buttons_held & 0x4008) && (pad_buttons_pressed & 0x4008) == 0x4008) {
            break;
        }

        if (frames >= 270) {
            break;
        }

        frames++;
    }

    if (demo_toggle == 0) {
        Movie_PlayFile((const s8 *)TITLE_MOVIE_OPENING, (u32)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    } else {
        Movie_PlayFile((const s8 *)TITLE_MOVIE_DEMO, (u32)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    }

    demo_toggle = next_toggle;
    Sound_ResetSpuAndReinit();
title:
    state = 5;
    GsState_SetFogColor(0, 0, 0);
    prev_card = 0;
    fade = 0;
    game_dbuff_clear_rgbaq[30] = 0x180000000ULL;
    game_dbuff_context2_clear_rgbaq[30] = 0x180000000ULL;
    game_dbuff_clear_rgbaq[0] = 0x180000000ULL;
    game_dbuff_context2_clear_rgbaq[0] = 0x180000000ULL;
    frames = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    decided = 0;
    Memory_ZeroWords(&mc_save_work, 0x140);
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
        if (TITLE_CARD_HAS_DATA) {
            card = 1;
            if (prev_card != 1) {
                cursor = 1;
            }
        } else {
            card = 0;
        }

        if (!decided) {
            if (card) {
                if ((pad_buttons_held & 0x10) && (pad_buttons_pressed & 0x10)) {
                    cursor = 0;
                }

                if ((pad_buttons_held & 0x40) && (pad_buttons_pressed & 0x40) && cursor == 0) {
                    cursor = 1;
                }
            }

            if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                state = 4;
                fade = 0;
                decided = 1;
                choice = cursor;
            }

            if ((pad_buttons_held & 8) && (pad_buttons_pressed & 8)) {
                state = 4;
                fade = 0;
                decided = 1;
                choice = cursor;
            }
        }

        if (state == 0) {
            fade = 0;
        }

        shown_cursor = card ? cursor : 0;
        if (state != 6) {
            for (i = 0; i < 8; i++) {
                sceGsSetDefLoadImage(&load, 0x1A40, 16, 0, 0, 0, 0x400, 0x40);
                FlushCache(0);
                sceGsExecLoadImage(&load, tex_preload_limit + (i << 18));
                while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
                }

                rgba[0] = 0x80;
                rgba[1] = 0x80;
                rgba[2] = 0x80;
                rgba[3] = 0x80;
                verts[0].pos_x = 0x6C00;
                verts[0].pos_y = (i * 32 + 0x790) * 16;
                verts[0].pos_z = 0x10;
                verts[0].pad = 0;
                verts[1].pos_x = 0x9400;
                verts[1].pos_y = (i * 32 + 0x7B0) * 16;
                verts[1].pos_z = 0xF42400;
                verts[1].pad = 0;
                tex_uv[0] = 0.0f;
                tex_uv[1] = 0.008f;
                tex_uv[2] = 0.625f;
                tex_uv[3] = 1.0f;
                func_00109398(rgba, verts, 0x8007F405A8041A40ULL, tex_uv, 0x300B4000);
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

        if (state != 6) {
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
            if (!card) {
                cont_alpha = 0;
            }

            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x100070);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }

            sceGsSetDefLoadImage(&load, 0x3B40, 1, 0, 0, 0, 16, 16);
            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x104070);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }

            verts[0].pos_y = 0x8300;
            verts[1].pos_x = 0x87E0;
            rgba[3] = cont_alpha;
            verts[0].pos_x = 0x77E0;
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
            func_00108518(rgba, verts, 0x20076805A1311A40ULL, tex_uv, 0x302B4000);
            sceGsSyncPath(0, 0);
            sceGsSetDefLoadImage(&load, 0x1A40, 4, 19, 0, 0, 0x100, 0x40);
            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x104490);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }

            sceGsSetDefLoadImage(&load, 0x3B40, 1, 0, 0, 0, 16, 16);
            FlushCache(0);
            sceGsExecLoadImage(&load, memory_main_pool_addr + 0x108490);
            while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
            }

            verts[1].pos_y = 0x8300;
            rgba[3] = new_alpha;
            verts[0].pos_x = 0x77E0;
            verts[0].pos_y = 0x8200;
            verts[1].pos_x = 0x87E0;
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
            func_00108518(rgba, verts, 0x20076805A1311A40ULL, tex_uv, 0x302B4000);
            sceGsSyncPath(0, 0);
        }

        if (state == 4) {
            s32 edge;
            s32 centre;

            fade += 8;
            centre = (fade > 0) ? fade : 0;
            edge = (fade - 255 > 0) ? fade - 255 : 0;
            if (centre >= 255) {
                centre = 255;
            }

            if (edge >= 255) {
                fade = 0;
                state = 6;
                edge = 255;
            }

            GsState_SetAlpha(0, 2, 0, 1, 0, 1);
            sceGsSyncPath(0, 0);
            for (outer = 0; outer < 2; outer++) {
                for (inner = 0; inner < 2; inner++) {
                    if (outer == 0) {
                        box[0].pos_x = 0x6C00;
                        box[0].pos_y = 0x7900;
                    } else {
                        box[0].pos_x = 0x9400;
                        box[0].pos_y = 0x8700;
                    }

                    if (inner == 0) {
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
                    func_00108E00(colors, box, box_prim, box_uv, 0x3025C000);
                }
            }

            sceGsSyncPath(0, 0);
        } else if (state == 5) {
            GsState_SetAlpha(0, 2, 0, 1, 0x80, 2);
            fade += 4;
            if (fade >= 255) {
                state = 0;
                fade = 255;
            }

            Sprite_DrawFullscreenQuad(255 - fade, 255 - fade, 255 - fade, 0x80);
            sceGsSyncPath(0, 0);
        } else if (state == 6) {
            GsState_SetAlpha(0, 2, 0, 1, 0x80, 2);
            fade += 4;
            if (fade >= 255) {
                if (!decided) {
                    goto intro;
                }

                break;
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
        prev_card = card;
        if (frames == 1200) {
            fade = 0;
            state = 4;
        }
    }

    do {
        frames = 0;
        if (choice != 0) {
            break;
        }

        Memory_ZeroWords(&mc_save_work, 0x140);
        while ((s16)mc_save_work.op_seq < 5) {
            McSave_WatchPorts();
        }

        if (TITLE_CARD_HAS_DATA && (mc_save_work.card_free_kb[0] >= 100 || mc_save_work.card_free_kb[1] >= 100)) {
            break;
        }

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
            if (!TITLE_CARD_HAS_DATA) {
                if (frames == 0) {
                    McSave_DrawColoredPromptBox(TITLE_TEXT_NO_CARD, 100, 24);
                    item_act_g_draw_element_icon(1, 0xDC, 0x8C, 0xFFFFFC, 0x80, 0x80);
                    func_00177858(0xFA, 0x8C, TITLE_TEXT_OK);
                    item_act_g_draw_element_icon(0, 0x12C, 0x8C, 0xFFFFFC, 0x80, 0x80);
                    func_00177858(0x14A, 0x8C, TITLE_TEXT_RECHECK);
                }
            } else if (frames == 0) {
                func_00175DD8(0x50, 0x64, 0xFFFFFA, 0x1A4, 0xC, 0xFF);
                func_00177858(0x6C, 0x6E, TITLE_TEXT_NO_SPACE);
                func_00177858(0xCC, 0x7A, TITLE_TEXT_MIN_SPACE);
                item_act_g_draw_element_icon(0, 0xDC, 0xA0, 0xFFFFFC, 0x80, 0x80);
                func_00177858(0xFA, 0xA0, TITLE_TEXT_OK);
                item_act_g_draw_element_icon(1, 0x12C, 0xA0, 0xFFFFFC, 0x80, 0x80);
                func_00177858(0x14A, 0xA0, TITLE_TEXT_RECHECK);
            }

            if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                frames++;
            }

            if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                frames--;
            }

            if (frames >= 4 || frames < -3) {
                break;
            }

            frames += (frames > 0);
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
    } while (frames < 0);

    sceMcSync(0, &mc_save_work.sync_cmd, &mc_save_work.sync_result);

    return choice;
}
