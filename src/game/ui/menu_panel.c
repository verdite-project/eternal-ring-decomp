#include "common.h"
#include "include_asm.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ui.h"

void UiPanel_DrawBackground(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha) {
    s32 pos[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    s32 x_end;
    s32 y_end;

    GsState_SetAlpha(2, 0, 0, 1, 0, 1);
    tex_uv[0] = 0.01f;
    tex_uv[2] = 0.5f;
    tex_uv[1] = 0.01f;
    tex_uv[3] = 0.5f;
    func_00166410(3, 0, 0);
    x_end = width + GS_SCREEN_ORIGIN_X;
    y_end = height + GS_SCREEN_ORIGIN_Y;
    rgba[2] = alpha;
    rgba[1] = alpha;
    rgba[0] = alpha;
    rgba[3] = 0x80;
    pos[0][0] = (pos_x + GS_SCREEN_ORIGIN_X) * 16;
    pos[0][1] = (pos_y + GS_SCREEN_ORIGIN_Y) * 16;
    pos[1][0] = (pos_x + x_end) * 16;
    pos[1][1] = (pos_y + y_end) * 16;
    pos[1][3] = 0;
    pos[1][2] = 0;
    pos[0][3] = 0;
    pos[0][2] = 0;
    func_00178700(rgba, pos, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    GS_WAIT_TRANSFER_IDLE();
}

INCLUDE_ASM(func_00166A60);
