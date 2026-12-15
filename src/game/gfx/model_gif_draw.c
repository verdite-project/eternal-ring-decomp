#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "gs_reg.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "game/ring.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

const Vec4 model_strip_default_color = { { 128.0f, 128.0f, 128.0f, 255.0f } };

static inline void LitPacket_PutTagInline(SprGifArea *area) {
    GifQword *dst;
    GifCursor cursor;

    cursor.point_vert = area->strip_cursor;
    dst = cursor.qw;
    *dst = area->prim_tag;
    cursor.qw = dst + 1;
    area->strip_cursor = cursor.point_vert;
}

static inline GifPointVertex *LitPacket_GetBufferInline(void) {
    GifCursor cursor;

    cursor.qw = gif_packet_bufs[gif_packet_index];

    return cursor.point_vert;
}

static inline GifQword *LitPacket_GetEndInline(GifPointVertex *end) {
    GifCursor cursor;

    cursor.point_vert = end;

    return cursor.qw;
}

static inline ModelStripVertex *ModelStrip_VerticesInline(ModelStripHeader *strip) {
    ModelStripCursor cursor;

    cursor.head = strip + 1;

    return cursor.vert;
}

static inline ModelStripHeader *ModelStrip_NextHeaderInline(ModelStripVertex *end) {
    ModelStripCursor cursor;

    cursor.vert = end;

    return cursor.head;
}

static inline void LitPacket_FlushInline(SprGifArea *area) {
    GifQword *start;
    s32 qwc;

    start = gif_packet_bufs[gif_packet_index];
    qwc = LitPacket_GetEndInline(area->strip_cursor) - start;
    if (qwc != 0) {
        GifDma_SendSprChain((uptr)start, qwc);
        gif_packet_index = gif_packet_index == 0;
        area->strip_cursor = LitPacket_GetBufferInline();
    }
}

void Model_DrawLitStrips(ModelInstance *model, s32 build_instance) {
    Vec4 color = model_strip_default_color;
    SprGifArea *area;
    Bone *bone;
    s32 first_strip;
    s32 i;
    s32 part_index;
    ModelWorkCursor work;
    ModelOmdCursor source;
    s32 n;
    s32 strips;
    s32 vertices;
    u32 clip_bits;
    s32 clip;

    area = SPR_GIF_AREA;
    first_strip = 1;
    if (build_instance) {
        ModelXform_BuildInstanceMatrix(model);
    }

    for (i = 0; i < model->part_count; i++) {
        /* Retail calls the part transform without its void prototype here. */
        CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                model, &model->bones[i], model->bones[i].mat);
    }

    if (model->render_flags & 1) {
        for (i = 0; i < model->part_count; i++) {
            Bone_TransformChildren(&model->bones[i]);
        }
    }

    for (i = 0; i < model->part_count; i++) {
        Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
    }

    game_loop_a_set_spr_gif_tag();
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part_index = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part_index = i;
        }

        area->current_part = &model->part_defs[part_index];
        Matrix_Multiply(area->matrix, world_view_matrix, model->bones[i].mat);
        bone = &model->bones[i];
        Matrix_Multiply(area->light, D_001F5880.m, bone->mat);
        Vu0_LoadMatrix(area->matrix);
        Vu0_LoadLightDirections(area->light);
        Vu0_LoadLightColors(entity_color_matrix.m);
        work.screen = gfx_work_buffer;
        area->vert_count = area->current_part->vert_count;
        area->norm_count = area->current_part->norm_count;
        source.vec = area->current_part->verts;
        for (n = area->vert_count / 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen3(&work.screen[0], &work.screen[1], &work.screen[2], source.vec[0],
                    source.vec[1], source.vec[2]);
            clip = work.screen[0].pad;
            if ((u32)work.screen[0].pos_z > 0xFFFFFF ||
                    ((work.screen[0].pos_x | work.screen[0].pos_y) & 0xFFFF0000)) {
                clip |= 0x8000;
            }

            work.screen[0].pad = clip;
            clip = work.screen[1].pad;
            if ((u32)work.screen[1].pos_z > 0xFFFFFF ||
                    ((work.screen[1].pos_x | work.screen[1].pos_y) & 0xFFFF0000)) {
                clip |= 0x8000;
            }

            work.screen[1].pad = clip;
            clip = work.screen[2].pad;
            if ((u32)work.screen[2].pos_z > 0xFFFFFF ||
                    ((work.screen[2].pos_x | work.screen[2].pos_y) & 0xFFFF0000)) {
                clip |= 0x8000;
            }

            work.screen[2].pad = clip;
            source.vec += 3;
            work.screen += 3;
        }

        for (n = area->vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen(work.screen, source.vec);
            if ((u32)work.screen->pos_z > 0xFFFFFF ||
                    ((work.screen->pos_x | work.screen->pos_y) & 0xFFFF0000)) {
                work.screen->pad |= 0x8000;
            }

            work.screen++;
            source.vec++;
        }

        work.color = model_lit_colors;
        source.quad = area->current_part->norms;
        for (n = area->norm_count / 3 - 1; n != -1; n--) {
            Vu0_LightColor3(&work.color[0], &work.color[1], &work.color[2], source.vec[0],
                    source.vec[1], source.vec[2], color.vec, color.vec, color.vec);
            work.color += 3;
            source.vec += 3;
        }

        for (n = area->norm_count % 3 - 1; n != -1; n--) {
            Vu0_LightColor(work.color, source.vec, color.vec);
            work.color++;
            source.vec++;
        }

        strips = area->current_part->strip_count;
        area->strip_head = area->current_part->strips;
        for (strips--; strips != -1; strips--) {
            vertices = area->strip_head->tri_count;
            area->prim_tag.words[0] = vertices | 0x8000;
            area->strip_cursor = LitPacket_GetBufferInline();
            area->strip_vert = ModelStrip_VerticesInline(area->strip_head);
            area->prim_tag.words[1] =
                    (((area->strip_head->prim & 0x7FF) << 15) | 0x20004000) & 0xFFE7FFFF;
            LitPacket_PutTagInline(area);
            clip_bits = 0;
            for (vertices--; vertices != -1; vertices--) {
                work.screen = &gfx_work_buffer[area->strip_vert->vert_index];
                clip_bits = ((clip_bits << 1) & 7) | ((work.screen->pad & 0x8000) >> 15);
                area->strip_cursor->xyz = *work.screen;
                if (clip_bits != 0) {
                    area->strip_cursor->xyz.pad |= 0x8000;
                }

                area->strip_cursor->rgbaq = model_lit_colors[area->strip_vert->norm_index];
                area->strip_cursor->rgbaq.words[3] = 0x80;
                area->strip_cursor = area->strip_cursor + 1;
                area->strip_vert = area->strip_vert + 1;
            }

            area->strip_head = ModelStrip_NextHeaderInline(area->strip_vert);
            if (first_strip) {
                first_strip = 0;
                sceGsSyncPath(0, 0);
            }

            LitPacket_FlushInline(area);
        }

        LitPacket_FlushInline(area);
    }
}

