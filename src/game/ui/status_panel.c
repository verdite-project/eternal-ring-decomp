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
#include "sdk/stdlib.h"
#include "game/script.h"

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
    Texture_UploadUiPage(tex_offset + 0xB, 0, 0);
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 16) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
    /* written out: the do-while (0) of GS_WAIT_TRANSFER_IDLE moves the stores above */
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void SoundMenu_DrawOutputChoices(s32 pos_x, s32 pos_y, s32 stereo_alpha, s32 mono_alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;
    s32 alpha;
    s32 x;
    s32 label_width = 64;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    Texture_UploadUiPage(5, 0, 0);
    for (i = 0; i < 2; i++) {
        alpha = (i == 0) ? stereo_alpha : mono_alpha;
        rgba[3] = 0x80;
        tex_uv[0] = 0.0f;
        rgba[2] = alpha;
        rgba[1] = alpha;
        rgba[0] = alpha;
        tex_uv[1] = (i == 1) ? 0.0f : 0.5f;
        tex_uv[2] = 1.0f;
        tex_uv[3] = (i == 1) ? 0.499f : 0.999f;
        x = i * 96 + GS_SCREEN_ORIGIN_X;
        pos[0][0] = (pos_x + x) * 16;
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (pos_x + label_width + x) * 16;
        pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x4007880599306640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}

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
    UiPanel_DrawFrame(pos_x, pos_y, 296, 52, 0x80);
    UiBorder_DrawHLine(pos_x + 128, pos_y + 31, 228, 0x80);
    UiBorder_DrawHLine(pos_x + 128, pos_y + 56, 228, 0x80);
    Hud_DrawText(46, pos_y + 5, "Cain Morgan");
    MenuText_DrawString(260, pos_y + 9, "~LEVEL", 2, 0x100);
    sprintf(text, "~%2d", game_work_state.level);
    MenuText_DrawString(340, pos_y + 9, text, 0, 0x100);
    MenuText_DrawString(188, pos_y + 35, " H P", 2, 0x100);
    MenuText_DrawString(188, pos_y + 45, " M P", 3, 0x100);
    MenuText_DrawString(188, pos_y + 60, " EXP", 4, 0x100);
    MenuText_DrawString(188, pos_y + 70, "NEXT", 4, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_hp);
    MenuText_DrawString(276, pos_y + 35, text,
            (game_work_state.cur_hp < game_work_state.max_hp / 6) ? 5 : 1, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_hp);
    MenuText_DrawString(315, pos_y + 35, text, 1, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_mp);
    MenuText_DrawString(276, pos_y + 45, text,
            (game_work_state.cur_mp < game_work_state.max_mp / 6) ? 4 : 1, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_mp);
    MenuText_DrawString(315, pos_y + 45, text, 1, 0x100);
    sprintf(text, "~%7d", game_work_state.exp);
    MenuText_DrawString(276, pos_y + 60, text, 1, 0x100);
    if (game_work_state.level != 99) {
        sprintf(text, "~%7d", game_work_state.next_exp);
        MenuText_DrawString(276, pos_y + 70, text, 1, 0x100);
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
    Texture_UploadUiPage(8, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[1] = 0.001f;
    tex_uv[3] = 0.999f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 4) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 18) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 132) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 82) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x40078805DD30A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

s32 StatusPanel_PickStatColor(s32 value) {
    return (value > 0) ? 0 : ((value == 0) ? 1 : 2);
}

void StatusPanel_DrawAttributes(s32 pos_x, s32 pos_y) {
    char text[0x90];
    /* Retail copies the element labels even when it does not display them. */
    char elem_names[8][16] = {
        "_855Fire",
        "_763Earth",
        "_585Wind",
        "_478Water",
        "_882Light",
        "_527Dark",
        "_666Neutral",
        "",
    };
    s32 i;
    s32 k; /* The ring slot counter reuses the HP and MP color index. */
    s32 ring_id;
    s32 accessory_id;
    s32 ring_row_y;
    s32 element_row_y;
    s32 empty_row_y;

    (void)elem_names;
    UiPanel_DrawFrame(pos_x + 12, pos_y + 24, 0x220, 0xC, 0x80);
    UiPanel_DrawFrame(pos_x + 12, pos_y + 69, 0x220, 0x64, 0x80);
    UiBorder_DrawHLine(pos_x + 20, pos_y + 44, 0x210, 0x80);
    UiBorder_DrawHLine(pos_x + 20, pos_y + 82, 0x24E, 0x40);
    UiBorder_DrawHLine(pos_x + 20, pos_y + 92, 0x24E, 0x40);
    UiBorder_DrawHLine(pos_x + 20, pos_y + 102, 0x24E, 0x40);
    UiBorder_DrawHLine(pos_x + 20, pos_y + 186, 0x24E, 0x40);
    Hud_DrawText(pos_x + 32, pos_y + 30, "Cain Morgan");
    MenuText_DrawString(pos_x + 288, pos_y + 34, "LEVEL", 2, 0x100);
    sprintf(text, "~%7d", game_work_state.level);
    MenuText_DrawString(pos_x + 376, pos_y + 34, text, 0, 0x100);
    MenuText_DrawString(pos_x + 32, pos_y + 46, " H P", 2, 0x100);
    MenuText_DrawString(pos_x + 32, pos_y + 55, " M P", 3, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_hp);
    k = 1;
    if (game_work_state.cur_hp < game_work_state.max_hp / 6) {
        k = 5;
    }

    MenuText_DrawString(pos_x + 120, pos_y + 46, text, k, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_hp);
    MenuText_DrawString(pos_x + 159, pos_y + 46, text, 1, 0x100);
    sprintf(text, "~%3d", game_work_state.cur_mp);
    k = 1;
    if (game_work_state.cur_mp < game_work_state.max_mp / 6) {
        k = 4;
    }

    MenuText_DrawString(pos_x + 120, pos_y + 55, text, k, 0x100);
    sprintf(text, "~/%3d", game_work_state.max_mp);
    MenuText_DrawString(pos_x + 159, pos_y + 55, text, 1, 0x100);
    MenuText_DrawString(pos_x + 288, pos_y + 46, " EXP", 4, 0x100);
    MenuText_DrawString(pos_x + 288, pos_y + 55, "NEXT", 4, 0x100);
    sprintf(text, "~%7d", game_work_state.exp);
    MenuText_DrawString(pos_x + 376, pos_y + 46, text, 1, 0x100);
    if (game_work_state.level != 99) {
        sprintf(text, "~%7d", game_work_state.next_exp);
        MenuText_DrawString(pos_x + 376, pos_y + 55, text, 1, 0x100);
    }

    for (i = 0; i < 7; i++) {
        StatusPanel_DrawStatBadge(i, pos_x + (i * 56 + 224) + 28, pos_y + 73);
    }

    item_act_h_draw_text_fmt_b(pos_x + 64, pos_y + 83, "_488Basic Attrib.");
    for (i = 0; i < 7; i++) {
        sprintf(text, "~%3d", game_work_state.elem_levels[i]);
        MenuText_DrawString(pos_x + 224 + i * 56, pos_y + 83, text,
                StatusPanel_PickStatColor(game_work_state.elem_levels[i]), 0xF0);
    }

    accessory_id = player_render_work.accessory_id;
    if (accessory_id != 0) {
        item_act_h_draw_text_fmt_b(pos_x + 64, pos_y + 93, ring_info_table[accessory_id].name);
        func_0016ACF0(pos_x + 38, pos_y + 93, 3, 6, 0x80);
        for (i = 0; i < 7; i++) {
            sprintf(text, "~%3d", ring_info_table[accessory_id].elem_power[i]);
            MenuText_DrawString(pos_x + 224 + i * 56, pos_y + 93, text,
                    StatusPanel_PickStatColor(ring_info_table[accessory_id].elem_power[i]), 0xF0);
        }
    } else {
        item_act_h_draw_text_fmt_b(pos_x + 64, pos_y + 93, "NO EQUIP");
    }

    for (k = 0; k < 10; k++) {
        ring_id = game_work_state.equipped_rings[k];
        if (ring_id == 0) {
            empty_row_y = k * 8 + 103;
            item_act_h_draw_text_fmt_b(pos_x + 64, pos_y + empty_row_y, "NO EQUIP");
        } else {
            for (i = 0; i < 7; i++) {
                sprintf(text, "~%3d", spell_entry_table[ring_id].attack.elements.power[i]);
                element_row_y = k * 8 + 103;
                MenuText_DrawString(pos_x + 224 + i * 56, pos_y + element_row_y, text,
                        StatusPanel_PickStatColor(
                                spell_entry_table[ring_id].attack.elements.power[i]),
                        0xF0);
            }

            ring_row_y = k * 8 + 103;
            Hud_DrawSmallTextWithColor(
                    pos_x + 64, pos_y + ring_row_y, spell_entry_table[ring_id].name, 0x666);
            func_0016ACF0(pos_x + 38, pos_y + ring_row_y, 1, RingMenu_GetCategory(ring_id), 0x80);
        }
    }

    item_act_h_draw_text_fmt_b(pos_x + 64, pos_y + 188, "_885Overall Attrib.");
    for (i = 0; i < 7; i++) {
        sprintf(text, "~%3d", game_work_state.elem_power[i]);
        MenuText_DrawString(pos_x + 224 + i * 56, pos_y + 188, text,
                StatusPanel_PickStatColor(game_work_state.elem_power[i]), 0x100);
    }
}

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
    Texture_UploadUiPage(6, 0, 0);
    x_end = width + GS_SCREEN_ORIGIN_X;
    tex_uv[0] = 0.5f;
    tex_uv[2] = 0.6f;
    tex_uv[3] = 0.15f;
    tex_uv[1] = 0.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + x_end) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 1) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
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
    Texture_UploadUiPage(0x16, 0, 0);
    y_end = height + GS_SCREEN_ORIGIN_Y;
    tex_uv[0] = 0.08f;
    tex_uv[2] = 0.16f;
    tex_uv[3] = 0.999f;
    tex_uv[1] = 0.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 3) * 16;
    pos[1][1] = (pos_y + y_end) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x4007880555306640ULL, tex_uv, 0x302B4000, 1);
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
    UiPanel_DrawFrame(pos_x, pos_y, 0xA0, 0x34, 0x80);
    UiBorder_DrawHLine(pos_x + 6, pos_y + 31, 0xD8, 0x80);
    Hud_DrawText(title_mid_x - strlen(stage_names[current_stage_id]) * 6, pos_y + 18,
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
    Texture_UploadUiPage(0x18, 0, 0);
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
    Hud_DrawTexturedQuad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    /* the sprite turned to the hour, its corners rotated around the dial centre */
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.999f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.001f;
    Texture_UploadUiPage(0x19, 0, 0);
    coords[0][0] = (dial_x + corner_dx[0]) * 16;
    coords[0][1] = (dial_y + corner_dy[0]) * 16;
    coords[1][0] = (dial_x + corner_dx[1]) * 16;
    coords[1][1] = (dial_y + corner_dy[1]) * 16;
    coords[2][0] = (dial_x + corner_dx[2]) * 16;
    coords[2][1] = (dial_y + corner_dy[2]) * 16;
    coords[3][0] = (dial_x + corner_dx[3]) * 16;
    coords[3][1] = (dial_y + corner_dy[3]) * 16;
    Hud_DrawTexturedQuad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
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
    Texture_UploadUiPage(0x1A, 0, 0);
    coords[0][0] = (dial_x - 44) * 16;
    coords[0][1] = (dial_y + 22) * 16;
    coords[1][0] = (dial_x - 44) * 16;
    coords[1][1] = (dial_y - 22) * 16;
    coords[2][0] = (dial_x + 44) * 16;
    coords[2][1] = (dial_y + 22) * 16;
    coords[3][0] = (dial_x + 44) * 16;
    coords[3][1] = (dial_y - 22) * 16;
    Hud_DrawTexturedQuad(rgba, coords, 0x40078805DD30A640ULL, tex_uv, 0x200000);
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

    Texture_UploadUiPage(level + 0x1B, 0, 0);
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
    Hud_DrawShadedTexturedQuad(corner_rgba[0], corner_rgba[1], corner_rgba[2], corner_rgba[3],
            coords, 0x400788055D30A640ULL, tex_uv, 0x200000);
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

    UiPanel_DrawFrame(pos_x, pos_y, width, 60, 0x80);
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

        Texture_UploadUiPage(tex_offset + 0xB, 0, 0);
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
        Hud_DrawTexturedSprite(rgba, pos, 0x4007880511306640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        sprintf(text, "~%s", elem_names[i]);
        row = i * 11 + 8;
        row_y = pos_y + row;
        MenuText_DrawString(pos_x + 42, row_y, text, 0, 0x100);
        sprintf(text, "~%3d", game_work_state.elem_power[i]);
        MenuText_DrawString(pos_x + 124, row_y, text, 1, 0x100);
        if (preview == 1) {
            if (game_work_state.elem_power[i] < ring_menu_buffer->elem_power[i]) {
                MenuText_DrawString(pos_x + 171, row_y, "r", 0, 0x100);
                sprintf(text, "~%3d", ring_menu_buffer->elem_power[i]);
                MenuText_DrawString(pos_x + 192, row_y, text, 5, 0x100);
            }

            if (ring_menu_buffer->elem_power[i] < game_work_state.elem_power[i]) {
                MenuText_DrawString(pos_x + 171, row_y, "r", 0, 0x100);
                sprintf(text, "~%3d", ring_menu_buffer->elem_power[i]);
                MenuText_DrawString(pos_x + 192, row_y, text, 6, 0x100);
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
    Texture_UploadUiPage(image + 0x21, 0, 0);
    tex_uv[0] = u;
    tex_uv[1] = 0.001f;
    tex_uv[2] = u + 0.0938f;
    tex_uv[3] = 0.75f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 25) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x4007880561312640ULL, tex_uv, 0x302B4000, 1);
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
    Texture_UploadUiPage(image + 0x21, 0, 0);
    tex_uv[0] = u;
    tex_uv[1] = 0.0f;
    tex_uv[2] = u + 0.096f;
    tex_uv[3] = 0.78f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 16) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 8) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x4007880561312640ULL, tex_uv, 0x306B4000, 1);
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
    Texture_UploadUiPage(0x34, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = (lower_half != 0) ? 0.5f : 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = (lower_half != 0) ? 0.999f : 0.499f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y - 4) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 64) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    Hud_DrawTexturedSprite(rgba, pos, 0x400788059930A640ULL, tex_uv, 0x302B4000, 1);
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
    Texture_UploadUiPage(0x31, 0, 0);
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
    Hud_DrawTexturedQuad(rgba, quad, 0x4007880555306640ULL, tex_uv, 0x200000);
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
    Texture_UploadUiPage(0x33, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.5f;
    bar[0][0] = (pos_x + GS_SCREEN_ORIGIN_X - 16) * 16;
    bar[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 28) * 16;
    bar[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 60) * 16;
    bar[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 44) * 16;
    Hud_DrawTexturedSprite(rgba, bar, 0x4007880599306640ULL, tex_uv, 0x306B4000, 1);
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
    Texture_UploadUiPage(0x29, 0, 0);
    tex_uv[2] = u_base + 0.1874f;
    tex_uv[3] = v_base + 0.1874f;
    coords[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    coords[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    coords[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 24) * 16;
    coords[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 12) * 16;
    tex_uv[0] = u_base;
    tex_uv[1] = v_base;
    Hud_DrawTexturedSprite(color, coords, 0x40078805DD312640ULL, tex_uv, 0x302B4000, 1);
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
            MenuBar_DrawShaded(interp.cur_x, interp.cur_y, 0x30, menu->width, style);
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
            MenuBar_DrawShaded(interp.cur_x, interp.cur_y, 0x30, menu->width, style);
            sprintf(text, "_333%s", menu->labels[i]);
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    interp.cur_x + 0x1C, interp.cur_y + 2, text);
            menu->cur_x[i] = interp.cur_x;
            menu->cur_y[i] = interp.cur_y;
        } else {
            menu->cur_x[i] = (i == menu->selected)                ? menu->pos_x
                             : (menu->cur_x[i] < menu->pos_x + 8) ? menu->cur_x[i] + 1
                                                                  : menu->cur_x[i];
            menu->cur_y[i] = menu->pos_y + i * 16;
            shade = (i == menu->selected) ? alpha : 0x30;
            MenuBar_DrawShaded(menu->cur_x[i], menu->cur_y[i], shade, menu->width, style);
            if (shade == alpha) {
                sprintf(text, "%s", menu->labels[i]);
            } else {
                sprintf(text, "_333%s", menu->labels[i]);
            }

            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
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
        Texture_UploadUiPage(23, 0, 0);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        pos[0][0] = (448 + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = (204 + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (512 + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = (212 + GS_SCREEN_ORIGIN_Y) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x400788051930A640ULL, tex_uv, 0x302B4000, 1);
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
        UiPanel_DrawFrame(80, 40, 416, 112, ring_menu_work.explain.half.timer * 16 + 1000);
        if (ring_menu_work.explain.half.timer == 8) {
            Hud_DrawText(96, 46, "_485\301\340\272\356\300\342\314\300");
            Hud_DrawText(96, 64, "_774\241\312\245\271\245\306\241\274\245\277\245\271\241\313");
            text = "\300\342\314\300\244\267\244\336\244\271\300\342\314\300\244\267\244\336\244\271\300\342\314\300\244\267\244\336\244\271\244\263\244\263\244\307";
            Hud_DrawText(96, 88, text);
            Hud_DrawText(96, 100, text);
            Hud_DrawText(96, 112, text);
            Hud_DrawText(96, 124, text);
            Hud_DrawText(96, 136, text);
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

    UiPanel_DrawFrame(pos_x, pos_y, 264, 8, 0x80);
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
        Hud_DrawTexturedSprite(rgba, coords, 0x4007880598006640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }

    switch (category) {
    case 0:
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 6, item_info_table[item_id].name, 0x774);
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 18, item_info_table[item_id].desc, 0x555);
        break;
    case 1:
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 6, spell_entry_table[item_id].name, 0x774);
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 18, spell_entry_table[item_id].desc, 0x555);
        break;
    case 2:
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 6, magic_info_table[item_id].name, 0x774);
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 18, magic_info_table[item_id].desc, 0x555);
        break;
    case 3:
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 6, ring_info_table[item_id].name, 0x774);
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 18, ring_info_table[item_id].desc, 0x555);
        break;
    }
}

