/*
 * func_00108E00 (0x108E00): near 46 of 164 (aligned).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Goes into gfx/gif_prim.c in place of its INCLUDE_ASM line; the unit also needs gs_reg.h.
 */
void func_00108E00(s32 *colors, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim) {
    GifCursor *cursor;
    GsAdPair *pair;
    GifTexVertex *v;
    GifTexVertex *end;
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
    SPR_GIF_AREA->prim_tag.words[0] = 0x8003;
    SPR_GIF_AREA->prim_tag.words[1] = prim;
    SPR_GIF_AREA->prim_tag.words[2] = 0x412;
    SPR_GIF_AREA->prim_tag.words[3] = 0;
    *cursor->qw++ = SPR_GIF_AREA->prim_tag;
    for (i = 0; i < 3; i++) {
        v = cursor->tex_vert;
        end = v + 1;
        v->xyz[0] = verts[i].pos_x;
        v->st[0] = tex_uv[i * 4];
        v->xyz[1] = verts[i].pos_y;
        v->st[1] = tex_uv[i * 4 + 1];
        v->st[2] = 1.0f;
        v->xyz[2] = verts[i].pos_z;
        v->st_pad = 0;
        cursor->tex_vert = end;
        v->xyz[3] = verts[i].pad;
        v->rgbaq[0] = colors[i * 4 + 0];
        v->rgbaq[1] = colors[i * 4 + 1];
        v->rgbaq[2] = colors[i * 4 + 2];
        v->rgbaq[3] = colors[i * 4 + 3];
    }
    qwc = (GifQword *)end - gif_packet_bufs[gif_packet_index];
    if (qwc != 0) {
        GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], qwc);
        gif_packet_index = gif_packet_index == 0;
    }
}
