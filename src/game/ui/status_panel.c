#include "common.h"
#include "include_asm.h"
#include "sdk/eeregs.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/ui.h"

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
