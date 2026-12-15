/* Screen center flash quad submission helper. */
#include "common.h"
#include "gfx/gfx_w28_c.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"

void gfx_w28_c_draw_center_flash_quad(void) {
    s32 color[4];
    SpriteVertex verts[2];

    color[2] = 0xFF;
    color[1] = 0xFF;
    color[0] = 0xFF;
    color[3] = 0x80;
    verts[0].pos_x = 0x6B80;
    verts[1].pos_x = 0x6C80;
    verts[0].pos_y = 0x7880;
    verts[1].pos_y = 0x7980;
    verts[1].pos_z = 0xFFFFF0;
    verts[0].pos_z = 0xFFFFF0;
    verts[1].pad = 0;
    verts[0].pad = 0;
    sceGsSyncPath(0, 0);
    GifPrim_DrawSolidSprite(color, verts, 0x20034000U);
    sceGsSyncPath(0, 0);
}