void StatusPanel_DrawEntryDetails(s32 kind, s32 id, s32 pos_x, s32 pos_y, s32 mode) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    char text[0x50];
    char digits[16][4] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " " };
    s32 tex_id; /* The callers supply only kinds zero through three. */
    s32 cost;
    s32 tens;
    s32 text_x;

    if (mode == 1) {
        UiPanel_DrawFrame(pos_x, pos_y, 192, 48, 0x80);
    }

    if (id == 0) {
        return;
    }

    if (kind == 0) {
        tex_id = id + 1100;
    }

    if (kind == 1) {
        tex_id = id + 100;
    }

    if (kind == 2) {
        tex_id = id + 1000;
    }

    if (kind == 3) {
        tex_id = id + 900;
    }

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    if (kind == 1 && id == 127) {
        tex_id = 100;
    }

    if (item_act_g_poll_cd_read() == tex_id) {
        GsState_SetAlpha(0, 1, 0, 1, 0, 1);
        pos[0][3] = 0;
        pos[0][2] = 0;
        pos[1][3] = 0;
        pos[1][2] = 0;
        rgba[2] = 0x80;
        rgba[1] = 0x80;
        rgba[0] = 0x80;
        rgba[3] = 0x80;
        ring_upload_64x64_texture(0, ring_menu_buffer->desc_buf);
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
        pos[0][0] = (pos_x + 8 + GS_SCREEN_ORIGIN_X) * 16;
        pos[0][1] = (pos_y + 4 + GS_SCREEN_ORIGIN_Y) * 16;
        pos[1][0] = (pos_x + 72 + GS_SCREEN_ORIGIN_X) * 16;
        pos[1][1] = (pos_y + 36 + GS_SCREEN_ORIGIN_Y) * 16;
        Hud_DrawTexturedSprite(rgba, pos, 0x4007880598006640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }

    switch (kind) {
    case 0:
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 16, item_info_table[id].name, 0x774);
        Hud_DrawSmallTextWithColor(pos_x + 11, pos_y + 40, item_info_table[id].desc, 0x555);
        break;
    case 1:
        text_x = pos_x + 80;
        Hud_DrawSmallTextWithColor(text_x, pos_y + 16, spell_entry_table[id].name, 0x774);
        /* The spell description call uses the implicit integer return in retail. */
        CALL_UNPROTOTYPED(s32, Hud_DrawSmallTextWithColor, (s32, s32, const char *, s32))(
                pos_x + 11, pos_y + 40, spell_entry_table[id].desc, 0x555);
        if (mode != 0xFF) {
            cost = spell_entry_table[id].mp_cost;
            if (cost < 100) {
                tens = cost / 10;
                /* Reuse the dispatch index for the ones digit. */
                kind = cost % 10;
                if (tens == 0) {
                    tens = 10;
                }

                if (spell_entry_table[id].unk_06 != 0) {
                    break;
                }

                sprintf(text, "_665MP Used: %s%s", digits[tens], digits[kind]);
                item_act_h_draw_text_fmt_b(text_x, pos_y + 64, text);
            } else {
                sprintf(text, "_665MP Used: --");
                item_act_h_draw_text_fmt_b(text_x, pos_y + 64, text);
            }
        }

        break;
    case 2:
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 16, magic_info_table[id].name, 0x774);
        kind = (s8)magic_info_table[id].level;
        if (kind < 0) {
            kind = 0;
        }

        sprintf(text, "_665Level: %s", digits[kind]);
        item_act_h_draw_text_fmt_b(pos_x + 80, pos_y + 64, text);
        break;
    case 3:
        Hud_DrawSmallTextWithColor(pos_x + 80, pos_y + 16, ring_info_table[id].name, 0x774);
        Hud_DrawSmallTextWithColor(pos_x + 11, pos_y + 40, ring_info_table[id].desc, 0x555);
        break;
    }
}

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
    Texture_UploadUiPage(0x13, 0, 0);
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

    Hud_DrawTexturedSprite(rgba, coords, 0x4007880559306640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void func_0016C9A0(void) {
    s32 i;

    shop_gems_needed = 0;
    for (i = 0; i < ring_menu_buffer->name_list.item_count; i++) {
        shop_gems_needed += ring_menu_buffer->name_list.item_kinds[i] *
                            ring_menu_buffer->name_list.chosen_counts[i];
    }
}

void func_0016C9F0(void) {
    s32 i;

    shop_gems_selected = 0;
    for (i = 0; i < ring_menu_buffer->name_list.item_count; i++) {
        shop_gems_selected += ring_menu_buffer->name_list.chosen_counts[i];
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

s32 RingMenu_UpdateItemList(RingMenuList *list) {
    /* The formatted amounts and the item name share this buffer. */
    char text[112];
    s32 result;
    s32 top;
    s32 equipped;
    s32 flags;
    s32 level_y;
    s32 level_x;
    s32 number_offset;
    s32 i;
    s32 row;
    s32 text_x;
    s32 j;

    /* Confirmation, cancellation and decrements use the implicit integer result for sound. */
    if (list->state == 3) {
        return list->result;
    }

    if (list->state == 0) {
        list->step++;
        UiPanel_DrawFrame(
                list->pos_x, list->pos_y, list->width, list->height * list->step / 8, 0x80);
        if (list->step >= 8) {
            list->state = 1;
        }

        return 0;
    }

    if (list->state == 2) {
        list->step--;
        UiPanel_DrawFrame(
                list->pos_x, list->pos_y, list->width, list->height * list->step / 8, 0x80);
        if (list->step == 0) {
            list->state = 3;
            if (list->result == 0) {
                list->result = -1;
            }
        }

        return 0;
    }

    UiPanel_DrawFrame(list->pos_x, list->pos_y, list->width, list->height, 0x80);
    if (!(list->flags & 0x100)) {
        top = 9;
        if (list->flags & 0x200) {
            top = 20;
        }
    } else {
        top = 20;
    }

    if (list->flags & 0x100) {
        func_0016C9A0();
        item_act_h_draw_text_fmt_b(336, list->pos_y + 6, "_777  Gems Needed        QTY_666(Owned)");
    }

    if (list->flags & 0x200) {
        func_0016C9F0();
        item_act_h_draw_text_fmt_b(336, list->pos_y + 6, "_777      Level          QTY_666(Owned)");
    }

    j = list->selected - list->scroll;
    if (list->item_count != 0) {
        Hud_DrawSolidRectangle(
                list->pos_x + 8, list->pos_y + top + j * 14, list->width + 48, 12, 0x202080, 0x68);
    }

    result = 0;
    j = list->pos_x + (list->width + 64) / 2 - 16;
    if (list->scroll != 0) {
        func_0016C760(j, list->pos_y - 8, 0);
    }

    if (list->scroll + list->page_rows <= list->item_count - 1) {
        func_0016C760(j, list->pos_y + list->height + 28, 1);
    }

    for (i = list->scroll, row = 0; i < list->scroll + list->page_rows; row++, i++) {
        flags = list->flags;
        text_x = (flags & 4) ? 56 : 16;
        if (list->item_count - 1 < i) {
            break;
        }

        number_offset = row * 14 + 2;
        if (flags & 4) {
            j = (i == list->selected) ? 0x80 : 0x30;
            if (flags & 0x100) {
                func_0016AB80(list->pos_x + 16, list->pos_y + top + row * 14,
                        list->entry_types[i] * 3, list->categories[i], j);
            } else {
                func_0016AB80(list->pos_x + 16, list->pos_y + top + row * 14, list->icon_id,
                        list->magic_ids[i], j);
            }
        }

        if (i == 0 && (list->flags & 1)) {
            Hud_DrawText(
                    list->pos_x + text_x, list->pos_y + top + row * 14, "_347-- Unequipped --");
        } else if (list->flags & 0x100) {
            s32 gems = shop_gems_owned - shop_gems_needed;

            sprintf(text, "~   %3d     %3d (%3d)", list->item_kinds[i], list->chosen_counts[i],
                    list->icon_ids[i]);
            j = i != list->selected;
            MenuText_DrawString(list->pos_x + text_x + 240, list->pos_y + top + number_offset, text,
                    (gems < list->item_kinds[i]) ? 2 : j, 0x100);
            if (gems < list->item_kinds[i]) {
                sprintf(text + 16, "_448%s", list->names[i]);
            } else {
                sprintf(text + 16, "%s", list->names[i]);
            }

            item_act_h_draw_text_fmt_a(
                    list->pos_x + text_x, list->pos_y + top + row * 14, text + 16);
        } else if (list->flags & 0x200) {
            sprintf(text, "~   %3d     %3d (%3d)", list->item_kinds[i], list->chosen_counts[i],
                    list->icon_ids[i]);
            j = i != list->selected;
            MenuText_DrawString(
                    list->pos_x + text_x + 240, list->pos_y + top + number_offset, text, j, 0x100);
            item_act_h_draw_text_fmt_a(
                    list->pos_x + text_x, list->pos_y + top + row * 14, list->names[i]);
        } else {
            item_act_h_draw_text_fmt_a(
                    list->pos_x + text_x, list->pos_y + top + row * 14, list->names[i]);
            sprintf(text, "~%3d", list->icon_ids[i]);
            j = i != list->selected;
            MenuText_DrawString(list->pos_x + text_x + list->width - 48,
                    list->pos_y + top + number_offset, text, j, 0x100);
            if (list->flags & 0x400) {
                sprintf(text, "_773(%s)",
                        magic_level_labels[magic_info_table[list->categories[i]].level]);
                level_x = list->pos_x + text_x + 200;
                level_y = list->pos_y + 2;
                item_act_h_draw_text_fmt_b(level_x, level_y + (top + row * 14), text);
            }
        }
    }

    if (list->item_count == 0) {
        s32 start_x = list->pos_x - 30;

        Hud_DrawText(start_x + (list->width + 64) / 2, list->pos_y + top + list->page_rows / 2 * 14,
                "_733Empty");
    }

    if (!(list->flags & 0x10)) {
        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000) &&
                list->item_count != 0) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
            if (list->flags & 8) {
                result = 4;
            } else {
                list->result = 2;
                list->state = 2;
                list->step = 8;
            }
        } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
            list->result = 9;
            list->state = 2;
            list->step = 8;

            return 0;
        } else if ((pad_buttons_held & 0x1000) && (pad_buttons_pressed & 0x1000) &&
                   list->item_count != 0) {
            result = 5;
            if (!(list->flags & 0x40)) {
                result = 0;
            }
        } else if ((pad_buttons_held & 1) && (pad_buttons_pressed & 1)) {
            if (list->item_count != 0) {
                result = 6;
                if (!(list->flags & 0x80)) {
                    result = 0;
                }
            }
        } else if (list->item_count != 0) {
            switch (func_001765B0(4)) {
            case 0x10:
                if (list->selected == 0) {
                    list->selected = list->item_count - 1;
                } else {
                    list->selected--;
                }

                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                break;
            case 0x40:
                list->selected = list->selected != list->item_count - 1 ? list->selected + 1 : 0;
                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                break;
            case 0x20:
                if (list->flags & 0x100) {
                    item_act_g_play_cancel_sfx(3);
                    if (list->item_kinds[list->selected] <= shop_gems_owned - shop_gems_needed) {
                        if (list->chosen_counts[list->selected] < 99 &&
                                list->icon_ids[list->selected] +
                                                list->chosen_counts[list->selected] <
                                        99) {
                            list->chosen_counts[list->selected]++;
                            func_0016C9A0();
                        }
                    }
                }

                if (list->flags & 0x200) {
                    item_act_g_play_cancel_sfx(3);
                    if (list->chosen_counts[list->selected] < list->icon_ids[list->selected] &&
                            shop_gems_selected < shop_gems_needed) {
                        list->chosen_counts[list->selected]++;
                        func_0016C9F0();
                    }
                }

                break;
            case 0x80:
                if (list->flags & 0x100) {
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (list->chosen_counts[list->selected] != 0) {
                        list->chosen_counts[list->selected]--;
                        func_0016C9A0();
                    }
                }

                if (list->flags & 0x200) {
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (list->chosen_counts[list->selected] != 0) {
                        list->chosen_counts[list->selected]--;
                        func_0016C9F0();
                    }
                }

                break;
            }
        }
    }

    j = list->selected - list->scroll;
    if (j == 0) {
        if (list->scroll > 0) {
            list->scroll--;
        }
    } else if (j == list->page_rows - 1) {
        if (list->item_count - 1 >= list->selected + 1) {
            list->scroll++;
        }
    } else if (list->selected == 0) {
        list->scroll = 0;
    } else if (list->selected == list->item_count - 1) {
        list->scroll = list->selected - (list->page_rows - 1);
        if (list->scroll < 0) {
            list->scroll = 0;
        }
    }

    if (list->selected != list->prev_selected) {
        j = list->selected - list->scroll;
        if (list->item_count != 0) {
            item_act_a_set_cursor_target(list->pos_x - 16, list->pos_y + 8 + j * 14,
                    (list->prev_selected == 999) ? 16 : 4);
        }

        result = 1;
    }

    list->prev_selected = list->selected;
    if (list->flags & 2) {
        s16 *bonus;

        for (i = 0; i < 8; i++) {
            ring_menu_buffer->elem_power[i] = game_work_state.elem_levels[i];
        }

        for (i = 0; i < 10; i++) {
            if ((list->flags & 0x20) ||
                    i != ring_menu_work.equip_slots[1] + ring_menu_work.equip_menu_sel * 5) {
                equipped = game_work_state.equipped_rings[i];
                if (equipped != 0) {
                    Ring_GetElemBonus(equipped, ring_menu_buffer->preview.elem_bonus);
                    for (j = 0; j < 8; j++) {
                        ring_menu_buffer->elem_power[j] += ring_menu_buffer->preview.elem_bonus[j];
                    }
                }
            }
        }

        equipped = player_render_work.accessory_id;
        if (equipped > 0 && !(list->flags & 0x20)) {
            Accessory_GetElemBonus(equipped, ring_menu_buffer->preview.elem_bonus);
            for (j = 0; j < 8; j++) {
                ring_menu_buffer->elem_power[j] += ring_menu_buffer->preview.elem_bonus[j];
            }
        }

        bonus = ring_menu_buffer->preview.elem_bonus;
        for (i = 7; i >= 0; i--) {
            bonus[i] = 0;
        }

        /* Retail reads the entry before checking for row zero (unequip). */
        j = (s8)ring_menu_list_entries[list->selected - 1].slot_id;
        if (list->flags & 0x20) {
            if (list->selected > 0) {
                Accessory_GetElemBonus(j, ring_menu_buffer->preview.elem_bonus);
            }
        } else if (list->selected > 0) {
            Ring_GetElemBonus(j, ring_menu_buffer->preview.elem_bonus);
        }

        for (j = 0; j < 8; j++) {
            ring_menu_buffer->elem_power[j] += ring_menu_buffer->preview.elem_bonus[j];
        }
    }

    return result;
}

