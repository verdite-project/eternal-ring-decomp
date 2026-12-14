#include "common.h"
#include "sdk/eeregs.h"
#include "include_asm.h"
#include "game/item.h"
#include "game/gfx.h"
#include "game/ui.h"
#include "game/core.h"
#include "sdk/stdio.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/libdev.h"
#include "game/input.h"
#include "game_work.h"
#include "sdk/string.h"
#include "sdk/math.h"

/* retail calls it without a prototype, with three arguments */
extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, const char *text, ...);
/* retail calls it without a prototype, with three or four arguments */
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text, ...);

void StatusPanel_DrawStatBadge(s32 stat, s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 tex_offset;

    tex_offset = (stat == 1) ? 3 : stat;
    if (stat == 3) {
        tex_offset = 1;
    }

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    func_00166410(tex_offset + 0xB, 0, 0);
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 16) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
    func_00178700(rgba, pos, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
    /* written out: the do-while (0) of GS_WAIT_TRANSFER_IDLE moves the stores above */
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

INCLUDE_ASM(func_00168E28);

void StatusPanel_DrawStats(s32 pos_x, s32 pos_y) {
    char text[80];
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    pos_y += 4;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00167B20(pos_x, pos_y, 296, 52, 0x80);
    UiBorder_DrawHLine(pos_x + 128, pos_y + 31, 228, 0x80);
    UiBorder_DrawHLine(pos_x + 128, pos_y + 56, 228, 0x80);
    func_00177858(46, pos_y + 5, "Cain Morgan");
    func_001689C0(260, pos_y + 9, "~LEVEL", 2, 0x100);
    sprintf(text, "~%2d", game_work_state.level);
    func_001689C0(340, pos_y + 9, text, 0, 0x100);
    func_001689C0(188, pos_y + 35, " H P", 2, 0x100);
    func_001689C0(188, pos_y + 45, " M P", 3, 0x100);
    func_001689C0(188, pos_y + 60, " EXP", 4, 0x100);
    func_001689C0(188, pos_y + 70, "NEXT", 4, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_hp);
    func_001689C0(276, pos_y + 35, text,
            (game_work_state.cur_hp < game_work_state.max_hp / 6) ? 5 : 1, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_hp);
    func_001689C0(315, pos_y + 35, text, 1, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_mp);
    func_001689C0(276, pos_y + 45, text,
            (game_work_state.cur_mp < game_work_state.max_mp / 6) ? 4 : 1, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_mp);
    func_001689C0(315, pos_y + 45, text, 1, 0x100);
    sprintf(text, "~%7d", game_work_state.exp);
    func_001689C0(276, pos_y + 60, text, 1, 0x100);
    if (game_work_state.level != 99) {
        sprintf(text, "~%7d", game_work_state.next_exp);
        func_001689C0(276, pos_y + 70, text, 1, 0x100);
    }

    if (game_work_state.status_timers[0] != 0) {
        item_act_a_draw_category_label(0, 164, pos_y + 19);
    }

    if (game_work_state.status_timers[1] != 0) {
        item_act_a_draw_category_label(1, 220, pos_y + 19);
    }

    if (game_work_state.status_timers[2] != 0) {
        item_act_a_draw_category_label(2, 276, pos_y + 19);
    }

    if (game_work_state.status_timers[3] != 0) {
        item_act_a_draw_category_label(3, 332, pos_y + 19);
    }

    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    func_00166410(8, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[1] = 0.001f;
    tex_uv[3] = 0.999f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 4) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 18) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 132) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 82) * 16;
    func_00178700(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

s32 StatusPanel_PickStatColor(s32 value) {
    return (value > 0) ? 0 : ((value == 0) ? 1 : 2);
}

INCLUDE_ASM(func_001694A0);

void UiBorder_DrawHLine(s32 pos_x, s32 pos_y, s32 width, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_end;

    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[3] = alpha;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00166410(6, 0, 0);
    x_end = width + GS_SCREEN_ORIGIN_X;
    tex_uv[0] = 0.5f;
    tex_uv[2] = 0.6f;
    tex_uv[3] = 0.15f;
    tex_uv[1] = 0.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + x_end) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 1) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

