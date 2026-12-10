#include "common.h"
#include "sdk/eeregs.h"
#include "include_asm.h"
#include "game/item.h"
#include "game/gfx.h"
#include "game/ui.h"
#include "game/core.h"
#include "game/sound.h"
#include "sdk/stdio.h"

void item_act_b_draw_element_badge(s32 elem_idx, s32 pos_x, s32 pos_y) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 tex_offset;

    tex_offset = (elem_idx == 1) ? 3 : elem_idx;
    if (elem_idx == 3) {
        tex_offset = 1;
    }

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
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
    sound_w49_i_draw_hline(pos_x + 128, pos_y + 31, 228, 0x80);
    sound_w49_i_draw_hline(pos_x + 128, pos_y + 56, 228, 0x80);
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

    if (game_work_state.unk_272[0] != 0) {
        item_act_a_draw_category_label(0, 164, pos_y + 19);
    }

    if (game_work_state.unk_272[1] != 0) {
        item_act_a_draw_category_label(1, 220, pos_y + 19);
    }

    if (game_work_state.unk_272[2] != 0) {
        item_act_a_draw_category_label(2, 276, pos_y + 19);
    }

    if (game_work_state.unk_272[3] != 0) {
        item_act_a_draw_category_label(3, 332, pos_y + 19);
    }

    func_00110748(0, 1, 0, 1, 0, 1);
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

s32 item_act_b_get_stat_color(s32 value) {
    return (value > 0) ? 0 : ((value == 0) ? 1 : 2);
}

INCLUDE_ASM(func_001694A0);

void sound_w49_i_draw_hline(s32 pos_x, s32 pos_y, s32 width, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_end;

    func_00110748(0, 1, 0, 1, 0, 1);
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

    func_00110748(0, 1, 0, 1, 0, 1);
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

INCLUDE_ASM(func_00169FC8);
INCLUDE_ASM(func_0016A808);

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
    func_00110748(0, 1, 0, 1, 0, 1);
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
    func_00110748(0, 1, 0, 1, 0, 1);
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

void func_0016AE58(s32 lower_half, s32 pos_x, s32 pos_y, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    func_00110748(0, 1, 0, 1, 0, 1);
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

INCLUDE_ASM(func_0016AFB8);