void SoundMenu_DrawVolumeBar(s32 frame, s32 pos_x, s32 pos_y, s32 value) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 fill_u;
    s32 fill_width;

    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    fill_u = (f32)value * 0.999f * 0.03125f;
    fill_width = value * 208 / 32;
    coords[0][3] = 0;
    coords[0][2] = 0;
    coords[1][3] = 0;
    coords[1][2] = 0;
    Texture_UploadUiPage(0x26, 0, 0);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = fill_u;
    tex_uv[3] = 0.999f;
    coords[0][0] = pos_x + GS_SCREEN_ORIGIN_X + 48;
    coords[0][1] = pos_y + GS_SCREEN_ORIGIN_Y + 5;
    coords[1][0] = pos_x + GS_SCREEN_ORIGIN_X + 48 + fill_width;
    coords[1][1] = pos_y + GS_SCREEN_ORIGIN_Y + 11;
    coords[0][0] *= 16;
    coords[0][1] *= 16;
    coords[1][0] *= 16;
    coords[1][1] *= 16;
    Hud_DrawTexturedSprite(rgba, coords, 0x4007880521306640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    Texture_UploadUiPage(0x25, 0, 0);
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    rgba[3] = 0x80;
    if (frame == 0) {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.001f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.499f;
    }

    if (frame == 1) {
        tex_uv[0] = 0.001f;
        tex_uv[1] = 0.501f;
        tex_uv[2] = 0.999f;
        tex_uv[3] = 0.999f;
    }

    coords[0][0] = pos_x + GS_SCREEN_ORIGIN_X;
    coords[0][1] = pos_y + GS_SCREEN_ORIGIN_Y;
    coords[1][0] = pos_x + GS_SCREEN_ORIGIN_X + 256;
    coords[1][1] = pos_y + GS_SCREEN_ORIGIN_Y + 16;
    coords[0][0] *= 16;
    coords[0][1] *= 16;
    coords[1][0] *= 16;
    coords[1][1] *= 16;
    Hud_DrawTexturedSprite(rgba, coords, 0x40078805A1306640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

void RingMenu_DrawRingDetails(s32 ring_id, s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    char text[0x100];
    char digits[16][4] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", " " };
    s32 i;
    s32 tens;
    s32 tier;
    s32 badge_x;
    s32 disc_ring_id;

    UiPanel_DrawFrame(pos_x + 16, pos_y + 28, 544, 142, 0x80);
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    disc_ring_id = ring_id == 127 ? 0 : ring_id;
    if (item_act_g_poll_cd_read() == disc_ring_id + 300) {
        for (i = 0; i < 4; i++) {
            ring_upload_256x64_texture(0, item_tex_state->magic_tex_buf + (i << 16));
            rgba[2] = 0x80;
            rgba[1] = 0x80;
            rgba[0] = 0x80;
            rgba[3] = 0x80;
            tex_uv[0] = 0.001f;
            tex_uv[1] = 0.001f;
            tex_uv[2] = 0.999f;
            tex_uv[3] = 0.999f;
            pos[0][0] = pos_x + 28 + GS_SCREEN_ORIGIN_X;
            pos[0][1] = pos_y + 36 + i * 32 + GS_SCREEN_ORIGIN_Y;
            pos[1][0] = pos_x + 284 + GS_SCREEN_ORIGIN_X;
            pos[1][1] = pos_y + 68 + i * 32 + GS_SCREEN_ORIGIN_Y;
            pos[0][0] *= 16;
            pos[0][1] *= 16;
            pos[1][0] *= 16;
            pos[1][1] *= 16;
            Hud_DrawTexturedSprite(rgba, pos, 0x40078805A0012640ULL, tex_uv, 0x302B4000, 1);
            GS_WAIT_TRANSFER_IDLE();
        }
    }

    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 40, "Name: ");
    item_act_h_draw_text_fmt_a(pos_x + 384, pos_y + 38, spell_entry_table[ring_id].name);
    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 58, "Type: ");
    tier = item_act_a_get_item_tier(ring_id);
    /* The type label call uses the implicit integer return in retail. */
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
            pos_x + 384, pos_y + 56, ring_type_names[tier]);
    if (spell_entry_table[ring_id].unk_06 == 0) {
        item_act_h_draw_text_fmt_b(pos_x + 400, pos_y + 68, "_377(MP used:  )");
        tens = spell_entry_table[ring_id].mp_cost / 10;
        if (tens == 0) {
            tens = 10;
        }

        sprintf(text, "_477%s", digits[tens]);
        item_act_h_draw_text_fmt_b(pos_x + 472, pos_y + 68, text);
        sprintf(text, "_477%s", digits[spell_entry_table[ring_id].mp_cost % 10]);
        item_act_h_draw_text_fmt_b(pos_x + 480, pos_y + 68, text);
    }

    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 84, "Main");
    item_act_h_draw_text_fmt_b(pos_x + 296, pos_y + 92, "Attrib.:");
    item_act_a_draw_category_icon(RingMenu_GetCategory(ring_id), pos_x + 384, pos_y + 85);
    item_act_h_draw_text_fmt_b(pos_x + 288, pos_y + 106, "Attrib.");
    item_act_h_draw_text_fmt_b(pos_x + 312, pos_y + 114, "Value:");
    for (i = 0; i < 4; i++) {
        badge_x = pos_x + 384 + i * 58;
        StatusPanel_DrawStatBadge(i, badge_x, pos_y + 106);
        sprintf(text, "~%3d", spell_entry_table[ring_id].attack.elements.power[i]);
        MenuText_DrawString(badge_x + 12, pos_y + 105, text, i + 8, 0x100);
    }

    for (i = 0; i < 3; i++) {
        badge_x = pos_x + 384 + i * 58;
        StatusPanel_DrawStatBadge(i + 4, badge_x, pos_y + 116);
        sprintf(text, "~%3d", spell_entry_table[ring_id].attack.elements.power[i + 4]);
        MenuText_DrawString(badge_x + 12, pos_y + 115, text, i + 12, 0x100);
    }

    sprintf(text, "_445%s", spell_entry_table[ring_id].desc);
    item_act_h_draw_text_fmt_a(pos_x + 112, pos_y + 167, text);
    effect_emit_a_draw_element_icon(0, 532, 180, 0x80, 0x80);
    item_act_h_draw_text_fmt_b(564, 183, "_777Back");
}

