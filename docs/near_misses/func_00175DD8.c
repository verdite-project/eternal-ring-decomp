/*
 * func_00175DD8 (0x175DD8): near 323.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ui.h"

void func_00175DD8(s32 pos_x, s32 pos_y, s32 pos_z, s32 width, s32 height, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 i;

    pos[0][2] = pos_z;
    pos[0][3] = 0;
    pos[1][2] = pos_z;
    pos[1][3] = 0;
    if (alpha >= 1000) {
        i = alpha / 1000;
    }

    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 1, 0, 1, 0, 1);
    rgba[0] = 0x80;
    rgba[2] = 0x80;
    rgba[1] = 0x80;
    rgba[3] = alpha % 1000;
    func_00166410(0x14, 0, 0);
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    pos[0][0] = (pos_x + width + GS_SCREEN_ORIGIN_X + 64) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + width + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + height + GS_SCREEN_ORIGIN_Y + 32) * 16;
    pos[1][0] = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (pos_y + height + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    pos[0][0] = (pos_x + width + GS_SCREEN_ORIGIN_X + 64) * 16;
    pos[0][1] = (pos_y + height + GS_SCREEN_ORIGIN_Y + 32) * 16;
    pos[1][0] = (pos_x + width + GS_SCREEN_ORIGIN_X + 32) * 16;
    pos[1][1] = (pos_y + height + GS_SCREEN_ORIGIN_Y + 16) * 16;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 1.0f;
    tex_uv[3] = 1.0f;
    func_00166410(0x15, 0, 0);
    for (i = 0; i < 2; i++) {
        pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X + 32) * 16;
        pos[1][0] = (pos_x + width + GS_SCREEN_ORIGIN_X + 32) * 16;
        pos[0][1] = (i == 0 ? pos_y + GS_SCREEN_ORIGIN_Y : pos_y + height + GS_SCREEN_ORIGIN_Y + 32) * 16;
        pos[1][1] = (i == 0 ? pos_y + GS_SCREEN_ORIGIN_Y + 16 : pos_y + height + GS_SCREEN_ORIGIN_Y + 16) * 16;
        func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }

    func_00166410(0x16, 0, 0);
    for (i = 0; i < 2; i++) {
        pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y + 16) * 16;
        pos[1][1] = (pos_y + height + GS_SCREEN_ORIGIN_Y + 16) * 16;
        pos[0][0] = (i == 0 ? pos_x + GS_SCREEN_ORIGIN_X : pos_x + width + GS_SCREEN_ORIGIN_X + 64) * 16;
        pos[1][0] = (i == 0 ? pos_x + GS_SCREEN_ORIGIN_X + 32 : pos_x + width + GS_SCREEN_ORIGIN_X + 32) * 16;
        func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
        while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
        }
    }
}