void UiBorder_DrawVLine(s32 pos_x, s32 pos_y, s32 height) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 y_end;

    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00166410(0x16, 0, 0);
    y_end = height + GS_SCREEN_ORIGIN_Y;
    tex_uv[0] = 0.08f;
    tex_uv[2] = 0.16f;
    tex_uv[3] = 0.999f;
    tex_uv[1] = 0.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 3) * 16;
    pos[1][1] = (pos_y + y_end) * 16;
    func_00178700(rgba, pos, 0x4007880555306640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

/* The clock panel of the status screens: the stage name, the dial turned to the hour, the
   time-of-day icon, a pulsing bar and the day count. */
void StatusPanel_DrawClock(s32 pos_x, s32 pos_y) {
    s32 corner_dx[4];
    s32 corner_dy[4];
    s32 coords[4][4];
    s32 rgba[4];
    s32 corner_rgba[4][4];
    f32 tex_uv[4];
    char text[64];
    f32 dial_angle;
    s32 dial_x;
    s32 dial_y;
    u8 hour;
    /* one local for the time-of-day icon, the bar's pulse and the day number: retail keeps
       all three in the same saved register */
    s32 level;
    s32 phase;
    s32 title_mid_x;

    title_mid_x = pos_x + 0x70;
    dial_x = pos_x + GS_SCREEN_ORIGIN_X + 56;
    dial_y = pos_y + GS_SCREEN_ORIGIN_Y + 56;
    dial_angle = (f32)game_clock_state.hour * 6.283185f / 24.0f;
    corner_dx[0] = sinf(5.497787f - dial_angle) * 62.225395f;
    corner_dy[0] = cosf(5.497787f - dial_angle) * 31.112698f;
    corner_dx[1] = sinf(3.9269905f - dial_angle) * 62.225395f;
    corner_dy[1] = cosf(3.9269905f - dial_angle) * 31.112698f;
    corner_dx[2] = sinf(0.7853981f - dial_angle) * 62.225395f;
    corner_dy[2] = cosf(0.7853981f - dial_angle) * 31.112698f;
    corner_dx[3] = sinf(2.3561945f - dial_angle) * 62.225395f;
    corner_dy[3] = cosf(2.3561945f - dial_angle) * 31.112698f;
    func_00167B20(pos_x, pos_y, 0xA0, 0x34, 0x80);
    UiBorder_DrawHLine(pos_x + 6, pos_y + 31, 0xD8, 0x80);
    func_00177858(title_mid_x - strlen(stage_names[current_stage_id]) * 6, pos_y + 18,
            stage_names[current_stage_id]);
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.999f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.001f;
    func_00166410(0x18, 0, 0);
    /* the dial face, placed in pixels and then scaled to GS units: the extra statements set
       retail's spill slot order (the compiler notes, gcse hash table) */
    coords[0][0] = pos_x + GS_SCREEN_ORIGIN_X + 12;
    coords[0][1] = pos_y + GS_SCREEN_ORIGIN_Y + 78;
    coords[1][0] = pos_x + GS_SCREEN_ORIGIN_X + 12;
    coords[1][1] = pos_y + GS_SCREEN_ORIGIN_Y + 34;
    coords[2][0] = pos_x + GS_SCREEN_ORIGIN_X + 100;
    coords[2][1] = pos_y + GS_SCREEN_ORIGIN_Y + 78;
    coords[3][0] = pos_x + GS_SCREEN_ORIGIN_X + 100;
    coords[3][1] = pos_y + GS_SCREEN_ORIGIN_Y + 34;
    coords[0][0] *= 16;
    coords[0][1] *= 16;
    coords[1][0] *= 16;
    coords[1][1] *= 16;
    coords[2][0] *= 16;
    coords[2][1] *= 16;
    coords[3][0] *= 16;
    coords[3][1] *= 16;
    func_0017B000(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    /* the sprite turned to the hour, its corners rotated around the dial centre */
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.999f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.001f;
    func_00166410(0x19, 0, 0);
    coords[0][0] = (dial_x + corner_dx[0]) * 16;
    coords[0][1] = (dial_y + corner_dy[0]) * 16;
    coords[1][0] = (dial_x + corner_dx[1]) * 16;
    coords[1][1] = (dial_y + corner_dy[1]) * 16;
    coords[2][0] = (dial_x + corner_dx[2]) * 16;
    coords[2][1] = (dial_y + corner_dy[2]) * 16;
    coords[3][0] = (dial_x + corner_dx[3]) * 16;
    coords[3][1] = (dial_y + corner_dy[3]) * 16;
    func_0017B000(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.999f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.001f;
    rgba[2] = 0x60;
    rgba[1] = 0x60;
    rgba[0] = 0x60;
    rgba[3] = 0x80;
    func_00166410(0x1A, 0, 0);
    coords[0][0] = (dial_x - 44) * 16;
    coords[0][1] = (dial_y + 22) * 16;
    coords[1][0] = (dial_x - 44) * 16;
    coords[1][1] = (dial_y - 22) * 16;
    coords[2][0] = (dial_x + 44) * 16;
    coords[2][1] = (dial_y + 22) * 16;
    coords[3][0] = (dial_x + 44) * 16;
    coords[3][1] = (dial_y - 22) * 16;
    func_0017B000(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    /* the time-of-day icon: six four-hour buckets, night spanning midnight */
    hour = game_clock_state.hour;
    if (hour < 2 || hour >= 22) {
        level = 5;
    }

    if (hour >= 2 && hour < 6) {
        level = 3;
    }

    if (hour >= 6 && hour < 10) {
        level = 2;
    }

    if (hour >= 10 && hour < 14) {
        level = 4;
    }

    if (hour >= 14 && hour < 18) {
        level = 0;
    }

    if (hour >= 18 && hour < 22) {
        level = 1;
    }

    func_00166410(level + 0x1B, 0, 0);
    /* the bar: its two ends pulse half a period apart */
    phase = ring_menu_work.frame_count % 64;
    if (phase < 32) {
        level = phase;
    } else {
        level = 64 - phase;
    }

    corner_rgba[0][2] = level + 0x60;
    corner_rgba[0][1] = level + 0x60;
    corner_rgba[0][0] = level + 0x60;
    corner_rgba[0][3] = 0x80;
    corner_rgba[3][2] = level + 0x60;
    corner_rgba[3][1] = level + 0x60;
    corner_rgba[3][0] = level + 0x60;
    corner_rgba[3][3] = 0x80;
    phase = (ring_menu_work.frame_count + 32) % 64;
    if (phase >= 32) {
        level = 64 - phase;
    } else {
        level = phase;
    }

    corner_rgba[1][2] = level + 0x60;
    corner_rgba[1][1] = level + 0x60;
    corner_rgba[1][0] = level + 0x60;
    corner_rgba[1][3] = 0x80;
    corner_rgba[2][2] = level + 0x60;
    corner_rgba[2][1] = level + 0x60;
    tex_uv[0] = 0.001f;
    tex_uv[2] = 0.749f;
    coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 108) * 16;
    coords[3][0] = (pos_x + GS_SCREEN_ORIGIN_X + 204) * 16;
    coords[3][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 56) * 16;
    coords[2][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 68) * 16;
    corner_rgba[2][0] = level + 0x60;
    corner_rgba[2][3] = 0x80;
    tex_uv[1] = 0.001f;
    tex_uv[3] = 0.749f;
    coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 108) * 16;
    coords[2][0] = (pos_x + GS_SCREEN_ORIGIN_X + 204) * 16;
    coords[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 56) * 16;
    coords[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 68) * 16;
    func_0017B380(corner_rgba[0], corner_rgba[1], corner_rgba[2], corner_rgba[3], coords,
            0x400788055D30A640ULL, tex_uv, 0x200000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    /* retail reads the day count as a signed halfword */
    level = (s16)game_clock_state.day + 1;
    if (level >= 1000) {
        level = 999;
    }

    if (level < 10 || level / 10 % 10 != 1) {
        switch (level % 10) {
        case 1:
            sprintf(text, "%3dst day", level);
            break;
        case 2:
            sprintf(text, "%3dnd day", level);
            break;
        case 3:
            sprintf(text, "%3drd day", level);
            break;
        default:
            sprintf(text, "%3dth day", level);
            break;
        }
    } else {
        sprintf(text, "%3dth day", level);
    }

    item_act_h_draw_text_fmt_b(pos_x + 0x74, pos_y + 0x2E, text);
}

void StatusPanel_DrawElementPowers(s32 pos_x, s32 pos_y, s32 width, s32 preview) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    char text[16];
    s32 i;
    s32 tex_offset;
    s32 row_y;
    s32 y_off;
    s32 row;
    s32 bottom;

    func_00167B20(pos_x, pos_y, width, 60, 0x80);
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    for (i = 0; i < 7; i++) {
        tex_offset = (i == 1) ? 3 : i;
        if (i == 3) {
            tex_offset = 1;
        }

        func_00166410(tex_offset + 0xB, 0, 0);
        pos[0][0] = pos_x + GS_SCREEN_ORIGIN_X + 20;
        y_off = i * 11 + GS_SCREEN_ORIGIN_Y + 8;
        pos[0][1] = pos_y + y_off;
        pos[1][0] = pos_x + GS_SCREEN_ORIGIN_X + 36;
        bottom = pos_y + 8;
        pos[1][1] = bottom + y_off;
        pos[0][0] *= 16;
        pos[0][1] *= 16;
        pos[1][0] *= 16;
        pos[1][1] *= 16;
        func_00178700(rgba, pos, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        sprintf(text, "~%s", elem_names[i]);
        row = i * 11 + 8;
        row_y = pos_y + row;
        func_001689C0(pos_x + 42, row_y, text, 0, 0x100);
        sprintf(text, "~%3d", game_work_state.elem_power[i]);
        func_001689C0(pos_x + 124, row_y, text, 1, 0x100);
        if (preview == 1) {
            if (game_work_state.elem_power[i] < ring_menu_buffer->elem_power[i]) {
                func_001689C0(pos_x + 171, row_y, "r", 0, 0x100);
                sprintf(text, "~%3d", ring_menu_buffer->elem_power[i]);
                func_001689C0(pos_x + 192, row_y, text, 5, 0x100);
            }

            if (ring_menu_buffer->elem_power[i] < game_work_state.elem_power[i]) {
                func_001689C0(pos_x + 171, row_y, "r", 0, 0x100);
                sprintf(text, "~%3d", ring_menu_buffer->elem_power[i]);
                func_001689C0(pos_x + 192, row_y, text, 6, 0x100);
            }
        }
    }
}

void func_0016AB80(s32 pos_x, s32 pos_y, s32 image, s32 frame, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 u;

    u = frame * 0.125f;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = alpha;
    rgba[1] = alpha;
    rgba[0] = alpha;
    rgba[3] = 0x80;
    func_00166410(image + 0x21, 0, 0);
    tex_uv[0] = u;
    tex_uv[1] = 0.001f;
    tex_uv[2] = u + 0.0938f;
    tex_uv[3] = 0.75f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 25) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    func_00178700(rgba, pos, 0x4007880561312640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

void func_0016ACF0(s32 pos_x, s32 pos_y, s32 image, s32 frame, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 u;

    u = frame * 0.125f;
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = alpha;
    rgba[1] = alpha;
    rgba[0] = alpha;
    rgba[3] = 0x80;
    func_00166410(image + 0x21, 0, 0);
    tex_uv[0] = u;
    tex_uv[1] = 0.0f;
    tex_uv[2] = u + 0.096f;
    tex_uv[3] = 0.78f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 16) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
    func_00178700(rgba, pos, 0x4007880561312640ULL, tex_uv, 0x306B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

void UiOption_DrawChoice(s32 lower_half, s32 pos_x, s32 pos_y, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[2] = alpha;
    rgba[1] = alpha;
    rgba[0] = alpha;
    rgba[3] = 0x80;
    func_00166410(0x34, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = (lower_half != 0) ? 0.5f : 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = (lower_half != 0) ? 0.999f : 0.499f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y - 4) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 64) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    func_00178700(rgba, pos, 0x400788059930A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

void McSave_DrawAccessIcon(s32 pos_x, s32 pos_y, s32 mode) {
    s32 bar[2][4];
    s32 quad[4][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 off_x[4];
    s32 off_y[4];
    f32 base;
    s32 blink;
    s32 shade;
    s32 icon_x;
    s32 icon_y;

    /* the diamond corners sit at 7/4, 5/4, 1/4 and 3/4 pi, turned an eighth of a turn per frame */
    base = (f32)(mc_access_icon_frame % 8) * 6.283185f * 0.125f;
    off_x[0] = sinf(5.497787f - base) * 22.627417f;
    off_y[0] = cosf(5.497787f - base) * 11.313708f;
    off_x[1] = sinf(3.9269905f - base) * 22.627417f;
    off_y[1] = cosf(3.9269905f - base) * 11.313708f;
    off_x[2] = sinf(0.7853981f - base) * 22.627417f;
    off_y[2] = cosf(0.7853981f - base) * 11.313708f;
    off_x[3] = sinf(2.3561945f - base) * 22.627417f;
    off_y[3] = cosf(2.3561945f - base) * 11.313708f;
    mc_access_icon_frame++;
    bar[0][3] = 0;
    bar[0][2] = 0;
    bar[1][3] = 0;
    bar[1][2] = 0;
    quad[1][3] = 0;
    quad[1][2] = 0;
    quad[0][3] = 0;
    quad[0][2] = 0;
    quad[3][3] = 0;
    quad[3][2] = 0;
    quad[2][3] = 0;
    quad[2][2] = 0;
    if (mode == 1) {
        quad[3][2] = 0x124F800;
        quad[2][2] = 0x124F800;
        quad[1][2] = 0x124F800;
        quad[0][2] = 0x124F800;
        bar[1][2] = 0x124F800;
        bar[0][2] = 0x124F800;
    }

    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    icon_x = pos_x + GS_SCREEN_ORIGIN_X + 24;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    icon_y = pos_y + GS_SCREEN_ORIGIN_Y + 20;
    rgba[3] = 0x80;
    func_00166410(0x31, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[1] = 0.001f;
    tex_uv[3] = 0.999f;
    quad[0][0] = (icon_x + off_x[0]) * 16;
    quad[0][1] = (icon_y + off_y[0]) * 16;
    quad[1][0] = (icon_x + off_x[1]) * 16;
    quad[1][1] = (icon_y + off_y[1]) * 16;
    quad[2][0] = (icon_x + off_x[2]) * 16;
    quad[2][1] = (icon_y + off_y[2]) * 16;
    quad[3][0] = (icon_x + off_x[3]) * 16;
    quad[3][1] = (icon_y + off_y[3]) * 16;
    func_0017B000(rgba, quad, 0x4007880555306640ULL, tex_uv, 0x200000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    if (mc_access_icon_frame % 32 < 16) {
        blink = mc_access_icon_frame % 32;
    } else {
        blink = 32 - mc_access_icon_frame % 32;
    }

    blink = blink * 4 + 0x40;
    rgba[3] = blink;
    shade = ring_menu_work.frame_count % 2 * 0x30 + 0x70;
    rgba[2] = shade;
    rgba[1] = shade;
    rgba[0] = shade;
    func_00166410(0x33, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.5f;
    bar[0][0] = (pos_x + GS_SCREEN_ORIGIN_X - 16) * 16;
    bar[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 28) * 16;
    bar[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 60) * 16;
    bar[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 44) * 16;
    func_00178700(rgba, bar, 0x4007880599306640ULL, tex_uv, 0x306B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void effect_emit_a_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 shade, s32 alpha) {
    s32 coords[2][4];
    s32 color[4];
    f32 tex_uv[4];
    s32 row;
    f32 u_base;
    f32 v_base;

    row = elem_idx / 4;
    v_base = (f32)row * 0.25f;
    u_base = (f32)(elem_idx - (row * 4)) * 0.25f;
    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    coords[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    color[3] = alpha;
    color[2] = shade + 0x10;
    color[1] = color[2];
    color[0] = color[2];
    func_00166410(0x29, 0, 0);
    tex_uv[2] = u_base + 0.1874f;
    tex_uv[3] = v_base + 0.1874f;
    coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    coords[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 24) * 16;
    coords[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    tex_uv[0] = u_base;
    tex_uv[1] = v_base;
    func_00178700(color, coords, 0x40078805DD312640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void effect_emit_a_noop(s32 pos_x, s32 pos_y, s32 side) {
    s32 unused[16]; /* never read; gives retail's frame size */

    (void)unused;
    (void)pos_x;
    (void)pos_y;
    (void)side;
}

void ListMenu_Open(s32 menu_id, s32 selected) {
    s32 i;
    s32 flag; /* the 1 is loaded before the loop counter only through a local */

    effect_config_menus[menu_id].timer = 0;
    effect_config_menus[menu_id].state = 1;
    effect_config_menus[menu_id].selected = selected;
    flag = 1;
    for (i = 7; i >= 0; i--) {
        effect_config_menus[menu_id].sfx_ids[i] = flag;
    }

    for (i = 0; i < 8; i++) {
        effect_config_menus[menu_id].cur_x[i] = effect_config_menus[menu_id].start_x;
        effect_config_menus[menu_id].cur_y[i] = effect_config_menus[menu_id].start_y;
    }

    item_act_a_set_cursor_target(effect_config_menus[menu_id].pos_x - 16,
            effect_config_menus[menu_id].pos_y + effect_config_menus[menu_id].selected * 16,
            effect_config_menus[menu_id].open_frames);
}

void effect_emit_a_close_menu(s32 menu_id) {
    effect_config_menus[menu_id].timer = 0;
    effect_config_menus[menu_id].state = 0;
}

s32 ListMenu_Update(s32 menu_id, s32 cursor) {
    ItemCursorInterp interp;
    char text[80];
    ListMenu *menu;
    s32 half;
    s32 style;
    s32 alpha;
    s32 i;
    s32 shade;
    s32 result;

    menu = &effect_config_menus[menu_id];
    half = menu->open_frames / 2;
    if (menu->state == 0) {
        return 0;
    }

    style = menu->flags >> 1;
    style &= 1;
    if (ring_menu_work.frame_count % 32 < 16) {
        alpha = ring_menu_work.frame_count % 32;
    } else {
        alpha = 32 - ring_menu_work.frame_count % 32;
    }

    alpha = alpha * 3 + 0x78;
    if (cursor == -1) {
        alpha = 0x90;
    }

    for (i = 0; i < menu->item_count; i++) {
        if (menu->timer <= half) {
            interp.start_x = menu->start_x;
            interp.start_y = menu->start_y;
            interp.target_x = menu->pos_x;
            interp.target_y = menu->pos_y;
            interp.step = menu->timer;
            interp.duration = half;
            item_act_g_interp_point(&interp);
            func_001683B0(interp.cur_x, interp.cur_y, 0x30, menu->width, style);
            menu->cur_x[i] = interp.cur_x;
            menu->cur_y[i] = interp.cur_y;
        } else if (menu->timer <= menu->open_frames) {
            interp.step = menu->timer - half;
            interp.start_x = menu->pos_x;
            interp.start_y = menu->pos_y;
            interp.target_x = menu->pos_x;
            interp.target_y = menu->pos_y + i * 16;
            interp.duration = half;
            item_act_g_interp_point(&interp);
            func_001683B0(interp.cur_x, interp.cur_y, 0x30, menu->width, style);
            sprintf(text, "_333%s", menu->labels[i]);
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    interp.cur_x + 0x1C, interp.cur_y + 2, text);
            menu->cur_x[i] = interp.cur_x;
            menu->cur_y[i] = interp.cur_y;
        } else {
            menu->cur_x[i] = (i == menu->selected)                ? menu->pos_x
                             : (menu->cur_x[i] < menu->pos_x + 8) ? menu->cur_x[i] + 1
                                                                  : menu->cur_x[i];
            menu->cur_y[i] = menu->pos_y + i * 16;
            shade = (i == menu->selected) ? alpha : 0x30;
            func_001683B0(menu->cur_x[i], menu->cur_y[i], shade, menu->width, style);
            if (shade == alpha) {
                sprintf(text, "%s", menu->labels[i]);
            } else {
                sprintf(text, "_333%s", menu->labels[i]);
            }

            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    menu->cur_x[i] + 0x1C, menu->cur_y[i] + 2, text);
        }
    }

    result = menu->state;
    switch (result) {
    case 1:
        menu->timer++;
        if (menu->open_frames < menu->timer) {
            result = 2;
            menu->state = 2;
        }

        break;
    case 2:
        if (menu->close_req != 0) {
            menu->state = 9;
            menu->timer = menu->open_frames;
            menu->close_req = 0;

            return 8;
        }

        if (cursor == -1) {
            break;
        }

        if (menu->flags & 1) {
            ring_menu_work.pending_slot = menu_id;
        }

        if (ring_menu_work.explain.half.state != 0) {
            break;
        }

        if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
            menu->state = 9;
            menu->timer = menu->open_frames;

            return 8;
        }

        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(
                    menu->sfx_ids[menu->selected]);
            result = menu->selected + 0x100;
            break;
        }

        switch (func_001765B0(10)) {
        case 0x10:
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            menu->selected = ((menu->selected == 0) ? menu->item_count : menu->selected) - 1;
            item_act_a_set_cursor_target(menu->pos_x - 16, menu->cur_y[menu->selected], 8);
            result = menu->selected + 0x200;
            break;
        case 0x40:
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            menu->selected = (menu->selected == menu->item_count - 1) ? 0 : menu->selected + 1;
            item_act_a_set_cursor_target(menu->pos_x - 16, menu->cur_y[menu->selected], 8);
            result = menu->selected + 0x200;
            break;
        default:
            return result;
        }

        break;
    case 9:
        menu->timer--;
        if (menu->timer < 0) {
            menu->state = 0;
            result = 0;
        }

        break;
    }

    return result;
}

void func_0016BC38(void) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    const char *text;

    if (ring_menu_work.pending_slot != -1) {
        ring_menu_work.explain_fade =
                (ring_menu_work.explain_fade < 16) ? ring_menu_work.explain_fade + 1 : 16;
    }

    if (ring_menu_work.pending_slot == -1) {
        ring_menu_work.explain_fade =
                (ring_menu_work.explain_fade > 0) ? ring_menu_work.explain_fade - 1 : 0;
    }

    if (ring_menu_work.explain_fade != 0) {
        pos[0][3] = 0;
        pos[0][2] = 0;
        pos[1][3] = 0;
        pos[1][2] = 0;
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
        rgba[3] = ring_menu_work.explain_fade * 8;
        rgba[2] = 0x60;
        rgba[1] = 0x60;
        rgba[0] = 0x60;
        func_00166410(23, 0, 0);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        pos[0][0] = (448 + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = (204 + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = (212 + GS_SCREEN_ORIGIN_Y) * 16;
        func_00178700(rgba, pos, 0x400788051930A640ULL, tex_uv, 0x302B4000, 1);
        GS_WAIT_TRANSFER_IDLE();
    }

    if (ring_menu_work.pending_slot != -1 && ring_menu_work.explain.half.state == 0) {
        if ((pad_buttons_held & 0x1000) && (pad_buttons_pressed & 0x1000)) {
            ring_menu_work.explain.half.timer = 0;
            ring_menu_work.explain.half.state = 1;
        }
    }

    if (ring_menu_work.explain.half.state != 0) {
        UiPanel_DrawBackground(0, 0, 640, 224, ring_menu_work.explain.half.timer * 6);
        func_00167B20(80, 40, 416, 112, ring_menu_work.explain.half.timer * 16 + 1000);
        if (ring_menu_work.explain.half.timer == 8) {
            func_00177858(96, 46, "_485\301\340\272\356\300\342\314\300");
            func_00177858(96, 64, "_774\241\312\245\271\245\306\241\274\245\277\245\271\241\313");
            text = "\300\342\314\300\244\267\244\336\244\271\300\342\314\300\244\267\244\336\244\271\300\342\314\300\244\267\244\336\244\271\244\263\244\263\244\307";
            func_00177858(96, 88, text);
            func_00177858(96, 100, text);
            func_00177858(96, 112, text);
            func_00177858(96, 124, text);
            func_00177858(96, 136, text);
        }

        /* state 1 with the timer at 8: fully open */
        if (ring_menu_work.explain.both == 0x80001 && (pad_buttons_held & 0x1000) &&
                (pad_buttons_pressed & 0x1000)) {
            ring_menu_work.explain.half.state = 2;
        }

        if (ring_menu_work.explain.half.state == 1) {
            ring_menu_work.explain.half.timer = (ring_menu_work.explain.half.timer < 8)
                                                        ? ring_menu_work.explain.half.timer + 1
                                                        : 8;
        }

        if (ring_menu_work.explain.half.state == 2) {
            ring_menu_work.explain.half.timer = (ring_menu_work.explain.half.timer > 0)
                                                        ? ring_menu_work.explain.half.timer - 1
                                                        : 0;
        }

        /* state 2 with the timer back at 0: closed */
        if (ring_menu_work.explain.both == 2) {
            ring_menu_work.explain.half.state = 0;
        }
    }
}

void item_w28_i_draw_item_preview(s32 category, s32 item_id, s32 pos_x, s32 pos_y) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 desc_id;

    func_00167B20(pos_x, pos_y, 264, 8, 0x80);
    if (item_id == 0) {
        return;
    }

    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    coords[1][2] = 0;
    if (category == 0) {
        desc_id = item_id + 0x44C;
    }

    if (category == 1) {
        desc_id = item_id + 0x64;
    }

    if (category == 2) {
        desc_id = item_id + 0x3E8;
    }

    if (category == 3) {
        desc_id = item_id + 0x384;
    }

    if (category == 1 && item_id == 0x7F) {
        desc_id = 0x64;
    }

    if (item_act_g_poll_cd_read() == desc_id) {
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
        coords[0][3] = 0;
        coords[0][2] = 0;
        coords[1][3] = 0;
        coords[1][2] = 0;
        rgba[2] = 0x80;
        rgba[1] = 0x80;
        rgba[0] = 0x80;
        rgba[3] = 0x80;
        ring_upload_64x64_texture(0, ring_menu_buffer->desc_buf);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 8) * 16;
        coords[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 4) * 16;
        coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 72) * 16;
        coords[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 36) * 16;
        func_00178700(rgba, coords, 0x4007880598006640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }

    switch (category) {
    case 0:
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 6, item_info_table[item_id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 18, item_info_table[item_id].desc, 0x555);
        break;
    case 1:
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 6, spell_entry_table[item_id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 18, spell_entry_table[item_id].desc, 0x555);
        break;
    case 2:
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 6, magic_info_table[item_id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 18, magic_info_table[item_id].desc, 0x555);
        break;
    case 3:
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 6, ring_info_table[item_id].name, 0x774);
        item_act_h_draw_text_fmt_c(pos_x + 80, pos_y + 18, ring_info_table[item_id].desc, 0x555);
        break;
    }
}

INCLUDE_ASM(func_0016C2D8);

void func_0016C760(s32 pos_x, s32 pos_y, s32 lit) {
    ItemCursorInterp bob;
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 period;
    s32 phase;
    s32 fade;

    period = 24;
    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    bob.target_y = 12;
    coords[1][2] = 0;
    bob.start_y = 0;
    bob.step = ring_menu_work.frame_count % period + 1;
    bob.duration = period;
    item_act_g_interp_point(&bob);
    phase = ring_menu_work.frame_count % 24;
    fade = (phase < 12) ? phase : period - phase;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[3] = fade * 8 + 32;
    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    coords[1][2] = 0;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    func_00166410(0x13, 0, 0);
    bob.cur_y = 0;
    if (lit == 0) {
        tex_uv[0] = 0.5f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.875f;
        tex_uv[3] = 0.75f;
        coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
        coords[0][1] = (pos_y + bob.cur_y + GS_SCREEN_ORIGIN_Y) * 16;
        coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 24) * 16;
        coords[1][1] = (pos_y + bob.cur_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    } else {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.375f;
        tex_uv[3] = 0.75f;
        coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
        coords[0][1] = (pos_y + bob.cur_y + GS_SCREEN_ORIGIN_Y) * 16;
        coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 24) * 16;
        coords[1][1] = (pos_y + bob.cur_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    }

    func_00178700(rgba, coords, 0x4007880559306640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void func_0016C9A0(void) {
    s32 i;

    D_0035C4D8 = 0;
    for (i = 0; i < ring_menu_buffer->name_list.item_count; i++) {
        D_0035C4D8 += ring_menu_buffer->name_list.item_kinds[i] *
                      ring_menu_buffer->name_list.chosen_counts[i];
    }
}

void func_0016C9F0(void) {
    s32 i;

    D_0035C4DC = 0;
    for (i = 0; i < ring_menu_buffer->name_list.item_count; i++) {
        D_0035C4DC += ring_menu_buffer->name_list.chosen_counts[i];
    }
}

void item_act_c_reset_list_menu(RingMenuList *list) {
    s32 cursor_off;

    list->state = 0;
    list->step = 0;
    list->scroll = 0;
    list->result = 0;
    cursor_off = list->selected * 14 + 8;
    item_act_a_set_cursor_target(list->pos_x - 16, list->pos_y + cursor_off, 8);
    if (list->item_count == 0) {
        item_act_a_set_cursor_target(-96, list->pos_y + cursor_off, 8);
    }
}

INCLUDE_ASM(func_0016CAC0);
INCLUDE_ASM(func_0016D7A8);
INCLUDE_ASM(func_0016DA60);
INCLUDE_ASM(func_0016DFF8);

void func_0016E180(s32 page) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    u8 unused[0x50]; /* never read; gives retail's frame size */
    s32 entry_id;

    (void)unused;
    entry_id = page + 16;
    if (item_act_g_poll_cd_read() == entry_id) {
        coords[0][3] = 0;
        coords[0][2] = 0;
        coords[1][3] = 0;
        coords[1][2] = 0;
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
        coords[0][3] = 0;
        coords[0][2] = 0;
        coords[1][3] = 0;
        coords[1][2] = 0;
        rgba[2] = 0x80;
        rgba[1] = 0x80;
        rgba[0] = 0x80;
        rgba[3] = 0x80;
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        Texture_UploadStagePage(page, 0);
        coords[0][0] = (GS_SCREEN_ORIGIN_X + 64) * 16;
        coords[0][1] = (GS_SCREEN_ORIGIN_Y + 64) * 16;
        coords[1][0] = (GS_SCREEN_ORIGIN_X + 320) * 16;
        coords[1][1] = (GS_SCREEN_ORIGIN_Y + 192) * 16;
        func_00178700(rgba, coords, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        Texture_UploadStagePage(page, 1);
        coords[0][0] = (GS_SCREEN_ORIGIN_X + 320) * 16;
        coords[0][1] = (GS_SCREEN_ORIGIN_Y + 64) * 16;
        coords[1][0] = (GS_SCREEN_ORIGIN_X + 576) * 16;
        coords[1][1] = (GS_SCREEN_ORIGIN_Y + 192) * 16;
        func_00178700(rgba, coords, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}

void item_act_c_upload_slot_icon(void) {
    item_tex_state->upload_active = 1;
    ring_upload_64x64_texture(
            0x2740, item_tex_state->icon_tex_buf + (item_tex_state->slot_idx << 14));
}

void item_act_c_clear_ring_slots(void) {
    s16 *slot_ptr;
    s32 i;

    item_tex_state->fade_timer = 0;
    slot_ptr = &item_tex_state->vars[7];
    for (i = 7; i >= 0; i--) {
        *slot_ptr-- = 0;
    }
}

void item_act_d_reset_menu_slots(void) {
    EffectOrbSlot **slot_ptr;
    EffectOrbSlot *slot;
    s32 i;

    item_tex_state->unk_04 = 0;
    item_tex_state->timer = 0;
    slot_ptr = D_01ADE978;
    for (i = 5; i >= 0; i--) {
        slot = *slot_ptr++;
        slot->unk_30 = 0;
        slot->magic_id = 0;
    }
}

void item_act_d_draw_page_tabs(s32 page, s32 show_all) {
    switch (page) {
    case 0:
        effect_emit_a_draw_element_icon(1, 272, 198, 0x80, 0x80);
        effect_emit_a_draw_element_icon(0, 372, 198, 0x80, 0x80);
        item_act_h_draw_text_fmt_b(144, 188, "Choose a ring.");
        item_act_h_draw_text_fmt_b(304, 201, "_777OK");
        item_act_h_draw_text_fmt_b(404, 201, "_777Cancel", 0x668);
        break;
    case 1:
        effect_emit_a_draw_element_icon(1, 152, 198, 0x80, 0x80);
        effect_emit_a_draw_element_icon(2, 232, 198, 0x80, 0x80);
        effect_emit_a_draw_element_icon(3, 312, 198, 0x80, (show_all == 0) ? 0x30 : 0x80);
        effect_emit_a_draw_element_icon(0, 408, 198, 0x80, 0x80);
        item_act_h_draw_text_fmt_b(144, 188, "Choose a location.");
        item_act_h_draw_text_fmt_b(184, 201, "_777OK");
        item_act_h_draw_text_fmt_b(264, 201, "_777Reset");
        item_act_h_draw_text_fmt_b(344, 201, (show_all == 0) ? "_233Combine" : "_777Combine");
        item_act_h_draw_text_fmt_b(440, 201, "_777Cancel");
        break;
    case 2:
        effect_emit_a_draw_element_icon(1, 272, 198, 0x80, 0x80);
        effect_emit_a_draw_element_icon(0, 372, 198, 0x80, 0x80);
        item_act_h_draw_text_fmt_b(144, 188, "Choose a Gem to combine.");
        item_act_h_draw_text_fmt_b(304, 201, "_777OK");
        item_act_h_draw_text_fmt_b(404, 201, "_777Cancel", 0x668);
        break;
    }
}

void *func_0016E638(u8 *icon_tex_buf, void *buffer) {
    EffectOrbSlot *slot;
    u8 *bytes;
    s32 i;

    ring_menu_work.step = 0;
    ring_menu_work.result = 0;
    menu_cursor_drawn_x = -0x80;
    menu_cursor_drawn_y = ring_menu_work.page_index * 16 + 0x70;
    menu_cursor_x = -0x80;
    item_cursor_interp.duration = 0;
    D_0035C4E8 = 1;
    item_tex_state = &D_002103B0;
    menu_cursor_y = ring_menu_work.page_index * 16 + 0x70;
    ring_menu_work.frame_count = 0;
    for (i = 5; i >= 0; i--) {
        D_01ADE978[i] = &D_00210BB0[i];
    }

    item_tex_state->state = 0;
    item_tex_state->icon_tex_buf = icon_tex_buf;
    item_tex_state->fade_timer = 0;
    item_tex_state->frame_count = 0;
    item_tex_state->unk_04 = 0;
    item_tex_state->upload_active = 0;
    item_tex_state->backdrop_alpha = 0;
    for (i = 0; i < 6; i++) {
        slot = D_01ADE978[i];
        slot->unk_30 = 0;
        slot->magic_id = 0;
    }

    item_act_c_clear_ring_slots();
    item_act_d_reset_menu_slots();
    D_0035C4D4 = 0;
    for (i = 0; i < 64; i++) {
        D_0035C4D4 += magic_level_table[i];
    }

    ring_menu_buffer = buffer;
    bytes = buffer;
    for (i = 0; (u32)i < sizeof(RingMenuBuffer); i++) {
        *bytes++ = 0;
    }

    ring_menu_list_entries = ring_menu_buffer->list_items;
    item_tex_state->magic_tex_buf = stage_asset_buf_a;
    Player_UpdateElemPower();
    item_act_g_reset_cd_req();

    return buffer + 0x20000;
}

s32 func_0016E7C8(void) {
    s8 unused[0x50]; /* never read; gives retail's frame size */

    (void)unused;
    if (item_tex_state->backdrop_alpha != 0) {
        UiPanel_DrawBackground(0, 0, 640, 224, item_tex_state->backdrop_alpha);
    }

    switch (item_tex_state->state) {
    case 0:
        if (item_tex_state->fade_timer == 0) {
            ListMenu_Open(20, 0);
        }

        func_0016E910();
        break;
    case 1:
        func_0016EBF8();
        break;
    case 2:
        func_0016FD70();
        break;
    case 10:
        func_0016FB60();
        break;
    case 11:
        func_00170AC0();
        break;
    case 3:
        func_00170D18();
        break;
    case 999:
        return -1;
    }

    ring_menu_work.frame_count++;
    item_tex_state->frame_count++;

    return 0;
}

void func_0016E910(void) {
    s32 result;
    s32 fade;
    s32 pos_x;
    s32 pos_y;
    s32 i;

    fade = ++item_tex_state->fade_timer;
    if (fade < 17 && item_tex_state->backdrop_alpha != 80) {
        item_tex_state->backdrop_alpha = fade * 5;
    }

    if (item_tex_state->vars[1] == -1 && item_tex_state->backdrop_alpha > 0) {
        item_tex_state->backdrop_alpha -= 5;
    }

    if (item_tex_state->vars[0] == 0) {
        result = ListMenu_Update(20, item_tex_state->vars[1]);
        switch (result) {
        case 9:
            item_act_a_set_cursor_target(-128, 128, 16);
            item_tex_state->vars[1] = -1;
            break;
        case 0:
            item_act_c_clear_ring_slots();
            item_tex_state->state = 999;

            return;
        default:
            if (result & 0x100) {
                item_tex_state->vars[3] = 0;
                switch (result & 0xFF) {
                case 0:
                    item_tex_state->vars[2] = 0;
                    item_tex_state->vars[0] = 1;
                    break;
                case 1:
                    item_tex_state->vars[0] = 1;
                    item_tex_state->vars[2] = 1;
                    break;
                case 2:
                    item_tex_state->vars[0] = 1;
                    item_tex_state->vars[2] = 2;
                    break;
                case 3:
                    D_003468DC[0] = 1;
                    break;
                }
            }

            break;
        }
    }

    if (item_tex_state->vars[0] == 1) {
        pos_x = item_tex_state->vars[3] * 21;
        pos_y = 16 + item_tex_state->vars[2] * 16 +
                (-6 - item_tex_state->vars[2] * 16) * item_tex_state->vars[3] / 8;
        func_001683B0(pos_x + 32, pos_y, 0x80, effect_config_menus[20].width, 0);
        func_00177858(
                pos_x + 60, pos_y + 2, effect_config_menus[20].labels[item_tex_state->vars[2]]);
        if (++item_tex_state->vars[3] >= 9) {
            item_tex_state->state = item_tex_state->vars[2] + 1;
            if (item_tex_state->state == 4) {
                item_tex_state->state = 999;
            }

            if (item_tex_state->state == 3) {
                for (i = 3; i >= 0; i--) {
                    D_01ADE968[i] = 0;
                }

                for (i = 0; i < 128; i++) {
                    if (ring_owned_counts[i] != 0) {
                        D_01ADE968[i / 32] |= 1 << (i % 32);
                    }
                }
            }

            item_act_c_clear_ring_slots();
            item_act_d_reset_menu_slots();
        }
    }
}

INCLUDE_ASM(func_0016EBF8);

void func_0016FB60(void) {
    char text[0x80];
    s32 i;

    if (item_tex_state->vars[0] == 0) {
        if (item_tex_state->backdrop_alpha > 0) {
            item_tex_state->backdrop_alpha -= 5;
        }
    } else if (item_tex_state->vars[0] == 1) {
        ring_owned_counts[item_tex_state->timer]--;
        ring_owned_counts[item_tex_state->slot_idx]++;
        game_work_state.ring_seen_bits[item_tex_state->slot_idx / 32] |=
                1 << (item_tex_state->slot_idx % 32);
        for (i = 0; i < 5; i++) {
            if (item_tex_state->timer == game_work_state.equipped_rings[i]) {
                game_work_state.equipped_rings[i] = item_tex_state->slot_idx;
                Player_UpdateElemPower();
                break;
            }
        }

        item_tex_state->vars[1] = 0;
        item_tex_state->vars[0]++;
    } else if (item_tex_state->vars[0] == 2) {
        func_00167B20(96, 172, 384, 12, 0x80);
        sprintf(text, "_883%s", spell_entry_table[item_tex_state->slot_idx].name);
        item_act_h_draw_text_fmt_a(112, 178, text);
        func_00177858(strlen(spell_entry_table[item_tex_state->slot_idx].name) * 12 + 124, 178,
                "acquired.");
        effect_emit_a_draw_element_icon(1, 416, 196, 0x80, 0x80);
        func_00177858(448, 197, "_777OK");
        if (((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) ||
                ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000))) {
            item_act_g_play_cancel_sfx(2);
            item_act_c_clear_ring_slots();
            item_act_d_reset_menu_slots();
            item_tex_state->upload_active = 0;
            item_tex_state->state = 0;
        }
    }
}

INCLUDE_ASM(func_0016FD70);

void func_00170AC0(void) {
    char text[0x80];

    if (item_tex_state->vars[0] == 0) {
        if (item_tex_state->backdrop_alpha > 0) {
            item_tex_state->backdrop_alpha -= 5;
        }
    } else if (item_tex_state->vars[0] == 1) {
        ring_owned_counts[item_tex_state->slot_idx]++;
        item_tex_state->vars[1] = 0;
        game_work_state.ring_seen_bits[item_tex_state->slot_idx / 32] |=
                1 << (item_tex_state->slot_idx % 32);
        item_tex_state->vars[0]++;
    } else if (item_tex_state->vars[0] == 2) {
        func_00167B20(96, 172, 384, 12, 0x80);
        if (ring_owned_counts[item_tex_state->slot_idx] < 100) {
            sprintf(text, "_883%s", spell_entry_table[item_tex_state->slot_idx].name);
            item_act_h_draw_text_fmt_a(112, 178, text);
            func_00177858(strlen(spell_entry_table[item_tex_state->slot_idx].name) * 12 + 124, 178,
                    "acquired.");
        } else {
            func_00177858(112, 178, "Can't hold");
            sprintf(text, "_883%s_777.", spell_entry_table[item_tex_state->slot_idx].name);
            item_act_h_draw_text_fmt_a(244, 178, text);
        }

        effect_emit_a_draw_element_icon(1, 416, 196, 0x80, 0x80);
        func_00177858(448, 197, "_777OK");
        if (((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) ||
                ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000))) {
            if (ring_owned_counts[item_tex_state->slot_idx] >= 100) {
                ring_owned_counts[item_tex_state->slot_idx] = 99;
            }

            item_act_g_play_cancel_sfx(2);
            item_act_c_clear_ring_slots();
            item_act_d_reset_menu_slots();
            item_tex_state->upload_active = 0;
            item_tex_state->state = 0;
        }
    }
}

INCLUDE_ASM(func_00170D18);

void item_act_d_close_ring_menu(void) {
    s8 unused_buf[0x50];
    s32 step_scaled;

    (void)unused_buf;
    func_00166CD0();
    step_scaled = (8 - ring_menu_work.step) * 2;
    StatusPanel_DrawStats(0x1C, step_scaled * 0xC - 0xB0);
    StatusPanel_DrawClock(0x288 - ((step_scaled * 0xF8) / 16), 0x14);
    StatusPanel_DrawElementPowers(0x1A0, 0xE0 - ((step_scaled * 0x74) / 16), 0x90, 0);
    ListMenu_Update(0, -1);
    ring_menu_work.step += 1;
    if (ring_menu_work.step >= 9) {
        ring_clear_menu_selection();
        ring_menu_work.result = -1;
    }
}

void RingMenu_UpdateMainList(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x50];
    s32 slide;
    s32 choice;

    (void)unused;
    if (ring_menu_work.step == 0) {
        ListMenu_Open(0, ring_menu_work.page_index);
    }

    func_00166CD0();
    slide = ring_menu_work.step;
    if (slide > 0x10) {
        slide = 0x10;
    }

    StatusPanel_DrawStats(0x1C, slide * 0xC - 0xB0);
    StatusPanel_DrawClock(0x288 - (slide * 0xF8) / 16, 0x14);
    StatusPanel_DrawElementPowers(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
    choice = ListMenu_Update(0, (slide == 0x10) ? 0 : -1);
    if (choice == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 2;
        item_act_a_set_cursor_target(-0x80, ring_menu_work.page_index * 16 + 0x70, 8);

        return;
    }

    if (choice & 0x100) {
        switch (choice & 0xFF) {
        case 0:
            ring_clear_menu_selection();
            ring_menu_work.state = 7;
            ring_menu_work.page_index = 0;
            ListMenu_Open(5, ring_menu_work.sub_menu_b);

            return;
        case 1:
            ring_clear_menu_selection();
            ring_menu_work.page_index = 1;
            ring_menu_work.state = 3;
            ListMenu_Open(1, ring_menu_work.equip_menu_sel);

            return;
        case 2:
            ring_clear_menu_selection();
            ring_menu_work.state = 5;
            ring_menu_work.equip_slots[0] = 1;

            return;
        case 3:
            ring_clear_menu_selection();
            ring_menu_work.page_index = 3;
            ring_menu_work.state = 6;
            ListMenu_Open(4, ring_menu_work.sub_menu_a);

            return;
        case 4:
            ring_clear_menu_selection();
            ring_menu_work.page_index = 4;
            ring_menu_work.state = 0x14;

            return;
        }
    }

    ring_menu_work.step++;
}

void RingMenu_UpdateEquipList(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x50];
    s32 step;
    s32 slide;
    /* the menu choice, then the panel x: one variable in retail */
    s32 value;
    s32 height;

    (void)unused;
    step = ring_menu_work.step;
    if (ring_menu_work.equip_slots[0] == 0) {
        func_00166CD0();
        StatusPanel_DrawStats(0x1C, 0x10);
        StatusPanel_DrawClock(0x190, 0x14);
        StatusPanel_DrawElementPowers(0x1A0, 0x6C, 0x90, 0);
        ListMenu_Update(0, -1);
        value = ListMenu_Update(1, 0);
        switch (value) {
        case 8:
            item_act_a_set_cursor_target(0x2C, ring_menu_work.page_index * 0x10 + 0x70, 0xC);
            break;
        case 0:
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            ring_menu_work.step = 0x10;
            break;
        default:
            if (value & 0x100) {
                ring_menu_work.equip_menu_sel = value & 0xFF;
                ring_menu_work.equip_slots[0] = 1;
                effect_emit_a_close_menu(0);
                effect_emit_a_close_menu(1);
            }

            break;
        }
    } else {
        func_00166CD0();
        slide = 0x10 - step;
        StatusPanel_DrawStats(0x1C, slide * 0xC - 0xB0);
        value = 0x288 - (slide * 0xF8) / 16;
        StatusPanel_DrawClock(value, 0x14);
        (void)&height;
        if (ring_menu_work.equip_menu_sel == 0) {
            value = 0x1A0 - (step * 0x38) / 16;
            height = step * 3 + 0x90;
        }

        if (ring_menu_work.equip_menu_sel == 1) {
            value = 0x1A0 - (step * 0x178) / 16;
            height = step * 3 + 0x90;
        }

        if (ring_menu_work.equip_menu_sel == 2) {
            value = 0x1A0 - (step * 0x38) / 16;
            height = step * 3 + 0x90;
        }

        StatusPanel_DrawElementPowers(value, 0x6C - (step * 0x52) / 16, height, 0);
        ring_menu_work.step++;
        if (ring_menu_work.step >= 0x11) {
            ring_clear_menu_selection();
            if (ring_menu_work.equip_menu_sel < 2) {
                ring_menu_work.state = 4;
                RingMenu_FormatEquippedLabels();
            } else {
                ring_menu_work.state = 0xF;
                ring_format_accessory_name();
            }
        }
    }
}

INCLUDE_ASM(func_00171D38);
INCLUDE_ASM(func_00172390);

void StatusMenu_ShowDetail(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x50];
    s32 slide;
    s32 rise;

    (void)unused;
    ring_menu_work.step += ring_menu_work.equip_slots[0];
    if (ring_menu_work.step < 9) {
        if (ring_menu_work.step == 1) {
            item_act_a_set_cursor_target(-0x40, 0x70, 0xC);
        }

        if (ring_menu_work.equip_slots[0] == -1) {
            func_00166CD0();
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            ring_menu_work.page_index = 2;
        } else {
            func_00166CD0();
            slide = (8 - ring_menu_work.step) * 2;
            StatusPanel_DrawStats(0x1C, slide * 0xC - 0xB0);
            StatusPanel_DrawClock(0x288 - (slide * 0xF8) / 16, 0x14);
            StatusPanel_DrawElementPowers(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        }
    } else if (ring_menu_work.step < 0x19) {
        func_00166CD0();
        rise = ring_menu_work.step - 8;
        func_001683B0(0x98, rise * 4 - 0x38, 0x80, 0xE8, 1);
        func_00177858(0xF2, rise * 4 - 0x36, "Status Detail");
        ListMenu_Update(8, -1);
        func_001694A0(0x280 - rise * 0x28, 0);
    } else {
        func_00166CD0();
        func_001683B0(0x98, 8, 0x80, 0xE8, 1);
        func_00177858(0xF2, 0xA, "Status Detail");
        func_001694A0(0, 0);
        if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            item_act_g_play_cancel_sfx(2);
            ring_menu_work.equip_slots[0] = -1;
            ring_menu_work.step = 0x18;
        }
    }
}

void item_act_e_menu_top(void) {
    s8 unused_buf[0x50];
    s32 step;
    s32 choice;
    s32 slide;

    (void)unused_buf;
    step = ring_menu_work.step;
    if (ring_menu_work.equip_slots[0] == 0) {
        func_00166CD0();
        StatusPanel_DrawStats(0x1C, 0x10);
        StatusPanel_DrawClock(0x190, 0x14);
        StatusPanel_DrawElementPowers(0x1A0, 0x6C, 0x90, 0);
        ListMenu_Update(0, -1);
        choice = ListMenu_Update(4, 0);
        switch (choice) {
        case 8:
            item_act_a_set_cursor_target(0x2C, ring_menu_work.page_index * 0x10 + 0x70, 0xC);
            break;
        case 0:
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            ring_menu_work.step = 0x10;
            break;
        default:
            if (choice & 0x100) {
                ring_menu_work.sub_menu_a = choice & 0xFF;
                ring_menu_work.equip_slots[0] = 1;
                effect_emit_a_close_menu(0);
                effect_emit_a_close_menu(4);
            }

            break;
        }
    } else {
        func_00166CD0();
        slide = 0x10 - step;
        StatusPanel_DrawStats(0x1C, slide * 0xC - 0xB0);
        StatusPanel_DrawClock(0x288 - (slide * 0xF8) / 16, 0x14);
        StatusPanel_DrawElementPowers(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        ring_menu_work.step++;
        if (ring_menu_work.step >= 0x11) {
            ring_clear_menu_selection();
            switch (ring_menu_work.sub_menu_a) {
            case 0:
                ring_menu_work.state = 0xC;
                item_act_a_set_cursor_target(0x1A, 0x26, 0x10);
                break;
            case 1:
                ring_menu_work.state = 0xD;
                item_act_a_set_cursor_target(0x1A, 0x2A, 0x10);
                break;
            case 2:
                ring_menu_work.state = 0xE;
                item_act_a_set_cursor_target(-0x40, 0x2A, 0x10);
                ring_menu_work.equip_slots[7] = game_work_state.button_config;
                break;
            }
        }
    }
}

void item_act_e_menu_sub(void) {
    s8 unused_buf[0x50];
    s32 step;
    s32 choice;
    s32 slide;

    (void)unused_buf;
    step = ring_menu_work.step;
    if (ring_menu_work.equip_slots[0] == 0) {
        func_00166CD0();
        StatusPanel_DrawStats(0x1C, 0x10);
        StatusPanel_DrawClock(0x190, 0x14);
        StatusPanel_DrawElementPowers(0x1A0, 0x6C, 0x90, 0);
        ListMenu_Update(0, -1);
        choice = ListMenu_Update(5, 0);
        switch (choice) {
        case 8:
            item_act_a_set_cursor_target(0x2C, ring_menu_work.page_index * 0x10 + 0x70, 0xC);
            break;
        case 0:
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            ring_menu_work.step = 0x10;
            break;
        default:
            if (choice & 0x100) {
                ring_menu_work.sub_menu_b = choice & 0xFF;
                ring_menu_work.equip_slots[0] = 1;
                effect_emit_a_close_menu(0);
                effect_emit_a_close_menu(5);
            }

            break;
        }
    } else {
        func_00166CD0();
        slide = 0x10 - step;
        StatusPanel_DrawStats(0x1C, slide * 0xC - 0xB0);
        StatusPanel_DrawClock(0x288 - (slide * 0xF8) / 16, 0x14);
        StatusPanel_DrawElementPowers(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        ring_menu_work.step++;
        if (ring_menu_work.step >= 0x11) {
            ring_clear_menu_selection();
            switch (ring_menu_work.sub_menu_b) {
            case 0:
                ring_menu_work.state = 8;
                break;
            case 1:
                ring_menu_work.state = 9;
                break;
            case 2:
                ring_menu_work.state = 0xA;
                break;
            case 3:
                ring_menu_work.state = 0xB;
                break;
            }
        }
    }
}

void ItemsMenu_Update(void) {
    s32 i;
    s32 value;
    s32 open;

    func_00166CD0();
    func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x122, 0xA, "Items");
    if (ring_menu_work.step == 0) {
        sound_w47_e_build_item_list();
        ring_menu_buffer->name_list.flags = 0x8C;
        ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
        ring_menu_buffer->name_list.prev_selected = 999;
        ring_menu_buffer->name_list.pos_x = 0x10;
        ring_menu_buffer->name_list.pos_y = 0x1C;
        ring_menu_buffer->name_list.width = 0x120;
        ring_menu_buffer->name_list.height = 0x88;
        ring_menu_buffer->name_list.page_rows = 11;
        ring_menu_buffer->name_list.selected = 0;
        ring_menu_buffer->name_list.icon_id = 0;
        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->name_list.names[i],
                    item_info_table[(s8)ring_menu_list_entries[i].slot_id].name);
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.icon_ids[i] = ring_menu_list_entries[i].quantity;
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.magic_ids[i] = ring_menu_list_entries[i].category;
        }

        item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
    }

    func_00167B20(0x170, 0x6C, 0xC0, 0, 0x60);
    item_act_a_draw_item_icon(7, 6, 0x180, 0x70);
    value = game_work_state.active_item;
    if (value != 0) {
        item_act_h_draw_text_fmt_a(0x188, 0x7C, item_info_table[value].name);
    }

    func_0016C2D8(0, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    value = func_0016CAC0(&ring_menu_buffer->name_list);
    if (value == 1) {
        ring_load_category_desc(0,
                ring_menu_work.equip_slots[7] =
                        (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id);
    }

    if (value == 4) {
        ring_menu_work.equip_slots[7] =
                (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id;
        ring_menu_buffer->name_list.flags |= 0x10;
        ListMenu_Open(9, 0);
        D_00344A49[0] = 2;
        ring_menu_work.equip_slots[0] = 1;
    }

    if (value == 6) {
        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
        if (game_work_state.active_item == ring_menu_work.equip_slots[7]) {
            game_work_state.active_item = 0;
        } else {
            game_work_state.active_item = ring_menu_work.equip_slots[7];
        }
    }

    if (value == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 1;

        return;
    }

    open = ring_menu_work.equip_slots[0];
    if (open == 1) {
        value = ListMenu_Update(9, 0);
        switch (value) {
        case 8:
            ring_menu_buffer->name_list.prev_selected = 999;
            break;
        case 0:
            ring_menu_work.equip_slots[0] = 0;
            ring_menu_buffer->name_list.flags &= ~0x10;
            break;
        default:
            if (value & 0x100) {
                if ((value & 0xFF) == 0) {
                    ring_menu_work.result = -1;
                    item_use_request.pending = open;
                    item_use_request.item_id = ring_menu_work.equip_slots[7];

                    return;
                }

                D_00344A44[0] = open;
            }

            break;
        }
    }

    ring_menu_work.step++;
}

void RingsMenu_Update(void) {
    s32 result;
    s32 i;
    s32 row;
    s32 pos_y;

    func_00166CD0();
    func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x122, 0xA, "Rings");
    if (ring_menu_work.step == 0) {
        ring_build_owned_list();
        ring_menu_buffer->name_list.flags = 0x4C;
        ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
        ring_menu_buffer->name_list.prev_selected = 999;
        ring_menu_buffer->name_list.pos_x = 0x10;
        ring_menu_buffer->name_list.pos_y = 0x1C;
        ring_menu_buffer->name_list.width = 0x120;
        ring_menu_buffer->name_list.height = 0x88;
        ring_menu_buffer->name_list.page_rows = 11;
        ring_menu_buffer->name_list.selected = 0;
        ring_menu_buffer->name_list.icon_id = 1;
        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->name_list.names[i],
                    spell_entry_table[(s8)ring_menu_list_entries[i].slot_id].name);
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.icon_ids[i] = ring_menu_list_entries[i].quantity;
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.magic_ids[i] = ring_menu_list_entries[i].category;
        }

        item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
    }

    func_0016C2D8(1, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    result = func_0016CAC0(&ring_menu_buffer->name_list);
    ring_menu_work.step++;
    if (ring_menu_work.equip_slots[0] == 0) {
        if (result == 1) {
            ring_load_category_desc(
                    1, ring_menu_work.equip_slots[7] =
                               (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected]
                                       .slot_id);
        }

        if (result == 9) {
            ring_menu_work.equip_slots[1] = 0;
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
        }

        if (result == 5) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
            ring_menu_work.equip_slots[1] = ring_menu_work.equip_slots[1] == 0;
        }
    }

    if (ring_menu_work.equip_slots[1] == 1) {
        row = (ring_menu_buffer->name_list.selected - ring_menu_buffer->name_list.scroll) * 14;
        pos_y = row + 0x30;
        if (pos_y >= 0xAA) {
            pos_y = row + 4;
        }

        UiPanel_DrawBackground(0x40, pos_y, 0x1A0, 0x20, 0xC0);
        func_00167B20(0x40, pos_y, 0x160, 0, 0x90);
        func_0016DFF8(0x40, pos_y, spell_entry_table[ring_menu_work.equip_slots[7]].elem_power);
    }
}

void MagGemMenu_Update(void) {
    s32 result;
    s32 i;

    func_00166CD0();
    func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x110, 0xA, "Mag Gems");
    if (ring_menu_work.step == 0) {
        ring_build_magic_list();
        ring_menu_buffer->name_list.flags = 0xC;
        ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
        ring_menu_buffer->name_list.prev_selected = 999;
        ring_menu_buffer->name_list.pos_x = 0x10;
        ring_menu_buffer->name_list.pos_y = 0x1C;
        ring_menu_buffer->name_list.width = 0x120;
        ring_menu_buffer->name_list.height = 0x88;
        ring_menu_buffer->name_list.page_rows = 11;
        ring_menu_buffer->name_list.selected = 0;
        ring_menu_buffer->name_list.icon_id = 2;
        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->name_list.names[i],
                    magic_info_table[(s8)ring_menu_list_entries[i].slot_id].name);
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.icon_ids[i] = ring_menu_list_entries[i].quantity;
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.magic_ids[i] = ring_menu_list_entries[i].category;
        }

        item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
    }

    func_0016C2D8(2, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    result = func_0016CAC0(&ring_menu_buffer->name_list);
    if (result == 1) {
        ring_load_category_desc(2,
                ring_menu_work.equip_slots[7] =
                        (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id);
    }

    if (result == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
    } else {
        ring_menu_work.step++;
    }
}

void WeaponsMenu_Update(void) {
    s32 result;
    s32 i;
    s32 row;
    s32 pos_y;

    func_00166CD0();
    func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x116, 0xA, "Weapons");
    if (ring_menu_work.step == 0) {
        sound_w49_a_build_ring_list(0);
        ring_menu_buffer->name_list.flags = 0x4C;
        ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
        ring_menu_buffer->name_list.prev_selected = 999;
        ring_menu_buffer->name_list.pos_x = 0x10;
        ring_menu_buffer->name_list.pos_y = 0x1C;
        ring_menu_buffer->name_list.width = 0x120;
        ring_menu_buffer->name_list.height = 0x88;
        ring_menu_buffer->name_list.page_rows = 11;
        ring_menu_buffer->name_list.selected = 0;
        ring_menu_buffer->name_list.icon_id = 3;
        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->name_list.names[i],
                    ring_info_table[(s8)ring_menu_list_entries[i].slot_id].name);
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.icon_ids[i] = ring_menu_list_entries[i].quantity;
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.magic_ids[i] = ring_menu_list_entries[i].category;
        }

        item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
    }

    ring_menu_work.step++;
    func_0016C2D8(3, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    result = func_0016CAC0(&ring_menu_buffer->name_list);
    if (result == 1) {
        ring_load_category_desc(3,
                ring_menu_work.equip_slots[7] =
                        (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id);
    }

    if (result == 9) {
        ring_clear_menu_selection();
        ring_menu_work.state = 1;

        return;
    }

    if (result == 5) {
        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
        ring_menu_work.equip_slots[1] = ring_menu_work.equip_slots[1] == 0;
    }

    if (ring_menu_work.equip_slots[1] == 1) {
        row = (ring_menu_buffer->name_list.selected - ring_menu_buffer->name_list.scroll) * 14;
        pos_y = row + 0x30;
        if (pos_y >= 0xAA) {
            pos_y = row + 4;
        }

        UiPanel_DrawBackground(0x40, pos_y, 0x1A0, 0x20, 0xC0);
        func_00167B20(0x40, pos_y, 0x160, 0, 0x90);
        func_0016DFF8(0x40, pos_y, ring_info_table[ring_menu_work.equip_slots[7]].elem_power);
    }
}

void OptionsMenu_Update(void) {
    char text[0x80];

    func_00166CD0();
    func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x116, 0xA, "Options");
    ring_menu_work.step++;
    if (ring_menu_work.step < 16) {
        func_00167B20(0x280 - ring_menu_work.step * 0x26, 0x1A, 0x200, 0x60, 0x80);
        func_00167B20(ring_menu_work.step * 0x26 - 0x240, 0x9A, 0x200, 0xE, 0x80);

        return;
    }

    func_00167B20(0x20, 0x1A, 0x200, 0x60, 0x80);
    func_00167B20(0x20, 0x9A, 0x200, 0xE, 0x80);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x40, 0x28, "_577Walk effect");
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
            0x40, 0x38, "_577DUALSHOCK Vibration");
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
            0x40, 0x48, "_577DUALSHOCK 2 Analog");
    if (game_work_state.pressure_mode != 0) {
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x40, 0x58, "_577            Sensitivity");
    } else {
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x40, 0x58, "_333            Sensitivity");
    }

    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x40, 0x68, "_577Ring Display");
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
            0x40, 0x78, "_577Status Gauge Visibility");
    UiOption_DrawChoice(0, 0x198, 0x28, game_work_state.walk_bob == 1 ? 0x80 : 0x30);
    UiOption_DrawChoice(1, 0x1F8, 0x28, game_work_state.walk_bob == 0 ? 0x80 : 0x30);
    UiOption_DrawChoice(0, 0x198, 0x38, game_work_state.rumble_enabled == 1 ? 0x80 : 0x30);
    UiOption_DrawChoice(1, 0x1F8, 0x38, game_work_state.rumble_enabled == 0 ? 0x80 : 0x30);
    UiOption_DrawChoice(0, 0x198, 0x48, game_work_state.pressure_mode == 1 ? 0x80 : 0x30);
    UiOption_DrawChoice(1, 0x1F8, 0x48, game_work_state.pressure_mode == 0 ? 0x80 : 0x30);
    if (game_work_state.ring_window_always == 0) {
        item_act_h_draw_text_fmt_b(0x198, 0x6C, "_777Not Always");
        item_act_h_draw_text_fmt_b(0x200, 0x6C, "_333Always");
    } else {
        item_act_h_draw_text_fmt_b(0x198, 0x6C, "_333Not Always");
        item_act_h_draw_text_fmt_b(0x200, 0x6C, "_777Always");
    }

    func_00167410(game_work_state.pressure_level, 0x194, 0x57,
            game_work_state.pressure_mode == 1 ? 0x80 : 0x30);
    sprintf(text, "%2d %c", game_work_state.gauge_fade, '%');
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x198, 0x78, text);
    if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
        if (ring_menu_work.equip_slots[0] == 0) {
            game_work_state.walk_bob = game_work_state.walk_bob == 0;
        }

        if (ring_menu_work.equip_slots[0] == 1) {
            game_work_state.rumble_enabled = game_work_state.rumble_enabled == 0;
        }

        if (ring_menu_work.equip_slots[0] == 2) {
            game_work_state.pressure_mode = game_work_state.pressure_mode == 0;
        }

        if (ring_menu_work.equip_slots[0] == 4) {
            game_work_state.ring_window_always = game_work_state.ring_window_always == 0;
        }
    } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
    } else {
        switch (func_001765B0(4)) {
        case 0x10:
            if (ring_menu_work.equip_slots[0] == 4 && game_work_state.pressure_mode == 0) {
                ring_menu_work.equip_slots[0] -= 2;
            } else {
                ring_menu_work.equip_slots[0] =
                        ring_menu_work.equip_slots[0] != 0 ? ring_menu_work.equip_slots[0] - 1 : 5;
            }

            item_act_a_set_cursor_target(0x1A, ring_menu_work.equip_slots[0] * 16 + 0x26, 4);
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            break;
        case 0x40:
            if (ring_menu_work.equip_slots[0] == 2 && game_work_state.pressure_mode == 0) {
                ring_menu_work.equip_slots[0] += 2;
            } else {
                ring_menu_work.equip_slots[0] =
                        ring_menu_work.equip_slots[0] != 5 ? ring_menu_work.equip_slots[0] + 1 : 0;
            }

            item_act_a_set_cursor_target(0x1A, ring_menu_work.equip_slots[0] * 16 + 0x26, 4);
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            break;
        case 0x20:
            if (ring_menu_work.equip_slots[0] == 3) {
                if (game_work_state.pressure_level != 15) {
                    game_work_state.pressure_level++;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            }

            if (ring_menu_work.equip_slots[0] == 5) {
                if (game_work_state.gauge_fade != 90) {
                    game_work_state.gauge_fade += 5;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            }

            break;
        case 0x80:
            if (ring_menu_work.equip_slots[0] == 3) {
                if (game_work_state.pressure_level != 0) {
                    game_work_state.pressure_level--;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            }

            if (ring_menu_work.equip_slots[0] == 5) {
                if (game_work_state.gauge_fade != 0) {
                    game_work_state.gauge_fade -= 5;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            }

            break;
        }
    }

    switch (ring_menu_work.equip_slots[0]) {
    case 0:
        if (game_work_state.walk_bob != 0) {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x30, 0xA0, "_883[ON]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Adds the up/down motion in walking.");
        } else {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[OFF]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Remains level to reduce motion sickness.");
        }

        break;
    case 1:
        if (game_work_state.rumble_enabled != 0) {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x30, 0xA0, "_883[ON]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Enables \"Vibration\" of DUALSHOCK.");
        } else {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[OFF]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Disables \"Vibration\" of DUALSHOCK.");
        }

        break;
    case 2:
        if (game_work_state.pressure_mode != 0) {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[ON] _477when using DUALSHOCK 2.");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Enables button analog.");
        } else {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[OFF] _477when using DUALSHOCK 2.");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Disables button analog.");
        }

        break;
    case 3:
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x30, 0xA0, "Adjusts level of button analog.");
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x2C, 0xAE, "_883\"MIN\" gives max. at min. pressure.");
        break;
    case 4:
        if (game_work_state.ring_window_always != 0) {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Always]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Always shows Ring window.");
        } else {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Not Always]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Shows Ring window when button is pressed.");
        }

        break;
    case 5:
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x30, 0xA0, "Sets visibility of gauges like \"HP\".");
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x30, 0xAE, "_883Greater the value, the less it's visibility.");
        break;
    }
}

