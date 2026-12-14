#include "common.h"
#include "include_asm.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ring.h"
#include "game/ui.h"

INCLUDE_ASM(func_00167B20);

void MenuCursor_Draw(void) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 frame_u[8] = { 0.0f, 0.125f, 0.25f, 0.375f, 0.5f, 0.625f, 0.75f, 0.875f };
    s32 frame;
    s32 row;
    s32 col;

    if (item_cursor_interp.duration != 0) {
        item_cursor_interp.step++;
        item_act_g_interp_point(&item_cursor_interp);
        menu_cursor_x = item_cursor_interp.cur_x;
        menu_cursor_y = item_cursor_interp.cur_y;
        if (item_cursor_interp.step >= item_cursor_interp.duration) {
            item_cursor_interp.duration = 0;
            item_cursor_interp.step = 0;
        }
    }

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    GsState_SetAlpha(0, 1, 0, 1, 0, 1);
    rgba[2] = 0x88;
    rgba[1] = 0x88;
    rgba[0] = 0x88;
    rgba[3] = 0x80;
    func_00166410(7, 0, 0);
    frame = ring_menu_work.frame_count % 64;
    pos[0][0] = (menu_cursor_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (menu_cursor_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (menu_cursor_x + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (menu_cursor_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    col = frame % 8;
    row = frame / 8;
    tex_uv[0] = frame_u[col];
    tex_uv[1] = frame_u[row];
    tex_uv[2] = frame_u[col] + 0.1249f;
    tex_uv[3] = frame_u[row] + 0.1249f;
    func_00178700(rgba, pos, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
    menu_cursor_drawn_x = menu_cursor_x;
    menu_cursor_drawn_y = menu_cursor_y;
}

void item_act_a_set_cursor_target(s32 target_x, s32 target_y, s32 duration) {
    item_cursor_interp.start_x = menu_cursor_x;
    item_cursor_interp.start_y = menu_cursor_y;
    item_cursor_interp.duration = duration;
    item_cursor_interp.target_x = target_x;
    item_cursor_interp.target_y = target_y;
    item_cursor_interp.step = 0;
}

void item_act_a_move_cursor_to_slot(s32 slot_idx, s32 row_idx, s32 duration) {
    ListMenu *slot;

    item_cursor_interp.start_x = menu_cursor_x;
    slot = &effect_config_menus[slot_idx];
    item_cursor_interp.start_y = menu_cursor_y;
    item_cursor_interp.duration = duration;
    item_cursor_interp.target_x = slot->pos_x - 0x10;
    item_cursor_interp.target_y = slot->pos_y + row_idx * 0x10;
    item_cursor_interp.step = 0;
}

INCLUDE_ASM(func_001683B0);

void MenuBar_DrawStyled(s32 pos_x, s32 pos_y, s32 alpha, s32 width, s32 style) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_end;
    s32 x_mid;

    pos[0][3] = 0;
    pos[0][2] = 0;
    pos[1][3] = 0;
    pos[1][2] = 0;
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[3] = alpha;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[0] = 0x80;
    func_00166410((style == 0) ? 4 : (style == 1) ? 0x27 : 0x28, 0, 0);
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.3749f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    x_end = width + GS_SCREEN_ORIGIN_X + 48;
    x_mid = pos_x + 48;
    tex_uv[0] = 0.375f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.6249f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 48) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + x_end) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    tex_uv[0] = 0.625f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    pos[0][0] = (pos_x + x_end) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (x_mid + x_end) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

INCLUDE_ASM(func_001689C0);
