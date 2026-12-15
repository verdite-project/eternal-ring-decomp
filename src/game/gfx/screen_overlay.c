#include "common.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"

void Screen_DrawAfterimage(void) {
    s32 color[4];
    SpriteVertex verts[2];
    f32 tex_uv[4];
    GsTex0 tex0;

    color[0] = 0x80;
    color[1] = 0x80;
    color[2] = 0x80;
    color[3] = 0x40;
    /* Hoisting the shared TEX0 value removes the frame selection branch. */
    if ((game_frame_counter & 1) == 0) {
        tex0.word = 0x8007FF86280288C0ULL;
        tex0.bits.tbp0 = 0;
    } else {
        tex0.word = 0x8007FF86280288C0ULL;
    }

    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.625f;
    tex_uv[3] = 0.875f;
    verts[0].pos_x = GS_SCREEN_ORIGIN_X << 4;
    verts[0].pos_y = (GS_SCREEN_ORIGIN_Y << 4) - 4;
    verts[0].pos_z = 0x10;
    verts[0].pad = 0;
    verts[1].pos_x = (GS_SCREEN_ORIGIN_X + 639) << 4;
    verts[1].pos_y = ((GS_SCREEN_ORIGIN_Y + 224) << 4) - 4;
    verts[1].pos_z = 0xFFFFFF;
    verts[1].pad = 0;
    GifPrim_DrawNearestSprite(color, verts, tex0.word, tex_uv, 0x302B4000);
    sceGsSyncPath(0, 0);
}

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
    CALL_UNPROTOTYPED(s32, GifPrim_DrawSolidSprite, (s32 *, SpriteVertex *, u32))(
            color, verts, 0x20034000);
    verts[0].pos_y = (GS_SCREEN_ORIGIN_Y + 224 - bottom) << 4;
    verts[1].pos_y = (GS_SCREEN_ORIGIN_Y + 224) << 4;
    CALL_UNPROTOTYPED(s32, GifPrim_DrawSolidSprite, (s32 *, SpriteVertex *, u32))(
            color, verts, 0x20034000);
}
