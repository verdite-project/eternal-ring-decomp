/* Horizontal UI border line drawing helper. */
#include "common.h"
#include "sdk/eeregs.h"
#include "sound/sound_w49_i.h"
#include "game/sound.h"
#include "game/gfx.h"
#include "game/ui.h"
#include "game/item.h"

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
    x_end = width + 0x6C0;
    tex_uv[0] = 0.5f;
    tex_uv[2] = 0.6f;
    tex_uv[3] = 0.15f;
    tex_uv[1] = 0.0f;
    pos[0][0] = (pos_x + 0x6C0) * 16;
    pos[0][1] = (pos_y + 0x790) * 16;
    pos[1][0] = (pos_x + x_end) * 16;
    pos[1][1] = (pos_y + 0x791) * 16;
    func_00178700(rgba, pos, 0x400788055D30A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}
