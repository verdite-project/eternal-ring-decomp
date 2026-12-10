#include "common.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"
#include "include_asm.h"

INCLUDE_ASM(func_0010E468);

void Screen_DrawLetterbox(s32 top, s32 bottom) {
    s32 color[4];
    SpriteVertex verts[2];

    verts[0].pos_x = GS_SCREEN_ORIGIN_X << 4;
    verts[1].pos_x = (GS_SCREEN_ORIGIN_X + 640) << 4;
    verts[0].pos_y = GS_SCREEN_ORIGIN_Y << 4;
    verts[1].pos_y = (top + GS_SCREEN_ORIGIN_Y) << 4;
    color[3] = 0;
    color[2] = 0;
    color[1] = 0;
    color[0] = 0;
    verts[0].pos_z = verts[1].pos_z = 0xFFFFFF;
    CALL_UNPROTOTYPED(s32, func_00108A18, (s32 *, SpriteVertex *, u32))(color, verts, 0x20034000);
    verts[0].pos_y = (GS_SCREEN_ORIGIN_Y + 224 - bottom) << 4;
    verts[1].pos_y = (GS_SCREEN_ORIGIN_Y + 224) << 4;
    CALL_UNPROTOTYPED(s32, func_00108A18, (s32 *, SpriteVertex *, u32))(color, verts, 0x20034000);
}