void StatusPanel_DrawElementRow(s32 pos_x, s32 pos_y, s16 *elem_power) {
    /* Retail copies the element labels even when it does not display them. */
    char elem_names[8][16] = {
        "_855Fire",
        "_763Earth",
        "_585Wind",
        "_478Water",
        "_882Light",
        "_527Dark",
        "_666Neutral",
        "",
    };
    char text[0x20];
    s32 i;
    s32 x;
    s32 color;

    (void)elem_names;
    for (i = 0; i < 7; i++) {
        x = pos_x + i * 56 + 48;
        StatusPanel_DrawStatBadge(i, x, pos_y + 6);
        sprintf(text, "~%3d", elem_power[i]);
        color = StatusPanel_PickStatColor(elem_power[i]);
        MenuText_DrawString(x - 28, pos_y + 16, text, color, 0xF0);
    }
}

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
        Hud_DrawTexturedSprite(rgba, coords, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }

        Texture_UploadStagePage(page, 1);
        coords[0][0] = (GS_SCREEN_ORIGIN_X + 320) * 16;
        coords[0][1] = (GS_SCREEN_ORIGIN_Y + 64) * 16;
        coords[1][0] = (GS_SCREEN_ORIGIN_X + 576) * 16;
        coords[1][1] = (GS_SCREEN_ORIGIN_Y + 192) * 16;
        Hud_DrawTexturedSprite(rgba, coords, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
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

    item_tex_state->gem_cursor = 0;
    item_tex_state->timer = 0;
    slot_ptr = forge_orb_slots;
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
        forge_orb_slots[i] = &forge_orb_storage[i];
    }

    item_tex_state->state = 0;
    item_tex_state->icon_tex_buf = icon_tex_buf;
    item_tex_state->fade_timer = 0;
    item_tex_state->frame_count = 0;
    item_tex_state->gem_cursor = 0;
    item_tex_state->upload_active = 0;
    item_tex_state->backdrop_alpha = 0;
    for (i = 0; i < 6; i++) {
        slot = forge_orb_slots[i];
        slot->unk_30 = 0;
        slot->magic_id = 0;
    }

    item_act_c_clear_ring_slots();
    item_act_d_reset_menu_slots();
    shop_gems_owned = 0;
    for (i = 0; i < 64; i++) {
        shop_gems_owned += magic_level_table[i];
    }

    ring_menu_buffer = buffer;
    bytes = buffer;
    for (i = 0; (u32)i < sizeof(RingMenuBuffer); i++) {
        *bytes++ = 0;
    }

    ring_menu_list_entries = &ring_menu_buffer->preview.list.rows[1];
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
        RingMenu_UpdateTrioForge();
        break;
    case 2:
        RingMenu_UpdatePoolForge();
        break;
    case 10:
        func_0016FB60();
        break;
    case 11:
        func_00170AC0();
        break;
    case 3:
        RingMenu_UpdateCollection();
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
        MenuBar_DrawShaded(pos_x + 32, pos_y, 0x80, effect_config_menus[20].width, 0);
        Hud_DrawText(
                pos_x + 60, pos_y + 2, effect_config_menus[20].labels[item_tex_state->vars[2]]);
        if (++item_tex_state->vars[3] >= 9) {
            item_tex_state->state = item_tex_state->vars[2] + 1;
            if (item_tex_state->state == 4) {
                item_tex_state->state = 999;
            }

            if (item_tex_state->state == 3) {
                for (i = 3; i >= 0; i--) {
                    ring_owned_bits[i] = 0;
                }

                for (i = 0; i < 128; i++) {
                    if (ring_owned_counts[i] != 0) {
                        ring_owned_bits[i / 32] |= 1U << (i % 32);
                    }
                }
            }

            item_act_c_clear_ring_slots();
            item_act_d_reset_menu_slots();
        }
    }
}

