/*
 * func_0017B380 (0x17B380): near 38.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "game/core.h"
#include "game/gfx.h"

void func_0017B380(s32 *color0, s32 *color1, s32 *color2, s32 *color3, SpriteVertex *verts, u64 tex0, f32 *tex_uv,
    u32 prim) {
    GifCursor *cursor;
    GsAdPair *pair;
    GifTexVertex *v;
    GifTexVertex *v1;
    GifTexVertex *v2;
    GifTexVertex *v3;
    GifTexVertex *end;
    GifQword *buf;
    s32 qwc;
    s32 pos_y;

    SPR_GIF_AREA->tex_tag.words[0] = 0x8004;
    SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex_tag.words[3] = 0;
    SPR_GIF_AREA->tex2_tag.words[0] = 0x8002;
    SPR_GIF_AREA->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->tex_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex2_tag.words[3] = 0;
    SPR_GIF_AREA->tex2_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex2_tag.words[1] = 0x10004000;
    cursor = &SPR_GIF_AREA->tex_cursor;
    *cursor->qw++ = SPR_GIF_AREA->tex_tag;
    pair = SPR_GIF_AREA->tex_cursor.pair;
    pair[2].data = tex0;
    pair[2].reg = GS_REG_TEX0_1;
    pair[3].reg = GS_REG_CLAMP_1;
    pair[0].reg = GS_REG_PRIM;
    pair[1].reg = GS_REG_TEX1_1;
    pair[3].data = 0;
    pair[0].data = 0;
    pair[1].data = 0x60;
    pair += 4;
    SPR_GIF_AREA->tex_cursor.pair = pair;
    *cursor->qw++ = SPR_GIF_AREA->tex2_tag;
    pair = SPR_GIF_AREA->tex_cursor.pair;
    pair[0].data = 4;
    pair[1].data = tex0;
    pair[0].reg = GS_REG_TEXCLUT;
    pair[1].reg = GS_REG_TEX2_1;
    pair += 2;
    SPR_GIF_AREA->prim_tag.words[1] = prim | 0x300E4000;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8004;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    SPR_GIF_AREA->tex_cursor.pair = pair;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;

    v = SPR_GIF_AREA->tex_cursor.tex_vert;
    v1 = v + 1;
    v2 = v + 2;
    v3 = v + 3;
    end = v + 4;
    v->xyz[0] = verts[0].pos_x;
    v->st[0] = tex_uv[0];
    v->xyz[1] = verts[0].pos_y;
    v->st[1] = tex_uv[3];
    v->xyz[2] = verts[0].pos_z;
    v->st_pad = 0;
    v->st[2] = 1.0f;
    v->xyz[3] = verts[0].pad;
    v->rgbaq[0] = color0[0];
    v->rgbaq[1] = color0[1];
    v->rgbaq[2] = color0[2];
    v->rgbaq[3] = color0[3];
    v1->xyz[0] = verts[1].pos_x;
    v1->xyz[1] = verts[1].pos_y;
    v1->st[0] = tex_uv[0];
    v1->xyz[2] = verts[0].pos_z;
    v1->st[1] = tex_uv[1];
    v1->xyz[3] = verts[0].pad;
    v1->st_pad = 0;
    v1->st[2] = 1.0f;
    v1->rgbaq[0] = color1[0];
    v1->rgbaq[1] = color1[1];
    v1->rgbaq[2] = color1[2];
    v1->rgbaq[3] = color1[3];
    v2->xyz[0] = verts[2].pos_x;
    v2->xyz[1] = verts[2].pos_y;
    v2->xyz[2] = verts[0].pos_z;
    v2->xyz[3] = verts[0].pad;
    v2->rgbaq[0] = color2[0];
    v2->rgbaq[1] = color2[1];
    v2->rgbaq[2] = color2[2];
    v2->rgbaq[3] = color2[3];
    v2->st[0] = tex_uv[2];
    v3->xyz[0] = verts[3].pos_x;
    v2->st[1] = tex_uv[3];
    pos_y = verts[3].pos_y;
    v2->st_pad = 0;
    v3->xyz[1] = pos_y;
    v2->st[2] = 1.0f;
    v3->xyz[2] = verts[0].pos_z;
    v3->st[0] = tex_uv[2];
    v3->xyz[3] = verts[0].pad;
    v3->rgbaq[0] = color3[0];
    v3->st[1] = tex_uv[1];
    v3->rgbaq[1] = color3[1];
    v3->st[2] = 1.0f;
    v3->rgbaq[2] = color3[2];
    v3->st_pad = 0;
    v3->rgbaq[3] = color3[3];
    buf = gif_packet_bufs[gif_packet_index];
    qwc = (GifQword *)end - buf;
    SPR_GIF_AREA->tex_cursor.tex_vert = end;
    if (qwc != 0) {
        CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, s32))((u32)buf, qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}