#define CLIP_SCREEN_VERTEX(v, z_limit, count)                                   \
    if ((u32)(v).pos_z > (z_limit) || (((v).pos_x | (v).pos_y) & 0xFFFF0000)) { \
        (v).pad |= 0x8000;                                                      \
        (count)++;                                                              \
    } else {                                                                    \
        if ((v).pad < 0) {                                                      \
            (v).pad = 0;                                                        \
        } else if ((v).pad > 0xFF0) {                                           \
            (v).pad = 0xFF0;                                                    \
        }                                                                       \
        if ((v).pos_x < 0x6A20 || (v).pos_x > 0x95E0 || (v).pos_y < 0x76A0 ||   \
                (v).pos_y > 0x8960) {                                           \
            (count)++;                                                          \
        }                                                                       \
    }

void Model_DrawLitTexturedStrips(ModelInstance *model, s32 unused_mode) {
    sceVu0FVECTOR color = { 128.0f, 128.0f, 128.0f, 128.0f };
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    sceVu0FMATRIX light_dirs;
    sceVu0FMATRIX light_colors;
    sceVu0FMATRIX mat;
    GifQword tag;
    GifQword tex_tag;
    s32 i;
    s32 part_index;
    s32 first;
    s32 packet_index;
    u32 prim_bits;
    ModelPartDef *part;
    ModelOp2Link *link;
    SpriteVertex *screen;
    ModelWorkCursor lit;
    GifQword *colors;
    ModelOmdCursor source;
    s32 vert_count;
    s32 norm_count;
    s32 count;
    s32 n;
    s32 clipped;
    ModelStripHeader *strip;
    ModelStripCursor src;
    GifCursor dst;
    GifQword *start;
    s32 strip_count;
    ModelStripHeader *strips;
    s32 strips_left;
    s32 tri_count;
    uptr positions;
    f32 q;
    s32 clip_history;
    GifQword *vertex_color;
    u16 vertex_index;
    s32 clip_flags;
    u32 prim;
    GsST st;
    const GsST *uv;
    ModelStripVertex *current;

    (void)unused_mode;
    prim_bits = 0x200000;
    first = 1;
    if (stage_control->settings.unk_61) {
        prim_bits = 0x300000;
    }

    tag.words[2] = 0x412;
    tex_tag.words[0] = 0x8003;
    tex_tag.words[1] = 0x10004000;
    tex_tag.words[2] = 0xE;
    fog_near[3] = D_001FF330.v[2];
    fog_far[3] = D_001FF330.v[3];
    tex_tag.words[3] = 0;
    tag.words[3] = 0;
    Vu0_LoadFogTerms(fog_near, fog_far);
    /* Retail assumes an integer result here before testing the part count. */
    CALL_UNPROTOTYPED(s32, LightMatrix_Build, (ModelInstance *, sceVu0FMATRIX, sceVu0FMATRIX))(
            model, light_dirs, light_colors);
    for (i = 0; i < model->part_count; i++) {
        if (model->bones[i].hidden) {
            continue;
        }

        if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
            continue;
        }

        part_index = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        part = &model->part_defs[part_index];
        link = &model->op2_extra[part_index];
        vert_count = part->vert_count;
        norm_count = part->norm_count;
        source.vec = part->verts;
        if (vert_count + norm_count >= 0x200) {
            screen = gfx_work_buffer;
            clipped = 0;
            if (link->vert_count != 0) {
                VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[link->part_id].mat);
                for (n = link->vert_count - 1; n != -1; n--) {
                    EE_PREFETCH(0, source.vec + 1);
                    Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
                    CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF, clipped);
                    screen++;
                    source.vec++;
                }
            }

            n = vert_count - link->vert_count;
            VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[i].mat);
            vert_count = n;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, source.vec + 3);
                Vu0_ProjectToScreenFog3(&screen[0], &screen[1], &screen[2], source.vec[0],
                        source.vec[1], source.vec[2]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF, clipped);
                CLIP_SCREEN_VERTEX(screen[1], 0xFFFFFF, clipped);
                CLIP_SCREEN_VERTEX(screen[2], 0xFFFFFF, clipped);
                screen += 3;
                source.vec += 3;
            }

            for (n = vert_count % 3 - 1; n != -1; n--) {
                Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF, clipped);
                screen++;
                source.vec++;
            }

            if (clipped >= part->vert_count) {
                continue;
            }

            source.quad = part->norms;
            colors = model_lit_colors;
            Vu0_LoadLightColors(light_colors);
            if (link->vert_count != 0) {
                count = model->op2_extra[part_index].norm_count;
                Matrix_Multiply3x3(mat, light_dirs, model->bones[link->part_id].mat);
                Vu0_LoadLightDirections(mat);
                for (n = count - 1; n != -1; n--) {
                    VU0_LIGHT_COLOR_N(colors, source.vec, color);
                    colors++;
                    source.vec++;
                }
            }

            Matrix_Multiply3x3(mat, light_dirs, model->bones[i].mat);
            Vu0_LoadLightDirections(mat);
            norm_count -= link->norm_count;
            for (n = norm_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, source.vec + 3);
                VU0_LIGHT_COLORS3(source.vec, source.vec + 1, source.vec + 2, color, color, color);
                VU0_STORE_COLORS3(colors, colors + 1, colors + 2);
                colors += 3;
                source.vec += 3;
            }

            n = norm_count % 3 - 1;
            strips_left = part->strip_count;
            strips = part->strips;
            for (; n != -1; n--) {
                VU0_LIGHT_COLOR_N(colors, source.vec, color);
                colors++;
                source.vec++;
            }

            strip_count = strips_left;
            strip = strips;
            do {
                dst.qw = gif_packet_bufs[gif_packet_index];
                tri_count = strip->tri_count;
                clip_history = 0;
                tag.words[0] = tri_count | 0x8000;
                src.head = strip + 1;
                *dst.qw++ = tex_tag;
                dst.pair[1].data = strip->tex0.word;
                dst.pair[1].reg = GS_REG_TEX0_1;
                dst.pair[0].data = strip->tex1;
                dst.pair[0].reg = GS_REG_TEX1_1;
                dst.pair[2].data = 0;
                dst.pair[2].reg = GS_REG_CLAMP_1;
                dst.pair += 3;
                tag.words[1] = ((strip->prim & 0x7FF) << 15) | 0x30004000 | prim_bits;
                *dst.qw++ = tag;
                do {
                    EE_PREFETCH(0, src.vert + 1);
                    vertex_index = src.vert->vert_index;
                    screen = &gfx_work_buffer[vertex_index];
                    vertex_color = &model_lit_colors[src.vert->norm_index];
                    VU0_COPY_LIT_VERTEX(dst.strip_vert, screen, vertex_color);
                    clip_flags = screen->pad & 0x8000;
                    clip_flags >>= 15;
                    clip_history = ((clip_history << 1) & 7) | clip_flags;
                    if (clip_history != 0) {
                        dst.strip_vert->xyz[3] |= 0x8000;
                    }

                    dst.strip_vert->st.word = src.vert->st.word;
                    dst.strip_vert->q = 1.0f;
                    src.vert++;
                    dst.strip_vert++;
                } while (--tri_count != 0);

                strip = src.head;
                if (first) {
                    first = 0;
                    sceGsSyncPath(0, 0);
                }

                GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                        dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
            } while (--strip_count != 0);
        } else {
            screen = SPR_SHADOW_VERTS;
            clipped = 0;
            if (link->vert_count != 0) {
                VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[link->part_id].mat);
                for (n = link->vert_count - 1; n != -1; n--) {
                    EE_PREFETCH(0, source.vec + 1);
                    Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
                    CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF, clipped);
                    screen++;
                    source.vec++;
                }
            }

            n = vert_count - link->vert_count;
            VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[i].mat);
            vert_count = n;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, source.vec + 3);
                Vu0_ProjectToScreenFog3(&screen[0], &screen[1], &screen[2], source.vec[0],
                        source.vec[1], source.vec[2]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFF0, clipped);
                CLIP_SCREEN_VERTEX(screen[1], 0xFFFFF0, clipped);
                CLIP_SCREEN_VERTEX(screen[2], 0xFFFFF0, clipped);
                screen += 3;
                source.vec += 3;
            }

            for (n = vert_count % 3 - 1; n != -1; n--) {
                Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFF0, clipped);
                screen++;
                source.vec++;
            }

            if (clipped >= part->vert_count) {
                continue;
            }

            source.quad = part->norms;
            Vu0_LoadLightColors(light_colors);
            lit.screen = screen;
            if (link->norm_count != 0) {
                count = link->norm_count;
                Matrix_Multiply3x3(mat, light_dirs, model->bones[link->part_id].mat);
                Vu0_LoadLightDirections(mat);
                for (n = count - 1; n != -1; n--) {
                    VU0_LIGHT_COLOR_N(screen, source.vec, color);
                    screen++;
                    source.vec++;
                }
            }

            Matrix_Multiply3x3(mat, light_dirs, model->bones[i].mat);
            Vu0_LoadLightDirections(mat);
            Vu0_LoadLightColors(light_colors);
            norm_count -= link->norm_count;
            for (n = norm_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, source.vec + 3);
                VU0_LIGHT_COLORS3(source.vec, source.vec + 1, source.vec + 2, color, color, color);
                VU0_STORE_COLORS3(screen, screen + 1, screen + 2);
                screen += 3;
                source.vec += 3;
            }

            n = norm_count % 3 - 1;
            strips_left = part->strip_count;
            packet_index = gif_packet_index;
            strips = part->strips;
            for (; n != -1; n--) {
                VU0_LIGHT_COLOR_N(screen, source.vec, color);
                screen++;
                source.vec++;
            }

            strip_count = strips_left;
            strip = strips;
            prim = prim_bits | 0x30004000;
            dst.qw = gif_packet_bufs[packet_index];
            start = dst.qw;
            for (;;) {
                clip_history = 0;
                src.head = strip + 1;
                tri_count = strip->tri_count;
                *dst.qw++ = tex_tag;
                dst.pair[1].data = strip->tex0.word;
                dst.pair[1].reg = GS_REG_TEX0_1;
                dst.pair[0].data = strip->tex1;
                dst.pair[0].reg = GS_REG_TEX1_1;
                dst.pair[2].data = 0;
                dst.pair[2].reg = GS_REG_CLAMP_1;
                dst.pair += 3;
                tag.words[0] = tri_count | 0x8000;
                tag.words[1] = ((strip->prim & 0x7FF) << 15) | prim;
                *dst.qw++ = tag;
                positions = SPR_VERTEX_BASE;
                q = 1.0f;
                /* End the VU transfer before ST and branch to its start to avoid exit padding. */
                do {
next_vertex:
                    current = src.vert;
                    EE_PREFETCH(0, current + 1);
                    vertex_index = current->vert_index;
                    screen = SPR_VERTEX_AT(positions, vertex_index);
                    vertex_color = &lit.color[current->norm_index];
                    uv = &current->st;
                    VU0_LOAD_LIT_VERTEX(screen, vertex_color);
                    /* Keep the ST address separate from the packed load. */
                    src.st = uv;
                    st = *src.st;
                    src.vert = current;
                    VU0_STORE_LIT_VERTEX(dst.strip_vert);
                } while (0);

                dst.strip_vert->st = st;
                clip_flags = screen->pad & 0x8000;
                clip_flags >>= 15;
                clip_history = ((clip_history << 1) & 7) | clip_flags;
                if (clip_history != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }

                dst.strip_vert->q = q;
                src.vert++;
                dst.strip_vert++;
                if (--tri_count != 0) {
                    goto next_vertex;
                }

                strip = src.head;
                if (strip_count != 1 &&
                        (uptr)dst.qw - (uptr)start + strip->tri_count * sizeof(GifStripVertex) <=
                                0xFB0) {
                    strip_count--;
                    continue;
                }

                if (first) {
                    first = 0;
                    sceGsSyncPath(0, 0);
                }

                GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                        dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
                dst.qw = gif_packet_bufs[gif_packet_index];
                start = dst.qw;
                if (--strip_count == 0) {
                    break;
                }
            }
        }
    }
}