void RingMenu_UpdateTrioForge(void) {
    s32 pos_x[6] = { 48, 16, 48, 352, 384, 352 };
    s32 pos_y[6] = { 76, 110, 144, 76, 110, 144 };
    s32 gem_counts[2];
    char level_text[32];
    s32 pulse;
    s32 phase;
    ItemTexState *menu;
    s32 i;
    s32 result;
    s32 upload_index;
    s32 selected_slot;
    s32 level_color;
    s32 x;
    s32 magic_id;
    s32 value;

    rand();
    if (ring_menu_work.frame_count % 32 < 16) {
        pulse = ring_menu_work.frame_count % 32;
    } else {
        pulse = 32 - (ring_menu_work.frame_count % 32);
    }

    pulse = pulse * 3 + 120;
    MenuBar_DrawShaded(200, 10, 0x80, effect_config_menus[20].width, 0);
    Hud_DrawText(228, 12, effect_config_menus[20].labels[0]);
    UiPanel_DrawFrame(128, 184, 320, 0, 0x50);
    if (item_tex_state->vars[0] == FORGE_BEGIN) {
        item_act_d_draw_page_tabs(0, 0);
        if (item_tex_state->vars[1] == 0) {
            RingMenu_BuildCategoryList(0, 0);
            ring_menu_buffer->name_list.flags = 4;
            ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
            ring_menu_buffer->name_list.prev_selected = 999;
            ring_menu_buffer->name_list.pos_x = 144;
            ring_menu_buffer->name_list.pos_y = 32;
            ring_menu_buffer->name_list.width = 288;
            ring_menu_buffer->name_list.height = 112;
            ring_menu_buffer->name_list.page_rows = 9;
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
            item_tex_state->vars[1]++;
        }

        result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
        if (result == 2) {
            value = (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id;
            item_tex_state->upload_active = 1;
            item_tex_state->timer = value;
            upload_index = (value != 0x7F) ? value : 0;
            ring_upload_64x64_texture(0x2740, item_tex_state->icon_tex_buf + upload_index * 0x4000);
            item_tex_state->vars[0] = FORGE_OPEN_SLOTS;
            item_tex_state->vars[1] = 0;
        } else if (result == 9) {
            item_tex_state->state = 0;
            item_act_c_clear_ring_slots();
        }
    } else if (item_tex_state->vars[0] == FORGE_OPEN_SLOTS) {
        for (i = 0; i < 6; i++) {
            MenuBar_DrawStyled((pos_x[i] - 240) * item_tex_state->vars[1] / 16 + 240,
                    (pos_y[i] - 96) * item_tex_state->vars[1] / 16 + 96,
                    item_tex_state->vars[1] * 2, 0x60, i / 3);
        }

        item_tex_state->vars[1]++;
        if (item_tex_state->vars[1] >= 17) {
            item_tex_state->vars[1] = 0;
            item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
        }
    } else if (item_tex_state->vars[0] == FORGE_CLOSE_SLOTS) {
        for (i = 0; i < 6; i++) {
            if (i < 3) {
                x = pos_x[i] - item_tex_state->vars[1] * 16;
            } else {
                x = pos_x[i] + item_tex_state->vars[1] * 16;
            }

            MenuBar_DrawStyled(x, pos_y[i], 0x20, 0x60, i / 3);
        }

        item_tex_state->vars[1]++;
        if (item_tex_state->vars[1] >= 17) {
            item_tex_state->vars[0] = FORGE_BEGIN;
            item_tex_state->vars[1] = 0;
        }
    } else {
        gem_counts[0] = gem_counts[1] = 0;
        for (i = 0; i < 6; i++) {
            s32 state = item_tex_state->vars[0];
            s32 cursor = item_tex_state->gem_cursor;

            value = state != FORGE_CONFIRM_COMBINE ? pulse : 0x60;
            result = 0x20;
            if (cursor == i) {
                result = (state != FORGE_CONFIRM_CANCEL) ? value : 0x20;
            }

            value = 0x444;
            if (cursor == i) {
                value = (state != FORGE_CONFIRM_CANCEL) ? 0x777 : 0x444;
            }

            level_color = 0x441;
            if (cursor == i) {
                level_color = (state != FORGE_CONFIRM_CANCEL) ? 0x772 : 0x441;
            }

            MenuBar_DrawStyled(pos_x[i], pos_y[i], result, 0x90, i / 3);
            magic_id = forge_orb_slots[i]->magic_id;
            if (magic_id != 0) {
                /* Both gem labels use the implicit integer return here. */
                CALL_UNPROTOTYPED(s32, Hud_DrawSmallTextWithColor, (s32, s32, const char *, s32))(
                        pos_x[i] + 30, pos_y[i] + 3, magic_info_table[magic_id].name, value);
                sprintf(level_text, "_%03x%s", level_color,
                        magic_level_labels[magic_info_table[magic_id].level]);
                CALL_UNPROTOTYPED(s32, item_act_h_draw_text_fmt_b, (s32, s32, const char *))(
                        pos_x[i] + 172, pos_y[i] + 3, level_text);
                gem_counts[i / 3]++;
            }
        }

        phase = item_tex_state->vars[0];
        menu = item_tex_state;
        if (phase == FORGE_CHOOSE_SLOT) {
            selected_slot = menu->gem_cursor;
            item_act_d_draw_page_tabs(1, gem_counts[0] != 0 && gem_counts[1] != 0);
            if ((pad_buttons_held & 0x1000) && (pad_buttons_pressed & 0x1000)) {
                for (i = 0; i < 6; i++) {
                    value = forge_orb_slots[i]->magic_id;
                    if (value != 0) {
                        magic_level_table[value]++;
                        forge_orb_slots[i]->magic_id = 0;
                    }
                }

                item_act_g_play_cancel_sfx(1);
            } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                item_act_g_play_cancel_sfx(2);
                item_tex_state->vars[0] = FORGE_CONFIRM_CANCEL;
                item_tex_state->vars[1] = 0;

                return;
            } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                item_act_g_play_cancel_sfx(1);
                item_tex_state->vars[0] = FORGE_CHOOSE_GEM;
                item_tex_state->vars[1] = 0;

                return;
            } else if ((pad_buttons_held & 0x8000) && (pad_buttons_pressed & 0x8000)) {
                if (gem_counts[0] != 0 && gem_counts[1] != 0) {
                    item_act_g_play_cancel_sfx(1);
                    item_tex_state->vars[0] = FORGE_CONFIRM_COMBINE;
                    item_tex_state->vars[1] = 0;

                    return;
                }
            } else {
                switch (func_001765B0(0xC)) {
                case 0x20:
                case 0x80:
                    item_act_g_play_cancel_sfx(4);
                    item_tex_state->gem_cursor = (selected_slot + 3) % 6;
                    break;
                case 0x40:
                    /* The vertical cursor calls use the implicit integer return. */
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
                    if (selected_slot < 3) {
                        item_tex_state->gem_cursor++;
                        if (item_tex_state->gem_cursor >= 3) {
                            item_tex_state->gem_cursor = 0;
                        }
                    } else {
                        item_tex_state->gem_cursor++;
                        if (item_tex_state->gem_cursor >= 6) {
                            item_tex_state->gem_cursor = 3;
                        }
                    }

                    break;
                case 0x10:
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(4);
                    if (selected_slot < 3) {
                        item_tex_state->gem_cursor--;
                        if (item_tex_state->gem_cursor < 0) {
                            item_tex_state->gem_cursor = 2;
                        }
                    } else {
                        item_tex_state->gem_cursor--;
                        if (item_tex_state->gem_cursor < 3) {
                            item_tex_state->gem_cursor = 5;
                        }
                    }

                    break;
                }
            }

            menu = item_tex_state;
        }

        if (menu->vars[0] == FORGE_CHOOSE_GEM) {
            item_act_d_draw_page_tabs(2, 0);
            if (item_tex_state->vars[1] == 0) {
                ring_build_magic_list();
                ring_menu_buffer->name_list.flags = 0x444;
                ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
                ring_menu_buffer->name_list.prev_selected = 999;
                ring_menu_buffer->name_list.pos_x = 128;
                ring_menu_buffer->name_list.pos_y = 32;
                ring_menu_buffer->name_list.width = 320;
                ring_menu_buffer->name_list.height = 112;
                ring_menu_buffer->name_list.page_rows = 9;
                ring_menu_buffer->name_list.selected = 0;
                ring_menu_buffer->name_list.icon_id = 1;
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

                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->name_list.categories[i] = ring_menu_list_entries[i].slot_id;
                }

                item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
                item_tex_state->vars[1]++;
            }

            result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
            if (result == 2) {
                value = forge_orb_slots[item_tex_state->gem_cursor]->magic_id;
                menu = item_tex_state;
                if (value != 0) {
                    magic_level_table[value]++;
                }

                value = (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id;
                forge_orb_slots[menu->gem_cursor]->magic_id = value;
                forge_orb_slots[item_tex_state->gem_cursor]->unk_30 = 0;
                magic_level_table[value]--;
                item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                /* Retail refreshes the menu pointer after replacing the gem. */
                menu = item_tex_state;
                menu->vars[1] = 0;
            }

            if (result == 9) {
                item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                item_tex_state->vars[1] = 0;
            }
        } else {
            if (menu->vars[0] == FORGE_CONFIRM_CANCEL) {
                UiPanel_DrawFrame(160, 40, 256, 0, 0x80);
                Hud_DrawText(206, 50, "Cancel Combination.");
                MenuBar_DrawStyled(240, 104, (item_tex_state->vars[1] == 0) ? 0x80 : 0x30, 0x40, 2);
                MenuBar_DrawStyled(240, 124, (item_tex_state->vars[1] == 1) ? 0x80 : 0x30, 0x40, 2);
                if (item_tex_state->vars[1] == 0) {
                    Hud_DrawText(302, 106, "_666Yes");
                    Hud_DrawText(296, 126, "_333Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Return to Top Menu.");
                } else {
                    Hud_DrawText(302, 106, "_333Yes");
                    Hud_DrawText(296, 126, "_666Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Return to Combination.");
                }

                if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                    item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                    item_tex_state->vars[1] = 0;
                    item_act_g_play_cancel_sfx(2);

                    return;
                } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                    if (item_tex_state->vars[1] == 1) {
                        item_act_g_play_cancel_sfx(1);
                        item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                        item_tex_state->vars[1] = 0;

                        return;
                    } else {
                        item_act_g_play_cancel_sfx(2);
                        for (i = 0; i < 6; i++) {
                            result = forge_orb_slots[i]->magic_id;
                            if (result != 0) {
                                magic_level_table[result]++;
                            }
                        }

                        item_tex_state->state = 0;
                        item_act_d_reset_menu_slots();
                        item_act_c_clear_ring_slots();
                        item_tex_state->upload_active = 0;
                    }
                } else {
                    switch (func_001765B0(0xC)) {
                    case 0x10:
                    case 0x40:
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        break;
                    }
                }
            }

            if (item_tex_state->vars[0] == FORGE_CONFIRM_COMBINE) {
                UiPanel_DrawFrame(160, 40, 256, 0, 0x80);
                Hud_DrawText(218, 50, "Is this thy wish?");
                MenuBar_DrawStyled(
                        240, 104, (item_tex_state->vars[1] == 0) ? pulse : 0x30, 0x40, 2);
                MenuBar_DrawStyled(
                        240, 124, (item_tex_state->vars[1] == 1) ? pulse : 0x30, 0x40, 2);
                if (item_tex_state->vars[1] == 0) {
                    Hud_DrawText(278, 106, "_666Combine");
                    Hud_DrawText(296, 126, "_333Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Create Magic Ring.");
                } else {
                    Hud_DrawText(278, 106, "_333Combine");
                    Hud_DrawText(296, 126, "_666Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Return to combination.");
                }

                if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                    item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                    item_tex_state->vars[1] = 0;
                    item_act_g_play_cancel_sfx(2);
                } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                    if (item_tex_state->vars[1] == 0) {
                        item_act_g_play_cancel_sfx(1);
                        item_tex_state->slot_idx = RingForge_RollFromTrios(forge_orb_slots);
                        item_tex_state->state = 10;
                        item_act_c_clear_ring_slots();
                        for (i = 0; i < 6; i++) {
                            forge_orb_slots[i]->unk_30 = 0;
                        }

                        Script_StartVm(0x1BBC, 0);
                    } else {
                        item_act_g_play_cancel_sfx(2);
                        item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                        item_tex_state->vars[1] = 0;
                    }
                } else {
                    switch (func_001765B0(0xC)) {
                    case 0x40:
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        item_act_g_play_cancel_sfx(3);
                        break;
                    case 0x10:
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        item_act_g_play_cancel_sfx(3);
                        break;
                    }
                }
            }
        }
    }
}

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
        UiPanel_DrawFrame(96, 172, 384, 12, 0x80);
        sprintf(text, "_883%s", spell_entry_table[item_tex_state->slot_idx].name);
        item_act_h_draw_text_fmt_a(112, 178, text);
        Hud_DrawText(strlen(spell_entry_table[item_tex_state->slot_idx].name) * 12 + 124, 178,
                "acquired.");
        effect_emit_a_draw_element_icon(1, 416, 196, 0x80, 0x80);
        Hud_DrawText(448, 197, "_777OK");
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

