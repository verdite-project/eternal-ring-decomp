#include "common.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

static inline void GifPrim_SendTexturedPairInline(
        GifCursor *cursor, const SpriteVertex *verts, const f32 *tex_uv, const s32 *color) {
    GifTexVertex *out;
    GifCursor end;
    s32 vertex_pad;
    s32 i;
    s32 qwc;

    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 2; i++) {
        out = cursor->tex_vert;
        end.tex_vert = out + 1;
        out->xyz[0] = verts[i].pos_x;
        out->st[0] = tex_uv[i * 2];
        out->xyz[1] = verts[i].pos_y;
        out->st[1] = tex_uv[i * 2 + 1];
        out->st[2] = 1.0f;
        out->xyz[2] = verts[i].pos_z;
        out->st_pad = 0.0f;
        vertex_pad = verts[i].pad;
        cursor->tex_vert = end.tex_vert;
        out->xyz[3] = vertex_pad;
        out->rgbaq[0] = color[0];
        out->rgbaq[1] = color[1];
        out->rgbaq[2] = color[2];
        out->rgbaq[3] = color[3];
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void GifPrim_DrawTexturedSprite(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    GifCursor *cursor;
    GsAdPair *texture;
    GsAdPair *palette;

    cursor = &SPR_GIF_AREA->tex_cursor;
    SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->tex2_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex2_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_tag.words[0] = 0x8004;
    SPR_GIF_AREA->tex_tag.words[3] = 0;
    SPR_GIF_AREA->tex2_tag.words[0] = 0x8002;
    SPR_GIF_AREA->tex2_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->tex_tag;
    texture = SPR_GIF_AREA->tex_cursor.pair;
    texture[0].data = 0;
    texture[0].reg = GS_REG_PRIM;
    texture[2].data = tex0;
    texture[2].reg = GS_REG_TEX0_1;
    texture[1].data = 0x60;
    texture[1].reg = GS_REG_TEX1_1;
    texture[3].data = 0;
    texture[3].reg = GS_REG_CLAMP_1;
    texture += 4;
    SPR_GIF_AREA->tex_cursor.pair = texture;
    *cursor->qw++ = SPR_GIF_AREA->tex2_tag;
    palette = SPR_GIF_AREA->tex_cursor.pair;
    palette[0].data = 4;
    palette[0].reg = GS_REG_TEXCLUT;
    palette[1].data = tex0;
    palette[1].reg = GS_REG_TEX2_1;
    palette += 2;
    SPR_GIF_AREA->tex_cursor.pair = palette;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    GifPrim_SendTexturedPairInline(cursor, verts, tex_uv, color);
}

void GifPrim_DrawTexturedSpriteContext2(
        s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    GifCursor *cursor;
    GsAdPair *texture;
    GsAdPair *palette;

    cursor = &SPR_GIF_AREA->tex_cursor;
    SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->tex2_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex2_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_tag.words[0] = 0x8004;
    SPR_GIF_AREA->tex_tag.words[3] = 0;
    SPR_GIF_AREA->tex2_tag.words[0] = 0x8002;
    SPR_GIF_AREA->tex2_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->tex_tag;
    texture = SPR_GIF_AREA->tex_cursor.pair;
    texture[0].data = 0;
    texture[0].reg = GS_REG_PRIM;
    texture[2].data = tex0;
    texture[2].reg = GS_REG_TEX0_2;
    texture[1].data = 0x60;
    texture[1].reg = GS_REG_TEX1_2;
    texture[3].data = 0;
    texture[3].reg = GS_REG_CLAMP_2;
    texture += 4;
    SPR_GIF_AREA->tex_cursor.pair = texture;
    *cursor->qw++ = SPR_GIF_AREA->tex2_tag;
    palette = SPR_GIF_AREA->tex_cursor.pair;
    palette[0].data = 4;
    palette[0].reg = GS_REG_TEXCLUT;
    palette[1].data = tex0;
    palette[1].reg = GS_REG_TEX2_2;
    palette += 2;
    SPR_GIF_AREA->tex_cursor.pair = palette;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    GifPrim_SendTexturedPairInline(cursor, verts, tex_uv, color);
}

static inline void GifPrim_SendVertexPairInline(
        /* Without both qualifiers the first coordinate loads before the cursor. */
        volatile GifCursor *cursor, const volatile SpriteVertex *verts, const s32 *color) {
    GifPointVertex *out;
    GifCursor end;
    s32 i;
    s32 qwc;

    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 2; i++) {
        out = cursor->point_vert;
        end.point_vert = out + 1;
        out->xyz.pos_x = verts[i].pos_x;
        cursor->point_vert = end.point_vert;
        out->xyz.pos_y = verts[i].pos_y;
        out->xyz.pos_z = verts[i].pos_z;
        out->xyz.pad = verts[i].pad;
        out->rgbaq.words[0] = color[0];
        out->rgbaq.words[1] = color[1];
        out->rgbaq.words[2] = color[2];
        out->rgbaq.words[3] = color[3];
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void GifPrim_DrawSolidSprite(s32 *color, SpriteVertex *verts, u32 prim) {
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x41;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    GifPrim_SendVertexPairInline(&SPR_GIF_AREA->cursor, verts, color);
}

void GifPrim_DrawTexturedQuad(
        s32 colors[][4], SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    /* Reload the scratchpad cursor after writing both texture coordinates. */
    volatile GifCursor *cursor;
    GifTexVertex **vertex;
    GsAdPair *texture;
    GsAdPair *palette;
    GifCursor end;
    GifTexVertex *out;
    s32 i;
    s32 qwc;

    cursor = &SPR_GIF_AREA->tex_cursor;
    SPR_GIF_AREA->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->tex_tag.words[0] = 0x8004;
    SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_tag.words[3] = 0;
    SPR_GIF_AREA->tex2_tag.words[0] = 0x8002;
    SPR_GIF_AREA->tex2_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex2_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex2_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->tex_tag;
    texture = SPR_GIF_AREA->tex_cursor.pair;
    texture[0].data = 0;
    texture[0].reg = GS_REG_PRIM;
    texture[2].data = tex0;
    texture[2].reg = GS_REG_TEX0_1;
    texture[1].data = 0x60;
    texture[1].reg = GS_REG_TEX1_1;
    texture[3].data = 0;
    texture[3].reg = GS_REG_CLAMP_1;
    texture += 4;
    SPR_GIF_AREA->tex_cursor.pair = texture;
    *cursor->qw++ = SPR_GIF_AREA->tex2_tag;
    palette = SPR_GIF_AREA->tex_cursor.pair;
    palette[0].data = 4;
    palette[0].reg = GS_REG_TEXCLUT;
    palette[1].data = tex0;
    palette[1].reg = GS_REG_TEX2_1;
    palette += 2;
    SPR_GIF_AREA->tex_cursor.pair = palette;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8004;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    vertex = &SPR_GIF_AREA->tex_cursor.tex_vert;
    for (i = 0; i < 4; i++) {
        (*vertex)->xyz[0] = verts[i].pos_x;
        (*vertex)->xyz[1] = verts[i].pos_y;
        (*vertex)->xyz[2] = verts[i].pos_z;
        (*vertex)->xyz[3] = verts[i].pad;
        (*vertex)->rgbaq[0] = colors[i][0];
        (*vertex)->rgbaq[1] = colors[i][1];
        (*vertex)->rgbaq[2] = colors[i][2];
        (*vertex)->rgbaq[3] = colors[i][3];
        (*vertex)->st[0] = (i & 1) ? tex_uv[2] : tex_uv[0];
        (*vertex)->st[1] = (i >= 2) ? tex_uv[3] : tex_uv[1];
        out = cursor->tex_vert;
        end.tex_vert = out + 1;
        out->st_pad = 0.0f;
        out->st[2] = 1.0f;
        cursor->tex_vert = end.tex_vert;
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void GifPrim_DrawShadedTriangle(
        s32 colors[][4], SpriteVertex *verts, u64 tex0, f32 tex_uv[][4], u32 prim) {
    GifCursor *cursor;
    GsAdPair *texture;
    GsAdPair *palette;
    GifTexVertex *out;
    GifCursor end;
    s32 vertex_pad;
    s32 i;
    s32 qwc;

    cursor = &SPR_GIF_AREA->tex_cursor;
    SPR_GIF_AREA->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->tex_tag.words[0] = 0x8004;
    SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_tag.words[3] = 0;
    SPR_GIF_AREA->tex2_tag.words[0] = 0x8002;
    SPR_GIF_AREA->tex2_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex2_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex2_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->tex_tag;
    texture = SPR_GIF_AREA->tex_cursor.pair;
    texture[0].data = 0;
    texture[0].reg = GS_REG_PRIM;
    texture[2].data = tex0;
    texture[2].reg = GS_REG_TEX0_1;
    texture[1].data = 0x60;
    texture[1].reg = GS_REG_TEX1_1;
    texture[3].data = 0;
    texture[3].reg = GS_REG_CLAMP_1;
    texture += 4;
    SPR_GIF_AREA->tex_cursor.pair = texture;
    *cursor->qw++ = SPR_GIF_AREA->tex2_tag;
    palette = SPR_GIF_AREA->tex_cursor.pair;
    palette[0].data = 4;
    palette[0].reg = GS_REG_TEXCLUT;
    palette[1].data = tex0;
    palette[1].reg = GS_REG_TEX2_1;
    palette += 2;
    SPR_GIF_AREA->tex_cursor.pair = palette;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8003;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 3; i++) {
        out = cursor->tex_vert;
        end.tex_vert = out + 1;
        out->xyz[0] = verts[i].pos_x;
        out->st[0] = tex_uv[i][0];
        out->xyz[1] = verts[i].pos_y;
        out->st[1] = tex_uv[i][1];
        out->st[2] = 1.0f;
        out->xyz[2] = verts[i].pos_z;
        out->st_pad = 0.0f;
        vertex_pad = verts[i].pad;
        cursor->tex_vert = end.tex_vert;
        out->xyz[3] = vertex_pad;
        out->rgbaq[0] = colors[i][0];
        out->rgbaq[1] = colors[i][1];
        out->rgbaq[2] = colors[i][2];
        out->rgbaq[3] = colors[i][3];
    }

    qwc = end.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void func_00109090(s32 *color, SpriteVertex *verts, u32 prim) {
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x41;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    GifPrim_SendVertexPairInline(&SPR_GIF_AREA->cursor, verts, color);
}

void GifPrim_DrawWorldLine(f32 *pos0, f32 *pos1, s32 *color0, s32 *color1, s32 depth_bias) {
    s32 screen[2][4];
    GifCursor *cursor;
    GifQword *q;
    s32 *v;
    s32 i;
    s32 qwc;

    SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
    Vu0_LoadMatrix(world_view_matrix);
    Vu0_ProjectToScreen(screen[0], pos0);
    Vu0_ProjectToScreen(screen[1], pos1);
    cursor = &SPR_GIF_AREA->cursor;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->prim_tag.words[1] = 0x2000C000;
    SPR_GIF_AREA->prim_tag.words[2] = 0x41;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    if (depth_bias == -1) {
        depth_bias = 400000;
    }

    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 2; i++) {
        v = screen[i];
        q = cursor->qw;
        q[1].words[0] = v[0];
        q[1].words[1] = v[1];
        q[1].words[2] = v[2] + depth_bias;
        q[1].words[3] = v[3];
        if (i == 0) {
            q[0].words[0] = color0[0];
            q[0].words[1] = color0[1];
            q[0].words[2] = color0[2];
            q[0].words[3] = color0[3];
        } else {
            q[0].words[0] = color1[0];
            q[0].words[1] = color1[1];
            q[0].words[2] = color1[2];
            q[0].words[3] = color1[3];
        }

        cursor->qw += 2;
    }

    qwc = cursor->qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}

void GifPrim_DrawNearestSprite(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    GifCursor *cursor;
    GsAdPair *texture;
    GsAdPair *palette;

    cursor = &SPR_GIF_AREA->tex_cursor;
    SPR_GIF_AREA->tex_cursor.qw = gif_packet_bufs[gif_packet_index];
    SPR_GIF_AREA->tex_tag.words[0] = 0x8004;
    SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_tag.words[3] = 0;
    SPR_GIF_AREA->tex2_tag.words[0] = 0x8002;
    SPR_GIF_AREA->tex2_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex2_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex2_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->tex_tag;
    texture = SPR_GIF_AREA->tex_cursor.pair;
    texture[0].data = 0;
    texture[0].reg = GS_REG_PRIM;
    texture[2].data = tex0;
    texture[2].reg = GS_REG_TEX0_1;
    texture[1].data = 0;
    texture[1].reg = GS_REG_TEX1_1;
    texture[3].data = 0;
    texture[3].reg = GS_REG_CLAMP_1;
    texture += 4;
    SPR_GIF_AREA->tex_cursor.pair = texture;
    *cursor->qw++ = SPR_GIF_AREA->tex2_tag;
    palette = SPR_GIF_AREA->tex_cursor.pair;
    palette[0].data = 4;
    palette[0].reg = GS_REG_TEXCLUT;
    palette[1].data = tex0;
    palette[1].reg = GS_REG_TEX2_1;
    palette += 2;
    SPR_GIF_AREA->tex_cursor.pair = palette;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8002;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    GifPrim_SendTexturedPairInline(cursor, verts, tex_uv, color);
}