#undef CLIP_SCREEN_VERTEX

void Model_DrawProjectedStrips(ModelInstance *model, s32 unused_mode) {
    sceVu0FVECTOR color = { 128.0f, 128.0f, 128.0f, 128.0f };
    sceVu0IVECTOR color_int = { 0x80, 0x80, 0x80, 0x80 };
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    /* Retail reserves two matrices before the working transform. */
    sceVu0FMATRIX unused[2];
    sceVu0FMATRIX mat;
    GifQword tag;
    GifQword tex_tag;
    s32 i;
    s32 first;
    u32 prim_bits;
    s32 part_index;
    ModelPartDef *part;
    ModelOp2Link *link;
    SpriteVertex *screen;
    sceVu0FVECTOR *point;
    s32 vert_count;
    s32 n;
    s32 clipped;
    ModelStripHeader *strip;
    ModelStripCursor src;
    GifCursor dst;
    GifQword *start;
    s32 strip_count;
    s32 tri_count;
    s32 clip_history;
    uptr positions;
    f32 q;

    (void)unused_mode;
    (void)unused;
    prim_bits = 0x1000000;
    first = 1;
    if (stage_control->settings.unk_61) {
        prim_bits = 0x1100000;
    }

    Vector_ToInt(color_int, color);
    tag.words[2] = 0x412;
    tex_tag.words[0] = 0x8003;
    tex_tag.words[1] = 0x10004000;
    tex_tag.words[2] = 0xE;
    fog_near[3] = D_001FF330.v[2];
    fog_far[3] = D_001FF330.v[3];
    tex_tag.words[3] = 0;
    tag.words[3] = 0;
    Vu0_LoadFogTerms(fog_near, fog_far);
    for (i = 0; i < model->part_count; i++) {
        if (model->bones[i].hidden) {
            continue;
        }

        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part_index = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part_index = i;
        }

        part = &model->part_defs[part_index];
        link = &model->op2_extra[part_index];
        vert_count = part->vert_count;
        point = part->verts;
        screen = SPR_SHADOW_VERTS;
        clipped = 0;
        if (link->vert_count != 0) {
            Matrix_Multiply(mat, world_view_matrix, model->bones[link->part_id].mat);
            Vu0_LoadMatrix(mat);
            for (n = link->vert_count; --n != -1;) {
                EE_PREFETCH(0, point + 1);
                Vu0_ProjectToScreenFog(&screen[0], point[0]);
                if ((u32)screen[0].pos_z > 0xFFFFFF ||
                        ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                    screen[0].pad |= 0x8000;
                    clipped++;
                } else {
                    if (screen[0].pad < 0) {
                        screen[0].pad = 0;
                    } else if (screen[0].pad > 0xFF0) {
                        screen[0].pad = 0xFF0;
                    }

                    if (screen[0].pos_x < 0x6A20 || screen[0].pos_x > 0x95E0 ||
                            screen[0].pos_y < 0x76A0 || screen[0].pos_y > 0x8960) {
                        clipped++;
                    }
                }

                screen++;
                point++;
            }
        }

        Matrix_Multiply(mat, world_view_matrix, model->bones[i].mat);
        Vu0_LoadMatrix(mat);
        vert_count -= link->vert_count;
        for (n = vert_count / 3 - 1; n != -1; n--) {
            EE_PREFETCH(0, point + 3);
            Vu0_ProjectToScreenFog3(
                    &screen[0], &screen[1], &screen[2], point[0], point[1], point[2]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
                clipped++;
            } else {
                if (screen[0].pad < 0) {
                    screen[0].pad = 0;
                } else if (screen[0].pad > 0xFF0) {
                    screen[0].pad = 0xFF0;
                }

                if (screen[0].pos_x < 0x6A20 || screen[0].pos_x > 0x95E0 ||
                        screen[0].pos_y < 0x76A0 || screen[0].pos_y > 0x8960) {
                    clipped++;
                }
            }

            if ((u32)screen[1].pos_z > 0xFFFFFF ||
                    ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                screen[1].pad |= 0x8000;
                clipped++;
            } else {
                if (screen[1].pad < 0) {
                    screen[1].pad = 0;
                } else if (screen[1].pad > 0xFF0) {
                    screen[1].pad = 0xFF0;
                }

                if (screen[1].pos_x < 0x6A20 || screen[1].pos_x > 0x95E0 ||
                        screen[1].pos_y < 0x76A0 || screen[1].pos_y > 0x8960) {
                    clipped++;
                }
            }

            if ((u32)screen[2].pos_z > 0xFFFFFF ||
                    ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                screen[2].pad |= 0x8000;
                clipped++;
            } else {
                if (screen[2].pad < 0) {
                    screen[2].pad = 0;
                } else if (screen[2].pad > 0xFF0) {
                    screen[2].pad = 0xFF0;
                }

                if (screen[2].pos_x < 0x6A20 || screen[2].pos_x > 0x95E0 ||
                        screen[2].pos_y < 0x76A0 || screen[2].pos_y > 0x8960) {
                    clipped++;
                }
            }

            screen += 3;
            point += 3;
        }

        for (n = vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreenFog(&screen[0], point[0]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
                clipped++;
            } else {
                if (screen[0].pad < 0) {
                    screen[0].pad = 0;
                } else if (screen[0].pad > 0xFF0) {
                    screen[0].pad = 0xFF0;
                }

                if (screen[0].pos_x < 0x6A20 || screen[0].pos_x > 0x95E0 ||
                        screen[0].pos_y < 0x76A0 || screen[0].pos_y > 0x8960) {
                    clipped++;
                }
            }

            screen++;
            point++;
        }

        if (clipped >= part->vert_count) {
            continue;
        }

        strip_count = part->strip_count;
        strip = part->strips;
        dst.qw = gif_packet_bufs[gif_packet_index];
        start = dst.qw;
        for (;;) {
            src.head = strip + 1;
            clip_history = 0;
            tri_count = strip->tri_count;
            *dst.qw++ = tex_tag;
            dst.pair[1].data = strip->tex0.word;
            dst.pair[1].reg = GS_REG_TEX0_2;
            dst.pair[0].data = strip->tex1;
            dst.pair[0].reg = GS_REG_TEX1_2;
            dst.pair[2].reg = GS_REG_CLAMP_2;
            dst.pair[2].data = 0;
            dst.pair += 3;
            tag.words[0] = tri_count | 0x8000;
            tag.words[1] = ((((strip->prim & 0x7FF) << 15) | 0x30004000) & 0xFFDFFFFF) | prim_bits;
            *dst.qw++ = tag;
            VU0_LOAD_STRIP_COLOR(color_int);
            positions = SPR_VERTEX_BASE;
            q = 1.0f;
            MODEL_WRITE_FOG_STRIP(src, dst, tri_count, positions, screen, q, clip_history);
            strip = src.head;
            if (strip_count != 1 &&
                    (uptr)dst.qw - (uptr)start + strip->tri_count * sizeof(GifStripVertex) <=
                            0xFB0) {
                strip_count--;
                continue;
            }

            if (first) {
                first = 0;
                sceGsSyncPath(0, 0);
            }

            GifDma_SendSprChain((uptr)start, dst.qw - start);
            gif_packet_index = gif_packet_index == 0;
            dst.qw = gif_packet_bufs[gif_packet_index];
            start = dst.qw;
            if (--strip_count == 0) {
                break;
            }
        }
    }
}