void RingMenu_UpdatePoolForge(void) {
    s32 pos_x[6] = { 48, 16, 48, 352, 384, 352 };
    s32 pos_y[6] = { 76, 110, 144, 76, 110, 144 };
    char level_text[32];
    s32 pulse;
    s32 phase;
    ItemTexState *menu;
    s32 gem_count;
    s32 i;
    s32 result;
    s32 selected_slot;
    s32 level_color;
    s32 x;
    s32 magic_id;
    s32 value;

    rand();
    if (ring_menu_work.frame_count % 32 < 16) {
        pulse = ring_menu_work.frame_count % 32;
    } else {
        pulse = 32 - (ring_menu_work.frame_count % 32);
    }

    pulse = pulse * 3 + 120;
    MenuBar_DrawShaded(200, 10, 0x80, effect_config_menus[20].width, 0);
    Hud_DrawText(228, 12, effect_config_menus[20].labels[1]);
    UiPanel_DrawFrame(128, 184, 320, 0, 0x50);
    if (item_tex_state->vars[0] == FORGE_BEGIN) {
        item_tex_state->vars[0] = FORGE_OPEN_SLOTS;
    }

    if (item_tex_state->vars[0] == FORGE_OPEN_SLOTS) {
        for (i = 0; i < 6; i++) {
            MenuBar_DrawStyled((pos_x[i] - 240) * item_tex_state->vars[1] / 16 + 240,
                    (pos_y[i] - 96) * item_tex_state->vars[1] / 16 + 96,
                    item_tex_state->vars[1] * 2, 0x60, i / 3);
        }

        item_tex_state->vars[1]++;
        if (item_tex_state->vars[1] >= 17) {
            item_tex_state->vars[1] = 0;
            item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
        }
    } else if (item_tex_state->vars[0] == FORGE_CLOSE_SLOTS) {
        for (i = 0; i < 6; i++) {
            if (i < 3) {
                x = pos_x[i] - item_tex_state->vars[1] * 16;
            } else {
                x = pos_x[i] + item_tex_state->vars[1] * 16;
            }

            MenuBar_DrawStyled(x, pos_y[i], 0x20, 0x60, i / 3);
        }

        item_tex_state->vars[1]++;
        if (item_tex_state->vars[1] >= 17) {
            item_tex_state->vars[0] = FORGE_BEGIN;
            item_tex_state->vars[1] = 0;
        }
    } else {
        gem_count = 0;
        for (i = 0; i < 6; i++) {
            s32 state = item_tex_state->vars[0];
            s32 cursor = item_tex_state->gem_cursor;

            value = state != FORGE_CONFIRM_COMBINE ? pulse : 0x60;
            result = 0x20;
            if (cursor == i) {
                result = (state != FORGE_CONFIRM_CANCEL) ? value : 0x20;
            }

            value = 0x444;
            if (cursor == i) {
                value = (state != FORGE_CONFIRM_CANCEL) ? 0x777 : 0x444;
            }

            level_color = 0x441;
            if (cursor == i) {
                level_color = (state != FORGE_CONFIRM_CANCEL) ? 0x772 : 0x441;
            }

            MenuBar_DrawStyled(pos_x[i], pos_y[i], result, 0x90, i / 3);
            magic_id = forge_orb_slots[i]->magic_id;
            if (magic_id != 0) {
                gem_count++;
                /* The gem name uses the implicit integer return here. */
                CALL_UNPROTOTYPED(s32, Hud_DrawSmallTextWithColor, (s32, s32, const char *, s32))(
                        pos_x[i] + 30, pos_y[i] + 3, magic_info_table[magic_id].name, value);
                sprintf(level_text, "_%03x%s", level_color,
                        magic_level_labels[magic_info_table[magic_id].level]);
                item_act_h_draw_text_fmt_b(pos_x[i] + 172, pos_y[i] + 3, level_text);
            }
        }

        phase = item_tex_state->vars[0];
        menu = item_tex_state;
        if (phase == FORGE_CHOOSE_SLOT) {
            selected_slot = menu->gem_cursor;
            item_act_d_draw_page_tabs(1, gem_count != 0);
            if ((pad_buttons_held & 0x1000) && (pad_buttons_pressed & 0x1000)) {
                for (i = 0; i < 6; i++) {
                    value = forge_orb_slots[i]->magic_id;
                    if (value != 0) {
                        magic_level_table[value]++;
                        forge_orb_slots[i]->magic_id = 0;
                    }
                }

                item_act_g_play_cancel_sfx(1);
            } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                item_act_g_play_cancel_sfx(2);
                item_tex_state->vars[0] = FORGE_CONFIRM_CANCEL;
                item_tex_state->vars[1] = 0;

                return;
            } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                item_act_g_play_cancel_sfx(1);
                item_tex_state->vars[0] = FORGE_CHOOSE_GEM;
                item_tex_state->vars[1] = 0;

                return;
            } else if ((pad_buttons_held & 0x8000) && (pad_buttons_pressed & 0x8000)) {
                if (gem_count != 0) {
                    item_act_g_play_cancel_sfx(1);
                    item_tex_state->vars[0] = FORGE_CONFIRM_COMBINE;
                    item_tex_state->vars[1] = 0;

                    return;
                }
            } else {
                switch (func_001765B0(0xC)) {
                case 0x20:
                case 0x80:
                    item_act_g_play_cancel_sfx(3);
                    item_tex_state->gem_cursor = (selected_slot + 3) % 6;
                    break;
                case 0x40:
                    /* The vertical cursor calls use the implicit integer return. */
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (selected_slot < 3) {
                        item_tex_state->gem_cursor++;
                        if (item_tex_state->gem_cursor >= 3) {
                            item_tex_state->gem_cursor = 0;
                        }
                    } else {
                        item_tex_state->gem_cursor++;
                        if (item_tex_state->gem_cursor >= 6) {
                            item_tex_state->gem_cursor = 3;
                        }
                    }

                    break;
                case 0x10:
                    CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(3);
                    if (selected_slot < 3) {
                        item_tex_state->gem_cursor--;
                        if (item_tex_state->gem_cursor < 0) {
                            item_tex_state->gem_cursor = 2;
                        }
                    } else {
                        item_tex_state->gem_cursor--;
                        if (item_tex_state->gem_cursor < 3) {
                            item_tex_state->gem_cursor = 5;
                        }
                    }

                    break;
                }
            }

            menu = item_tex_state;
        }

        if (menu->vars[0] == FORGE_CHOOSE_GEM) {
            item_act_d_draw_page_tabs(2, 0);
            if (item_tex_state->vars[1] == 0) {
                ring_build_magic_list();
                ring_menu_buffer->name_list.flags = 0x404;
                ring_menu_buffer->name_list.item_count = ring_menu_entry_count;
                ring_menu_buffer->name_list.prev_selected = 999;
                ring_menu_buffer->name_list.pos_x = 128;
                ring_menu_buffer->name_list.pos_y = 32;
                ring_menu_buffer->name_list.width = 320;
                ring_menu_buffer->name_list.height = 112;
                ring_menu_buffer->name_list.page_rows = 9;
                ring_menu_buffer->name_list.selected = 0;
                ring_menu_buffer->name_list.icon_id = 1;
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

                for (i = 0; i < ring_menu_entry_count; i++) {
                    ring_menu_buffer->name_list.categories[i] = ring_menu_list_entries[i].slot_id;
                }

                item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
                item_tex_state->vars[1]++;
            }

            result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
            if (result == 2) {
                value = forge_orb_slots[item_tex_state->gem_cursor]->magic_id;
                menu = item_tex_state;
                if (value != 0) {
                    magic_level_table[value]++;
                }

                value = (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected].slot_id;
                forge_orb_slots[menu->gem_cursor]->magic_id = value;
                forge_orb_slots[item_tex_state->gem_cursor]->unk_30 = 0;
                magic_level_table[value]--;
                item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                /* Retail refreshes the menu pointer after replacing the gem. */
                menu = item_tex_state;
                menu->vars[1] = 0;
            }

            if (result == 9) {
                item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                item_tex_state->vars[1] = 0;
            }
        } else {
            if (menu->vars[0] == FORGE_CONFIRM_CANCEL) {
                UiPanel_DrawFrame(160, 40, 256, 0, 0x80);
                Hud_DrawText(206, 50, "Cancel Combination.");
                MenuBar_DrawStyled(240, 104, (item_tex_state->vars[1] == 0) ? 0x80 : 0x30, 0x40, 2);
                MenuBar_DrawStyled(240, 124, (item_tex_state->vars[1] == 1) ? 0x80 : 0x30, 0x40, 2);
                if (item_tex_state->vars[1] == 0) {
                    Hud_DrawText(302, 106, "_666Yes");
                    Hud_DrawText(296, 126, "_333Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Return to Top Menu.");
                } else {
                    Hud_DrawText(302, 106, "_333Yes");
                    Hud_DrawText(296, 126, "_666Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Return to combination.");
                }

                if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                    item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                    item_tex_state->vars[1] = 0;
                    item_act_g_play_cancel_sfx(2);

                    return;
                } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                    if (item_tex_state->vars[1] == 1) {
                        item_act_g_play_cancel_sfx(1);
                        item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                        item_tex_state->vars[1] = 0;

                        return;
                    } else {
                        item_act_g_play_cancel_sfx(2);
                        for (i = 0; i < 6; i++) {
                            result = forge_orb_slots[i]->magic_id;
                            if (result != 0) {
                                magic_level_table[result]++;
                            }
                        }

                        item_tex_state->state = 0;
                        item_act_d_reset_menu_slots();
                        item_act_c_clear_ring_slots();
                    }
                } else {
                    switch (func_001765B0(0xC)) {
                    case 0x10:
                    case 0x40:
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        break;
                    }
                }
            }

            if (item_tex_state->vars[0] == FORGE_CONFIRM_COMBINE) {
                UiPanel_DrawFrame(160, 40, 256, 0, 0x80);
                Hud_DrawText(218, 50, "Is this thy wish?");
                MenuBar_DrawStyled(
                        240, 104, (item_tex_state->vars[1] == 0) ? pulse : 0x30, 0x40, 2);
                MenuBar_DrawStyled(
                        240, 124, (item_tex_state->vars[1] == 1) ? pulse : 0x30, 0x40, 2);
                if (item_tex_state->vars[1] == 0) {
                    Hud_DrawText(278, 106, "_666Combine");
                    Hud_DrawText(296, 126, "_333Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Create Magic Ring.");
                } else {
                    Hud_DrawText(278, 106, "_333Combine");
                    Hud_DrawText(296, 126, "_666Back");
                    item_act_h_draw_text_fmt_b(144, 188, "Return to combination.");
                }

                if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                    item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                    item_tex_state->vars[1] = 0;
                    item_act_g_play_cancel_sfx(2);
                } else if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
                    if (item_tex_state->vars[1] == 0) {
                        item_act_g_play_cancel_sfx(1);
                        item_tex_state->slot_idx = RingForge_RollFromPool(forge_orb_slots);
                        item_tex_state->state = 11;
                        item_act_c_clear_ring_slots();
                        for (i = 0; i < 6; i++) {
                            forge_orb_slots[i]->unk_30 = 0;
                        }

                        Script_StartVm(0x1BBC, 0);
                    } else {
                        item_act_g_play_cancel_sfx(2);
                        item_tex_state->vars[0] = FORGE_CHOOSE_SLOT;
                        item_tex_state->vars[1] = 0;
                    }
                } else {
                    switch (func_001765B0(0xC)) {
                    case 0x40:
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        item_act_g_play_cancel_sfx(3);
                        break;
                    case 0x10:
                        item_tex_state->vars[1] = item_tex_state->vars[1] == 0;
                        item_act_g_play_cancel_sfx(3);
                        break;
                    }
                }
            }
        }
    }
}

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
        UiPanel_DrawFrame(96, 172, 384, 12, 0x80);
        if (ring_owned_counts[item_tex_state->slot_idx] < 100) {
            sprintf(text, "_883%s", spell_entry_table[item_tex_state->slot_idx].name);
            item_act_h_draw_text_fmt_a(112, 178, text);
            Hud_DrawText(strlen(spell_entry_table[item_tex_state->slot_idx].name) * 12 + 124, 178,
                    "acquired.");
        } else {
            Hud_DrawText(112, 178, "Can't hold");
            sprintf(text, "_883%s_777.", spell_entry_table[item_tex_state->slot_idx].name);
            item_act_h_draw_text_fmt_a(244, 178, text);
        }

        effect_emit_a_draw_element_icon(1, 416, 196, 0x80, 0x80);
        Hud_DrawText(448, 197, "_777OK");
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

