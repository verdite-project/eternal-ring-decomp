/*
 * func_0010E468 (0x10E468): near 48 of 58.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "sdk/libgraph.h"
#include "game/core.h"
#include "game/gfx.h"

void func_0010E468(void) {
    s32 color[4];
    SpriteVertex verts[2];
    f32 tex_uv[4];
    u64 tex0;

    color[2] = 0x80;
    color[3] = 0x40;
    color[0] = 0x80;
    color[1] = 0x80;
    if (game_frame_counter & 1) {
        tex0 = 0x8007FF86280288C0;
    } else {
        tex0 = 0x8007FF8628028000;
    }
    verts[0].pos_x = 0x6C00;
    verts[0].pos_y = 0x78FC;
    verts[0].pos_z = 0x10;
    verts[0].pad = 0;
    verts[1].pos_x = 0x93F0;
    verts[1].pos_y = 0x86FC;
    verts[1].pos_z = 0xFFFFFF;
    verts[1].pad = 0;
    tex_uv[0] = 0.0f;
    tex_uv[1] = 0.0f;
    tex_uv[2] = 0.625f;
    tex_uv[3] = 0.875f;
    func_00109398(color, verts, tex0, tex_uv, 0x302B4000);
    sceGsSyncPath(0, 0);
}

void func_0010E550(s32 top, s32 bottom) {
    s32 color[4];
    SpriteVertex verts[2];

    verts[0].pos_x = 0x6C00;
    verts[1].pos_x = 0x9400;
    verts[0].pos_y = 0x7900;
    verts[1].pos_y = (top + 0x790) << 4;
    color[3] = 0; color[2] = 0; color[1] = 0; color[0] = 0;
    verts[0].pos_z = verts[1].pos_z = 0xFFFFFF;
    CALL_UNPROTOTYPED(s32, func_00108A18, (s32 *, SpriteVertex *, u32))(color, verts, 0x20034000);
    verts[0].pos_y = (0x870 - bottom) << 4;
    verts[1].pos_y = 0x8700;
    CALL_UNPROTOTYPED(s32, func_00108A18, (s32 *, SpriteVertex *, u32))(color, verts, 0x20034000);
}
