/*
 * func_00108B40 (0x108B40): near 90 of 175 (aligned).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Goes into gfx/gif_prim.c in place of its INCLUDE_ASM line; the unit also needs gs_reg.h.
 */
void func_00108B40(s32 *colors, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    GifCursor *cursor;
    GsAdPair *pair;
    GifTexVertex *v;
    s32 i;
    s32 qwc;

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
    pair = SPR_GIF_AREA->tex_cursor.pair;
    pair[0].data = 0;
    pair[0].reg = GS_REG_PRIM;
    pair[2].data = tex0;
    pair[2].reg = GS_REG_TEX0_1;
    pair[1].data = 0x60;
    pair[1].reg = GS_REG_TEX1_1;
    pair[3].data = 0;
    pair[3].reg = GS_REG_CLAMP_1;
    pair += 4;
    SPR_GIF_AREA->tex_cursor.pair = pair;
    *cursor->qw++ = SPR_GIF_AREA->tex2_tag;
    pair = SPR_GIF_AREA->tex_cursor.pair;
    pair[0].data = 4;
    pair[0].reg = GS_REG_TEXCLUT;
    pair[1].data = tex0;
    pair[1].reg = GS_REG_TEX2_1;
    pair += 2;
    SPR_GIF_AREA->tex_cursor.pair = pair;
    SPR_GIF_AREA->prim_tag.words[0] = 0x8004;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 4; i++) {
        v = *&SPR_GIF_AREA->tex_cursor.tex_vert;
        v->xyz[0] = verts->pos_x;
        v->xyz[1] = verts->pos_y;
        v->xyz[2] = verts->pos_z;
        v->xyz[3] = verts->pad;
        v->rgbaq[0] = colors[0];
        v->rgbaq[1] = colors[1];
        v->rgbaq[2] = colors[2];
        v->rgbaq[3] = colors[3];
        v->st[0] = (i & 1) ? tex_uv[2] : tex_uv[0];
        v->st[1] = (i >= 2) ? tex_uv[3] : tex_uv[1];
        v = *&SPR_GIF_AREA->tex_cursor.tex_vert;
        v->st[2] = 1.0f;
        v->st_pad = 0;
        *&SPR_GIF_AREA->tex_cursor.tex_vert = v + 1;
        colors += 4;
        verts++;
    }

    qwc = SPR_GIF_AREA->tex_cursor.qw - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}