void RingMenu_UpdateCollection(void) {
    char text[0x50];
    s32 alpha;
    s32 row;
    s32 col;
    s32 icon;
    s32 previous_icon;
    s32 shade;
    u16 old_cursor;
    s32 display_icon;
    s32 row_start;
    s32 column_offset;

    MenuBar_DrawShaded(200, 10, 0x80, effect_config_menus[20].width, 0);
    Hud_DrawText(228, 12, effect_config_menus[20].labels[2]);
    if (item_tex_state->vars[5] == 1) {
        RingMenu_DrawRingDetails(item_tex_state->vars[6], 0, 0);
        if (cd_archive_state.active_entry == 0) {
            ring_load_ring_desc(item_tex_state->vars[6], item_tex_state->magic_tex_buf);
            item_tex_state->vars[5]++;
        }
    } else if (item_tex_state->vars[5] == 2) {
        RingMenu_DrawRingDetails(item_tex_state->vars[6], 0, 0);
        if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            /* Retail assumes an integer return at this call. */
            CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(2);
            item_tex_state->vars[7] = 5;
            item_tex_state->vars[6] = 0;
            item_tex_state->vars[1] = 0;
            item_tex_state->vars[5] = 0;
        }
    } else {
        if (item_tex_state->vars[7] > 0) {
            item_tex_state->vars[7]--;
        } else {
            item_tex_state->vars[7] = 0;
        }

        if (item_tex_state->frame_count % 64 < 32) {
            alpha = item_tex_state->frame_count % 64;
        } else {
            alpha = 64 - (item_tex_state->frame_count % 64);
        }

        alpha = alpha * 2 + 0x40;
        item_act_a_draw_all_category_icons(12, 31);
        UiPanel_DrawFrame(12, 152, 412, 30, 0x60);
        UiPanel_DrawFrame(496, 152, 64, 30, 0x60);
        previous_icon = 999;
        for (row = 0; row < 6; row++) {
            for (col = 0; col < 17; col++) {
                icon = col < 9 ? row + 0x6E : row > 3 ? 0x75 : row + 0x6E;
                effect_w28_e_draw_item_icon(
                        icon, col * 32 + 80, row * 16 + 28, 0x80, 0x70, previous_icon != icon);
                previous_icon = icon;
            }
        }

        for (col = 0; col < 17; col++) {
            icon = col < 12 ? col / 3 : col == 12 ? 4 : col == 13 ? 5 : 7;
            effect_w28_e_draw_item_icon(
                    icon + 0x6E, col * 32 + 80, 128, 0x80, 0x70, previous_icon != icon);
            previous_icon = icon;
        }

        for (row = 0; row < 6; row++) {
            for (col = 0; col < 17; col++) {
                if (row >= 4) {
                    if (col >= 9) {
                        continue;
                    }

                    row_start = row * 10 + 1;
                    column_offset = col + 40;
                    icon = row_start + column_offset;
                } else if (row == 1) {
                    icon = col + 0x3D;
                } else if (row == 3) {
                    icon = col + 0x15;
                } else {
                    icon = row * 20 + col + 1;
                }

                display_icon = (((s32)game_work_state.ring_seen_bits[icon / 32] >> (icon % 32)) & 1)
                                       ? icon
                                       : 0x74;
                if (display_icon != 0x74) {
                    shade = !(((s32)ring_owned_bits[icon / 32] >> (icon % 32)) & 1) ? 0x30 : 0x80;
                } else {
                    shade = 0x40;
                }

                effect_w28_e_draw_item_icon(display_icon, col * 32 + 80, row * 16 + 28, shade, 0x80,
                        previous_icon != display_icon);
                previous_icon = display_icon;
            }
        }

        for (col = 0; col < 14; col++) {
            if (col >= 0 && col <= 2) {
                icon = col + 0x12;
            }

            if (col >= 3 && col <= 5) {
                icon = col + 0x4B;
            }

            if (col >= 6 && col <= 8) {
                icon = col + 0x34;
            }

            if (col >= 9 && col <= 11) {
                icon = col + 0x1D;
            }

            if (col == 12) {
                icon = 0x5A;
            }

            if (col == 13) {
                icon = 0x64;
            }

            display_icon = (((s32)game_work_state.ring_seen_bits[icon / 32] >> (icon % 32)) & 1)
                                   ? icon
                                   : 0x74;
            if (display_icon != 0x74) {
                shade = !(((s32)ring_owned_bits[icon / 32] >> (icon % 32)) & 1) ? 0x30 : 0x80;
            } else {
                shade = 0x40;
            }

            effect_w28_e_draw_item_icon(
                    display_icon, col * 32 + 80, 128, shade, 0x80, previous_icon != display_icon);
            previous_icon = display_icon;
        }

        switch (func_001765B0(3)) {
        case 0x80:
            item_act_g_play_cancel_sfx(4);
            item_tex_state->vars[7] = 2;
            if (--item_tex_state->vars[0] < 0) {
                item_tex_state->vars[0] = 0;
            } else {
                item_tex_state->vars[1] = 0;
            }

            break;
        case 0x20:
            item_act_g_play_cancel_sfx(4);
            item_tex_state->vars[7] = 2;
            if (++item_tex_state->vars[0] >= 119) {
                item_tex_state->vars[0] = 118;
            } else {
                item_tex_state->vars[1] = 0;
            }

            break;
        case 0x10:
            item_act_g_play_cancel_sfx(4);
            old_cursor = item_tex_state->vars[0];
            item_tex_state->vars[7] = 2;
            if ((item_tex_state->vars[0] = old_cursor - 17) < 0) {
                item_tex_state->vars[0] = old_cursor;
            } else {
                item_tex_state->vars[1] = 0;
            }

            break;
        case 0x40:
            item_act_g_play_cancel_sfx(4);
            old_cursor = item_tex_state->vars[0];
            item_tex_state->vars[7] = 2;
            if ((item_tex_state->vars[0] = old_cursor + 17) >= 0x77) {
                item_tex_state->vars[0] = old_cursor;
            } else {
                item_tex_state->vars[1] = 0;
            }

            break;
        }

        if (item_tex_state->vars[1] == 0) {
            item_tex_state->vars[2] = -1;
            if (item_tex_state->vars[0] >= 0 && item_tex_state->vars[0] < 17) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 1;
            }

            if (item_tex_state->vars[0] >= 17 && item_tex_state->vars[0] < 34) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 0x2C;
            }

            if (item_tex_state->vars[0] >= 34 && item_tex_state->vars[0] < 51) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 7;
            }

            if (item_tex_state->vars[0] >= 51 && item_tex_state->vars[0] < 68) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x1E;
            }

            if (item_tex_state->vars[0] >= 68 && item_tex_state->vars[0] < 77) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 0xD;
            }

            if (item_tex_state->vars[0] >= 85 && item_tex_state->vars[0] < 94) {
                item_tex_state->vars[2] = item_tex_state->vars[0] + 6;
            }

            if (item_tex_state->vars[0] >= 102 && item_tex_state->vars[0] < 105) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x54;
            }

            if (item_tex_state->vars[0] >= 105 && item_tex_state->vars[0] < 108) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x1B;
            }

            if (item_tex_state->vars[0] >= 108 && item_tex_state->vars[0] < 111) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x32;
            }

            if (item_tex_state->vars[0] >= 111 && item_tex_state->vars[0] < 114) {
                item_tex_state->vars[2] = item_tex_state->vars[0] - 0x49;
            }

            if (item_tex_state->vars[0] == 114) {
                item_tex_state->vars[2] = 0x5A;
            }

            if (item_tex_state->vars[0] == 115) {
                item_tex_state->vars[2] = 0x64;
            }

            if (item_tex_state->vars[2] != -1) {
                if (!(((s32)game_work_state.ring_seen_bits[item_tex_state->vars[2] / 32] >>
                              (item_tex_state->vars[2] % 32)) &
                            1)) {
                    item_tex_state->vars[2] = 0;
                }

                if (item_tex_state->vars[2] != 0) {
                    ring_load_category_desc(1, item_tex_state->vars[2]);
                }
            }

            item_tex_state->vars[1] = 1;
        }

        if (item_tex_state->vars[0] < 102) {
            effect_w28_e_draw_item_icon(0x76, (item_tex_state->vars[0] % 17) * 32 + 80,
                    (item_tex_state->vars[0] / 17) * 16 + 28, 0x80, alpha, 2);
        } else {
            effect_w28_e_draw_item_icon(
                    0x76, (item_tex_state->vars[0] % 17) * 32 + 80, 128, 0x80, alpha, 2);
        }

        if (item_tex_state->vars[2] > 0) {
            StatusPanel_DrawEntryDetails(1, item_tex_state->vars[2], 32, 150, 0xFF);
            if (((s32)ring_owned_bits[item_tex_state->vars[2] / 32] >>
                        (item_tex_state->vars[2] % 32)) &
                    1) {
                item_act_h_draw_text_fmt_b(320, 166, "_777QTY Owned:");
                sprintf(text, "_777%2d", ring_owned_counts[item_tex_state->vars[2]]);
                item_act_h_draw_text_fmt_b(416, 166, text);
                item_act_h_draw_text_fmt_b(320, 176, "_777MP used  :");
                if (spell_entry_table[item_tex_state->vars[2]].unk_06 == 0) {
                    sprintf(text, "_777%2d", spell_entry_table[item_tex_state->vars[2]].mp_cost);
                } else {
                    sprintf(text, "_777--");
                }

                item_act_h_draw_text_fmt_b(416, 176, text);
            } else {
                item_act_h_draw_text_fmt_b(320, 166, "_333QTY Owned:");
                sprintf(text, "_333%2d", ring_owned_counts[item_tex_state->vars[2]]);
                item_act_h_draw_text_fmt_b(416, 166, text);
            }
        }

        effect_emit_a_draw_element_icon(1, 504, 168, 0x80, 0x80);
        effect_emit_a_draw_element_icon(0, 504, 186, 0x80, 0x80);
        item_act_h_draw_text_fmt_b(536, 171, "_777See Detail");
        /* Retail assumes an integer return at this call. */
        CALL_UNPROTOTYPED(s32, item_act_h_draw_text_fmt_b, (s32, s32, const char *))(
                536, 189, "_777Back");
        if ((pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000) &&
                item_tex_state->vars[7] == 0) {
            if (item_tex_state->vars[2] > 0) {
                /* Retail assumes an integer return at this call. */
                CALL_UNPROTOTYPED(s32, item_act_g_play_cancel_sfx, (s32))(1);
                item_tex_state->vars[5] = 1;
                item_tex_state->vars[6] = item_tex_state->vars[2];
            }
        } else if ((pad_buttons_held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
            item_tex_state->state = 0;
            item_act_c_clear_ring_slots();
            item_act_g_play_cancel_sfx(2);
        }
    }
}