void SoundMenu_Update(void) {
    s32 alpha;
    s32 fade;
    s32 i;
    s32 pos_y;
    s16 sel;

    alpha = ring_menu_work.frame_count % 32;
    fade = alpha < 16 ? alpha : 32 - alpha;
    alpha = fade * 4 + 0x60;
    func_00166CD0();
    func_001683B0(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0xEC, 0xA, "Sound Settings");
    ring_menu_work.step++;
    if (ring_menu_work.step < 16) {
        func_00167B20(0x280 - ring_menu_work.step * 0x26, 0x1A, 0x200, 0x60, 0x80);
        func_00167B20(ring_menu_work.step * 0x26 - 0x240, 0x9A, 0x200, 0xE, 0x80);

        return;
    }

    func_00167B20(0x20, 0x1A, 0x200, 0x60, 0x80);
    func_00167B20(0x20, 0x9A, 0x200, 0xE, 0x80);
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x40, 0x2C, "Output Settings");
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(0x40, 0x40, "BGM Volume");
    CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
            0x40, 0x54, "Sound-Effect Volume");
    if (game_work_state.sound_mono == 0) {
        func_00168E28(0x140, 0x2A, alpha, 0x30);
    }

    if (game_work_state.sound_mono == 1) {
        func_00168E28(0x140, 0x2A, 0x30, alpha);
    }

    pos_y = 0x40;
    for (i = 0; i < 2; i++) {
        func_0016D7A8(i, 0x140, pos_y, game_work_state.volume[i]);
        pos_y += 0x14;
    }

    if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000) &&
            ring_menu_work.equip_slots[0] == 0) {
        game_work_state.sound_mono = game_work_state.sound_mono == 0;
        if (game_work_state.sound_mono == 0) {
            SoundDriver_SetStereo();
        } else {
            SoundDriver_SetMono();
        }
    } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
        CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
        ring_clear_menu_selection();
        ring_menu_work.state = 1;
    } else {
        switch (func_001765B0(4)) {
        case 0x10:
            ring_menu_work.equip_slots[0] =
                    ring_menu_work.equip_slots[0] != 0 ? ring_menu_work.equip_slots[0] - 1 : 2;
            item_act_a_set_cursor_target(0x1A, ring_menu_work.equip_slots[0] * 0x14 + 0x2A, 4);
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            break;
        case 0x40:
            ring_menu_work.equip_slots[0] =
                    ring_menu_work.equip_slots[0] != 2 ? ring_menu_work.equip_slots[0] + 1 : 0;
            item_act_a_set_cursor_target(0x1A, ring_menu_work.equip_slots[0] * 0x14 + 0x2A, 4);
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
            break;
        case 0x20:
            sel = ring_menu_work.equip_slots[0];
            if (sel > 0) {
                if (game_work_state.volume[sel - 1] < 32) {
                    game_work_state.volume[sel - 1]++;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
                if (sel == 1) {
                    Sound_ApplyBgmVolume();
                }
            }

            break;
        case 0x80:
            sel = ring_menu_work.equip_slots[0];
            if (sel > 0) {
                if (game_work_state.volume[sel - 1] != 0) {
                    game_work_state.volume[sel - 1]--;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
                if (sel == 1) {
                    Sound_ApplyBgmVolume();
                }
            }

            break;
        }
    }

    switch (ring_menu_work.equip_slots[0]) {
    case 0:
        if (game_work_state.sound_mono == 0) {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Stereo]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Outputs BGM/effects in stereo.");
        } else {
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Mono]");
            CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                    0x30, 0xAE, "Outputs BGM/effects in mono.");
        }

        break;
    case 1:
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x30, 0xA0, "_883[BGM Volume]");
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x30, 0xAE, "Adjusts BGM volume.");
        break;
    case 2:
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x30, 0xA0, "_883[Sound-Effect Volume]");
        CALL_UNPROTOTYPED(s32, func_00177858, (s32, s32, const char *))(
                0x30, 0xAE, "Adjusts sound-effect volume.");
        break;
    }
}