static inline void Model_CopyEnvironmentVertexInline(
        GifStripVertex *out, SpriteVertex *screen, u16 norm_index, s32 overlay) {
    GifQword *color = &model_lit_colors[norm_index];
    sceVu0FVECTOR *uv = &ring_menu_storage.projected_uv[norm_index];

    if (overlay) {
        VU0_COPY_ENV_OVERLAY_VERTEX(out, screen, color, uv);
    } else {
        VU0_COPY_ENV_BASE_VERTEX(out, screen, color, uv);
    }
}

void Model_DrawEnvironmentMappedStrips(ModelInstance *model, s32 unused_mode, u64 unused_tex0) {
    SprGifArea *area;
    sceVu0FVECTOR eye;
    sceVu0FMATRIX light;
    sceVu0FVECTOR color = { 128.0f, 128.0f, 128.0f, 128.0f };
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    sceVu0FMATRIX color_mat;
    sceVu0FVECTOR refl[3];
    sceVu0FVECTOR *reflected;
    s32 i;
    s32 first;
    u32 prim_bits;
    s32 part_index;

    ModelPartDef *const *parts;
    ModelPartDef *part;
    ModelOp2Link *link;
    SpriteVertex *screen;
    GifQword *colors;
    ModelOmdCursor source;
    sceVu0FVECTOR *uv;
    s32 n;
    s32 w;
    s32 alpha;
    f32 d0, d1, d2;
    f32 factor;
    f32 x0, y0, x1, y1, x2, y2;
    ModelStripHeader *strip;
    ModelStripCursor src;
    GifCursor dst;
    s32 strip_count;
    s32 tri_count;
    s32 clip_history;
    u32 prim;
    (void)unused_mode;
    (void)unused_tex0;
    prim_bits = 0x100000;
    area = SPR_GIF_AREA;
    if (stage_control->settings.unk_61 == 0) {
        prim_bits = 0;
    }

    area->prim_tag.words[2] = 0x412;
    area->tex_tag.words[0] = 0x8003;
    area->tex_tag.words[1] = 0x10004000;
    area->tex_tag.words[2] = 0xE;
    first = 1;
    fog_near[3] = D_001FF330.v[2];
    i = 0;
    fog_far[3] = D_001FF330.v[3];
    area->tex_tag.words[3] = 0;
    area->prim_tag.words[3] = 0;
    Vu0_LoadFogTerms(fog_near, fog_far);
    for (; i < model->part_count; i++) {
        if (model->bones[i].hidden) {
            continue;
        }

        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part_index = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part_index = i;
        }

        /* Indirection keeps the part load ahead of the OP2 link. */
        parts = &model->part_defs;
        part = *parts + part_index;
        link = &model->op2_extra[part_index];
        SPR_GIF_AREA->vert_count = part->vert_count;
        SPR_GIF_AREA->norm_count = part->norm_count;
        SPR_GIF_AREA->current_part = part;
        source.vec = part->verts;
        screen = gfx_work_buffer;
        if (link->vert_count != 0) {
            Matrix_Multiply(
                    SPR_GIF_AREA->matrix, world_view_matrix, model->bones[link->part_id].mat);
            Vu0_LoadMatrix(SPR_GIF_AREA->matrix);
            for (n = link->vert_count; --n != -1;) {
                Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
                if (screen[0].pad < 0) {
                    screen[0].pad = 0;
                } else if (screen[0].pad > 0xFF0) {
                    screen[0].pad = 0xFF0;
                }

                if ((u32)screen[0].pos_z > 0xFFFFFF ||
                        ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                    screen[0].pad |= 0x8000;
                }

                screen++;
                source.vec++;
            }
        }

        SPR_GIF_AREA->vert_count = SPR_GIF_AREA->vert_count - link->vert_count;
        Matrix_Multiply(SPR_GIF_AREA->matrix, world_view_matrix, model->bones[i].mat);
        Vu0_LoadMatrix(SPR_GIF_AREA->matrix);
        n = SPR_GIF_AREA->vert_count / 3;
        do {
            EE_PREFETCH(0, source.vec + 3);
            Vu0_ProjectToScreenFog3(&screen[0], &screen[1], &screen[2], source.vec[0],
                    source.vec[1], source.vec[2]);
            if (screen[0].pad < 0) {
                screen[0].pad = 0;
            } else if (screen[0].pad > 0xFF0) {
                screen[0].pad = 0xFF0;
            }

            w = screen[0].pad;
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                w |= 0x8000;
            }

            screen[0].pad = w;
            if (screen[1].pad < 0) {
                screen[1].pad = 0;
            } else if (screen[1].pad > 0xFF0) {
                screen[1].pad = 0xFF0;
            }

            w = screen[1].pad;
            if ((u32)screen[1].pos_z > 0xFFFFFF ||
                    ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                w |= 0x8000;
            }

            screen[1].pad = w;
            if (screen[2].pad < 0) {
                screen[2].pad = 0;
            } else if (screen[2].pad > 0xFF0) {
                screen[2].pad = 0xFF0;
            }

            w = screen[2].pad;
            if ((u32)screen[2].pos_z > 0xFFFFFF ||
                    ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                w |= 0x8000;
            }

            screen[2].pad = w;
            source.vec += 3;
            screen += 3;
        } while (--n != 0);

        for (n = SPR_GIF_AREA->vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
            if (screen[0].pad < 0) {
                screen[0].pad = 0;
            } else if (screen[0].pad > 0xFF0) {
                screen[0].pad = 0xFF0;
            }

            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
            }

            screen++;
            source.vec++;
        }

        colors = model_lit_colors;
        source.quad = SPR_GIF_AREA->current_part->norms;
        LightMatrix_Build(model, light, color_mat);
        Vu0_LoadLightColors(color_mat);
        if (link->vert_count != 0) {
            n = model->op2_extra[part_index].norm_count;
            Matrix_Multiply(area->light, light, model->bones[link->part_id].mat);
            Vu0_LoadLightDirections(area->light);
            for (n--; n != -1; n--) {
                VU0_LIGHT_COLOR_N(colors, source.vec, color);
                colors++;
                source.vec++;
            }
        }

        Matrix_Multiply(area->light, light, model->bones[i].mat);
        Vu0_LoadLightDirections(area->light);
        SPR_GIF_AREA->norm_count = SPR_GIF_AREA->norm_count - link->norm_count;
        for (n = SPR_GIF_AREA->norm_count / 3 - 1; n != -1; n--) {
            EE_PREFETCH(0, source.vec + 3);
            VU0_LIGHT_COLORS3(&source.vec[0], &source.vec[1], &source.vec[2], color, color, color);
            VU0_STORE_COLORS3(&colors[0], &colors[1], &colors[2]);
            colors += 3;
            source.vec += 3;
        }

        for (n = SPR_GIF_AREA->norm_count % 3 - 1; n != -1; n--) {
            Vu0_LightColor(colors, source.vec, color);
            colors++;
            source.vec++;
        }

        if (model->bones[i].environment_mapped) {
            sceVu0InversMatrix(light, model->bones[i].mat);
            uv = ring_menu_storage.projected_uv;
            Vector_ApplyMatrix(eye, light, &game_camera);
            Vu0_ApplyMatrixNoTranslate(eye, D_001FF180, eye);
            sceVu0Normalize(eye, eye);
            SPR_GIF_AREA->norm_count = SPR_GIF_AREA->current_part->norm_count;
            source.quad = SPR_GIF_AREA->current_part->norms;
            for (n = SPR_GIF_AREA->norm_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, source.vec + 3);
                d0 = eye[0] * source.vec[0][0] + eye[1] * source.vec[0][1] +
                     eye[2] * source.vec[0][2];
                d1 = eye[0] * source.vec[1][0] + eye[1] * source.vec[1][1] +
                     eye[2] * source.vec[1][2];
                d2 = eye[0] * source.vec[2][0] + eye[1] * source.vec[2][1] +
                     eye[2] * source.vec[2][2];
                d0 += d0;
                d1 += d1;
                d2 += d2;
                reflected = refl;
                VU0_REFLECT3(reflected, &source.vec[0], &source.vec[1], &source.vec[2], d0, d1, d2,
                        1.0f, eye);
                d0 = 0.5f / sqrtf(refl[0][0] * refl[0][0] + refl[0][1] * refl[0][1] +
                                    refl[0][2] * refl[0][2]);
                d1 = 0.5f / sqrtf(refl[1][0] * refl[1][0] + refl[1][1] * refl[1][1] +
                                    refl[1][2] * refl[1][2]);
                d2 = 0.5f / sqrtf(refl[2][0] * refl[2][0] + refl[2][1] * refl[2][1] +
                                    refl[2][2] * refl[2][2]);
                source.vec += 3;
                x0 = refl[0][0] * d0 + 0.5f;
                y0 = refl[0][1] * d0 + 0.5f;
                x1 = refl[1][0] * d1 + 0.5f;
                y1 = refl[1][1] * d1 + 0.5f;
                x2 = refl[2][0] * d2 + 0.5f;
                y2 = refl[2][1] * d2 + 0.5f;
                uv[0][0] = x0;
                uv[0][1] = y0;
                uv[1][0] = x1;
                uv[1][1] = y1;
                uv[2][0] = x2;
                uv[2][1] = y2;
                uv[0][2] = uv[1][2] = uv[2][2] = 1.0f;
                uv += 3;
            }

            for (n = SPR_GIF_AREA->norm_count % 3 - 1; n != -1; n--) {
                factor = eye[0] * source.vec[0][0] + eye[1] * source.vec[0][1] +
                         eye[2] * source.vec[0][2];
                factor += factor;
                VU0_REFLECT(refl, &source.vec[0], factor, eye);
                refl[0][2] += 1.0f;
                factor = 0.5f / sqrtf(refl[0][0] * refl[0][0] + refl[0][1] * refl[0][1] +
                                        refl[0][2] * refl[0][2]);
                source.vec++;
                uv[0][2] = 1.0f;
                uv[0][0] = refl[0][0] * factor + 0.5f;
                uv[0][1] = refl[0][1] * factor + 0.5f;
                uv++;
            }
        }

        if (first) {
            first = 0;
            sceGsSyncPath(0, 0);
        }

        prim = prim_bits | 0x30004000;
        strip_count = SPR_GIF_AREA->current_part->strip_count;
        strip = SPR_GIF_AREA->current_part->strips;
        do {
            tri_count = strip->tri_count;
            dst.qw = gif_packet_bufs[gif_packet_index];
            area->prim_tag.words[0] = tri_count | 0x8000;
            *dst.qw++ = area->tex_tag;
            clip_history = 0;
            src.head = strip + 1;
            dst.pair[1].data = strip->tex0.word;
            dst.pair[1].reg = GS_REG_TEX0_1;
            dst.pair[0].data = strip->tex1;
            dst.pair[0].reg = GS_REG_TEX1_1;
            dst.pair[2].reg = GS_REG_CLAMP_1;
            dst.pair[2].data = 0;
            dst.pair += 3;
            area->prim_tag.words[1] = ((strip->prim & 0x7FF) << 15) | prim;
            *dst.qw++ = area->prim_tag;
            do {
                EE_PREFETCH(0, src.vert + 1);
                screen = gfx_work_buffer + src.vert->vert_index;
                Model_CopyEnvironmentVertexInline(dst.strip_vert, screen, src.vert->norm_index, 0);
                clip_history = ((clip_history << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                if (clip_history != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }

                dst.strip_vert->st.word = src.vert->st.word;
                dst.strip_vert->q = 1.0f;
                src.vert++;
                dst.strip_vert++;
            } while (--tri_count != 0);

            if (first) {
                first = 0;
                sceGsSyncPath(0, 0);
            }

            strip = src.head;
            GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                    dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);

        if (model->bones[i].environment_mapped) {
            strip_count = SPR_GIF_AREA->current_part->strip_count;
            strip = SPR_GIF_AREA->current_part->strips;
            do {
                tri_count = strip->tri_count;
                dst.qw = gif_packet_bufs[gif_packet_index];
                area->prim_tag.words[0] = tri_count | 0x8000;
                *dst.qw++ = area->tex_tag;
                dst.pair[1].data = 0x8007CC05DD31F240ULL;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[0].data = 0x60;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                clip_history = 0;
                dst.pair[2].data = 0;
                src.head = strip + 1;
                dst.pair += 3;
                area->prim_tag.words[1] = ((strip->prim & 0x7FF) << 15) | 0x31204000;
                *dst.qw++ = area->prim_tag;
                do {
                    EE_PREFETCH(0, src.vert + 1);
                    screen = gfx_work_buffer + src.vert->vert_index;
                    Model_CopyEnvironmentVertexInline(
                            dst.strip_vert, screen, src.vert->norm_index, 1);
                    dst.strip_vert->xyz[2] += 2000;
                    alpha = dst.strip_vert->xyz[3];
                    clip_history = ((clip_history << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                    dst.strip_vert->rgbaq[3] = alpha >> 5;
                    if (clip_history != 0) {
                        dst.strip_vert->xyz[3] = alpha | 0x8000;
                    }

                    dst.strip_vert++;
                    src.vert++;
                } while (--tri_count != 0);

                strip = src.head;
                GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                        dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
            } while (--strip_count != 0);
        }
    }
}

void Bone_TransformChildren(Bone *bone) {
    if (bone->child != NULL) {
        VU0_LOAD_MATRIX(bone->mat);
        bone = bone->child;
        VU0_MATRIX_MULTIPLY_IN_PLACE(bone->mat);
        while (bone->sibling != NULL) {
            bone = bone->sibling;
            VU0_MATRIX_MULTIPLY_IN_PLACE(bone->mat);
        }
    }
}