void item_act_d_close_ring_menu(void) {
    s8 unused_buf[0x50];
    s32 step_scaled;

    (void)unused_buf;
    Menu_DrawScreenBorder();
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

    Menu_DrawScreenBorder();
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
        Menu_DrawScreenBorder();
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
        Menu_DrawScreenBorder();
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

void RingMenu_UpdateAccessoryEquip(void) {
    /* retail reserves this frame space and never uses it */
    s8 unused[0x80];
    s32 i;
    s32 k;
    s32 owned_count;
    s32 result;
    s32 phase;
    s8 accessory_id;
    RingMenuBuffer *buffer;

    (void)unused;
    Menu_DrawScreenBorder();
    if (ring_menu_work.equip_slots[5] == 0) {
        ListMenu_Open(0xA, 0);
        ring_menu_work.equip_slots[5] = 1;
    }

    if (ring_menu_work.equip_slots[0] == 0) {
        ring_menu_work.equip_slots[7] = 0;
        ring_menu_work.equip_slots[0] = 1;
        item_act_a_set_cursor_target(16, 104, 12);
        for (k = 0; k < 8; k++) {
            ring_menu_buffer->elem_power[k] = game_work_state.elem_power[k];
        }

        sound_w49_a_build_ring_list(1);
        owned_count = 0;
        for (k = 0; k < 16; k++) {
            if (ring_icon_flags[k] != 0) {
                owned_count++;
            }
        }

        buffer = ring_menu_buffer;
        buffer->name_list.item_count = ring_menu_entry_count + 1;
        buffer->name_list.selected =
                (player_render_work.accessory_id == 0) ? (owned_count != 0) : 0;
        buffer->name_list.prev_selected = 999;
        buffer->name_list.pos_x = 24;
        buffer->name_list.pos_y = 96;
        buffer->name_list.width = 248;
        buffer->name_list.height = 70;
        buffer->name_list.page_rows = 6;
        buffer->name_list.flags = 0x2B;
        for (i = 0; i < ring_menu_entry_count; i++) {
            strcpy(ring_menu_buffer->name_list.names[i + 1],
                    ring_info_table[(s8)ring_menu_list_entries[i].slot_id].name);
        }

        for (i = 0; i < ring_menu_entry_count; i++) {
            ring_menu_buffer->name_list.icon_ids[i + 1] = ring_menu_list_entries[i].quantity;
        }

        item_act_c_reset_list_menu(&ring_menu_buffer->name_list);
    }

    ring_menu_work.step++;
    MenuBar_DrawShaded(176, 8, 0x80, 192, 1);
    Hud_DrawText(224, 10, "Weapons equipped");
    StatusPanel_DrawElementPowers(360, 26, 192, ring_menu_work.equip_slots[0]);
    phase = ring_menu_work.equip_slots[0];
    if (phase == 1) {
        ListMenu_Update(0xA, -1);
        item_w28_i_draw_item_preview(3, ring_menu_work.equip_slots[7], 24, 56);
        result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
        if (result == 1) {
            ring_menu_work.equip_slots[7] =
                    (s8)ring_menu_list_entries[ring_menu_buffer->name_list.selected - 1].slot_id;
            ring_load_category_desc(3, ring_menu_work.equip_slots[7]);
        }

        if (result == 9) {
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            item_act_a_set_cursor_target(-128, ring_menu_work.page_index * 16 + 112, 8);

            return;
        }

        if (result == 4) {
            accessory_id = ring_menu_list_entries[ring_menu_buffer->name_list.selected - 1].slot_id;
            player_render_work.accessory_id = accessory_id;
            if (accessory_id == 0) {
                ring_format_accessory_name();
                Player_UpdateElemPower();
                ring_menu_work.equip_slots[0] = 0;
                ring_menu_work.step = 0;
            } else {
                ring_menu_work.equip_slots[6] = accessory_id + 0x320;
                ring_menu_work.equip_slots[0] = 2;
            }

            return;
        }
    }

    if (ring_menu_work.equip_slots[0] == 2) {
        McSave_DrawAccessIcon(560, 178, 0);
        item_w28_i_draw_item_preview(3, ring_menu_work.equip_slots[7], 24, 56);
        if (cd_archive_state.active_entry == 0) {
            CdArchive_ReadEntry(ring_menu_work.equip_slots[6], equipped_model_buf, 1, 0);
            ring_menu_work.equip_slots[0] = 3;
        }
    } else if (ring_menu_work.equip_slots[0] == 3) {
        ListMenu_Update(0xA, -1);
        item_w28_i_draw_item_preview(3, ring_menu_work.equip_slots[7], 24, 56);
        McSave_DrawAccessIcon(560, 178, 0);
        if (cd_archive_state.last_completed == ring_menu_work.equip_slots[6] + 1) {
            item_w29_c_init_stage_model(
                    &equipped_weapon_model, equipped_model_buf, player_render_work.accessory_id);
            ring_format_accessory_name();
            Player_UpdateElemPower();
            ring_menu_work.equip_slots[0] = 0;
            ring_menu_work.step = 0;
        }
    }
}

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
            Menu_DrawScreenBorder();
            ring_clear_menu_selection();
            ring_menu_work.state = 1;
            ring_menu_work.page_index = 2;
        } else {
            Menu_DrawScreenBorder();
            slide = (8 - ring_menu_work.step) * 2;
            StatusPanel_DrawStats(0x1C, slide * 0xC - 0xB0);
            StatusPanel_DrawClock(0x288 - (slide * 0xF8) / 16, 0x14);
            StatusPanel_DrawElementPowers(0x1A0, 0xE0 - (slide * 0x74) / 16, 0x90, 0);
        }
    } else if (ring_menu_work.step < 0x19) {
        Menu_DrawScreenBorder();
        rise = ring_menu_work.step - 8;
        MenuBar_DrawShaded(0x98, rise * 4 - 0x38, 0x80, 0xE8, 1);
        Hud_DrawText(0xF2, rise * 4 - 0x36, "Status Detail");
        ListMenu_Update(8, -1);
        StatusPanel_DrawAttributes(0x280 - rise * 0x28, 0);
    } else {
        Menu_DrawScreenBorder();
        MenuBar_DrawShaded(0x98, 8, 0x80, 0xE8, 1);
        Hud_DrawText(0xF2, 0xA, "Status Detail");
        StatusPanel_DrawAttributes(0, 0);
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
        Menu_DrawScreenBorder();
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
        Menu_DrawScreenBorder();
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
        Menu_DrawScreenBorder();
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
        Menu_DrawScreenBorder();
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

    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x122, 0xA, "Items");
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

    UiPanel_DrawFrame(0x170, 0x6C, 0xC0, 0, 0x60);
    item_act_a_draw_item_icon(7, 6, 0x180, 0x70);
    value = game_work_state.active_item;
    if (value != 0) {
        item_act_h_draw_text_fmt_a(0x188, 0x7C, item_info_table[value].name);
    }

    StatusPanel_DrawEntryDetails(0, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    value = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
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

    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x122, 0xA, "Rings");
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

    StatusPanel_DrawEntryDetails(1, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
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
        UiPanel_DrawFrame(0x40, pos_y, 0x160, 0, 0x90);
        StatusPanel_DrawElementRow(0x40, pos_y,
                spell_entry_table[ring_menu_work.equip_slots[7]].attack.elements.power);
    }
}

void MagGemMenu_Update(void) {
    s32 result;
    s32 i;

    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x110, 0xA, "Mag Gems");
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

    StatusPanel_DrawEntryDetails(2, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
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

    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x116, 0xA, "Weapons");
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
    StatusPanel_DrawEntryDetails(3, ring_menu_work.equip_slots[7], 0x170, 0x1C, 1);
    result = RingMenu_UpdateItemList(&ring_menu_buffer->name_list);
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
        UiPanel_DrawFrame(0x40, pos_y, 0x160, 0, 0x90);
        StatusPanel_DrawElementRow(
                0x40, pos_y, ring_info_table[ring_menu_work.equip_slots[7]].elem_power);
    }
}

void OptionsMenu_Update(void) {
    char text[0x80];

    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x116, 0xA, "Options");
    ring_menu_work.step++;
    if (ring_menu_work.step < 16) {
        UiPanel_DrawFrame(0x280 - ring_menu_work.step * 0x26, 0x1A, 0x200, 0x60, 0x80);
        UiPanel_DrawFrame(ring_menu_work.step * 0x26 - 0x240, 0x9A, 0x200, 0xE, 0x80);

        return;
    }

    UiPanel_DrawFrame(0x20, 0x1A, 0x200, 0x60, 0x80);
    UiPanel_DrawFrame(0x20, 0x9A, 0x200, 0xE, 0x80);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x40, 0x28, "_577Walk effect");
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
            0x40, 0x38, "_577DUALSHOCK Vibration");
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
            0x40, 0x48, "_577DUALSHOCK 2 Analog");
    if (game_work_state.pressure_mode != 0) {
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x40, 0x58, "_577            Sensitivity");
    } else {
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x40, 0x58, "_333            Sensitivity");
    }

    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x40, 0x68, "_577Ring Display");
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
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

    Menu_DrawPressureGauge(game_work_state.pressure_level, 0x194, 0x57,
            game_work_state.pressure_mode == 1 ? 0x80 : 0x30);
    sprintf(text, "%2d %c", game_work_state.gauge_fade, '%');
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x198, 0x78, text);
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
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x30, 0xA0, "_883[ON]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Adds the up/down motion in walking.");
        } else {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x30, 0xA0, "_883[OFF]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Remains level to reduce motion sickness.");
        }

        break;
    case 1:
        if (game_work_state.rumble_enabled != 0) {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x30, 0xA0, "_883[ON]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Enables \"Vibration\" of DUALSHOCK.");
        } else {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x30, 0xA0, "_883[OFF]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Disables \"Vibration\" of DUALSHOCK.");
        }

        break;
    case 2:
        if (game_work_state.pressure_mode != 0) {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[ON] _477when using DUALSHOCK 2.");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Enables button analog.");
        } else {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[OFF] _477when using DUALSHOCK 2.");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Disables button analog.");
        }

        break;
    case 3:
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x30, 0xA0, "Adjusts level of button analog.");
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x2C, 0xAE, "_883\"MIN\" gives max. at min. pressure.");
        break;
    case 4:
        if (game_work_state.ring_window_always != 0) {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Always]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Always shows Ring window.");
        } else {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Not Always]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Shows Ring window when button is pressed.");
        }

        break;
    case 5:
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x30, 0xA0, "Sets visibility of gauges like \"HP\".");
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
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
    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0xB0, 8, 0x80, 0xC0, 1);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0xEC, 0xA, "Sound Settings");
    ring_menu_work.step++;
    if (ring_menu_work.step < 16) {
        UiPanel_DrawFrame(0x280 - ring_menu_work.step * 0x26, 0x1A, 0x200, 0x60, 0x80);
        UiPanel_DrawFrame(ring_menu_work.step * 0x26 - 0x240, 0x9A, 0x200, 0xE, 0x80);

        return;
    }

    UiPanel_DrawFrame(0x20, 0x1A, 0x200, 0x60, 0x80);
    UiPanel_DrawFrame(0x20, 0x9A, 0x200, 0xE, 0x80);
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x40, 0x2C, "Output Settings");
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(0x40, 0x40, "BGM Volume");
    CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
            0x40, 0x54, "Sound-Effect Volume");
    if (game_work_state.sound_mono == 0) {
        SoundMenu_DrawOutputChoices(0x140, 0x2A, alpha, 0x30);
    }

    if (game_work_state.sound_mono == 1) {
        SoundMenu_DrawOutputChoices(0x140, 0x2A, 0x30, alpha);
    }

    pos_y = 0x40;
    for (i = 0; i < 2; i++) {
        SoundMenu_DrawVolumeBar(i, 0x140, pos_y, game_work_state.volume[i]);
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
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Stereo]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Outputs BGM/effects in stereo.");
        } else {
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xA0, "_883[Mono]");
            CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                    0x30, 0xAE, "Outputs BGM/effects in mono.");
        }

        break;
    case 1:
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x30, 0xA0, "_883[BGM Volume]");
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x30, 0xAE, "Adjusts BGM volume.");
        break;
    case 2:
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
                0x30, 0xA0, "_883[Sound-Effect Volume]");
        CALL_UNPROTOTYPED(s32, Hud_DrawText, (s32, s32, const char *))(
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
    Menu_DrawScreenBorder();
    MenuBar_DrawShaded(0x88, 8, 0x80, 0x110, 1);
    Hud_DrawText(0xB0, 0xA, "Controller Configuration");
    MenuBar_DrawStyled(0x58, 0x20, 0x80, 0x170, 2);
    Hud_DrawText(0x11C, 0x22, button_config_names[config]);
    if (config != 0) {
        MenuText_DrawString(0x40, 0x24, "l", 0, pulse);
    }

    if (config != 3) {
        MenuText_DrawString(0x230, 0x24, "r", 0, pulse);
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