void ControllerMenu_Update(void) {
    u8 config;
    s32 pulse;

    config = game_work_state.button_config;
    if (ring_menu_work.frame_count % 32 < 16) {
        pulse = ring_menu_work.frame_count % 32;
    } else {
        pulse = 32 - ring_menu_work.frame_count % 32;
    }

    pulse = pulse * 12 + 0x60;
    func_00166CD0();
    func_001683B0(0x88, 8, 0x80, 0x110, 1);
    func_00177858(0xB0, 0xA, "Controller Configuration");
    MenuBar_DrawStyled(0x58, 0x20, 0x80, 0x170, 2);
    func_00177858(0x11C, 0x22, button_config_names[config]);
    if (config != 0) {
        func_001689C0(0x40, 0x24, "l", 0, pulse);
    }

    if (config != 3) {
        func_001689C0(0x230, 0x24, "r", 0, pulse);
    }

    if (ring_menu_work.equip_slots[0] == 0) {
        ring_load_magic_desc(config);
        ring_menu_work.equip_slots[0] = 1;
    } else {
        func_0016E180(config);
        if ((pad_buttons_held & 0x20) && (pad_buttons_pressed & 0x20) && config != 3) {
            ring_menu_work.equip_slots[0] = 0;
            game_work_state.button_config++;
        } else if ((pad_buttons_held & 0x80) && (pad_buttons_pressed & 0x80) && config != 0) {
            ring_menu_work.equip_slots[0] = 0;
            game_work_state.button_config--;
        } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            item_act_g_play_cancel_sfx(2);
            ring_clear_menu_selection();
            CALL_UNPROTOTYPED(s32, game_loop_c_set_render_masks, (void))();
            ring_menu_work.state = 1;
        }
    }
}
