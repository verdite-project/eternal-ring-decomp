#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "gs_reg.h"
#include "game/core.h"
#include "game/display.h"
#include "sdk/eekernel.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"
#include "game/ring.h"

void Model_DrawTexturedStrips(ModelInstance *model, f32 *color) {
    sceVu0IVECTOR color_int;
    GifQword tag;
    SprGifArea *area;
    s32 i;
    SpriteVertex *screen;
    sceVu0FVECTOR *point;
    s32 n;
    ModelStripCursor strip;
    ModelStripCursor src;
    GifCursor dst;
    GifQword **buffers;
    s32 strip_count;
    s32 tri_count;
    s32 clip_history;
    s32 clip_flags;
    const u64 *texture;

    buffers = gif_packet_bufs;
    area = SPR_GIF_AREA;
    Vector_ToInt(color_int, color);
    tag.words[2] = 0x412;
    tag.words[3] = 0;
    area->tex_tag.words[0] = 0x8003;
    area->tex_tag.words[1] = 0x10004000;
    area->tex_tag.words[2] = 0xE;
    area->tex_tag.words[3] = 0;
    for (i = 0; i < model->part_count; i++) {
        if (model->bones[i].hidden) {
            continue;
        }

        /* The store uses a fixed address while the later reads share a base. */
        *&SPR_GIF_AREA->current_part = &model->part_defs[i];
        Matrix_Multiply(SPR_GIF_AREA->matrix, model->view_mat, model->bones[i].mat);
        Vu0_LoadMatrix(SPR_GIF_AREA->matrix);
        SPR_GIF_AREA->vert_count = SPR_GIF_AREA->current_part->vert_count;
        SPR_GIF_AREA->norm_count = SPR_GIF_AREA->current_part->norm_count;
        point = SPR_GIF_AREA->current_part->verts;
        screen = gfx_work_buffer;
        n = SPR_GIF_AREA->vert_count / 3;
        do {
            Vu0_ProjectToScreen3(&screen[0], &screen[1], &screen[2], point[0], point[1], point[2]);
            clip_flags = screen[0].pad;
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                clip_flags |= 0x8000;
            }

            screen[0].pad = clip_flags;
            clip_flags = screen[1].pad;
            if ((u32)screen[1].pos_z > 0xFFFFFF ||
                    ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                clip_flags |= 0x8000;
            }

            screen[1].pad = clip_flags;
            clip_flags = screen[2].pad;
            if ((u32)screen[2].pos_z > 0xFFFFFF ||
                    ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                clip_flags |= 0x8000;
            }

            screen[2].pad = clip_flags;
            point += 3;
            screen += 3;
        } while (--n != 0);

        for (n = SPR_GIF_AREA->vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen(screen, point[0]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
            }

            screen++;
            point++;
        }

        strip_count = SPR_GIF_AREA->current_part->strip_count;
        strip.head = SPR_GIF_AREA->current_part->strips;
        do {
            /* A word pointer keeps the texture load separate from the cached value. */
            texture = &strip.head->tex0.word;
            dst.qw = buffers[gif_packet_index];
            tri_count = strip.head->tri_count;
            clip_history = 0;
            tag.words[0] = tri_count | 0x8000;
            src.head = strip.head + 1;
            if (model_strip_tex0 != *texture) {
                *dst.qw++ = area->tex_tag;
                dst.pair[1].data = *texture;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[0].data = strip.head->tex1;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                dst.pair[2].data = 0;
                dst.pair += 3;
                model_strip_tex0 = *texture;
            }

            tag.words[1] =
                    ((((strip.head->prim & 0x7FF) << 15) | 0x30004000) & 0xFFEFFFFF) | 0x1000000;
            *dst.qw++ = tag;
            VU0_LOAD_STRIP_COLOR(color_int);
            do {
                screen = &gfx_work_buffer[src.vert->vert_index];
                VU0_COPY_STRIP_VERTEX(dst.strip_vert, screen);
                clip_history = ((clip_history << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                if (clip_history != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }

                dst.strip_vert->st.word = src.vert->st.word;
                dst.strip_vert->q = 1.0f;
                src.vert++;
                dst.strip_vert++;
            } while (--tri_count != 0);

            strip.vert = src.vert;
            GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                    dst.qw - gif_packet_bufs[gif_packet_index]);
            /* Refreshing the table here keeps its send address live across the strips. */
            buffers = gif_packet_bufs;
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);
    }
}

void Model_DrawOpaqueTexturedStrips(ModelInstance *model, f32 *color) {
    sceVu0IVECTOR color_int;
    GifQword tag;
    SprGifArea *area;
    s32 i;
    SpriteVertex *screen;
    sceVu0FVECTOR *point;
    s32 n;
    ModelStripCursor strip;
    ModelStripCursor src;
    GifCursor dst;
    GifQword **buffers;
    s32 strip_count;
    s32 tri_count;
    s32 clip_history;
    s32 clip_flags;
    const u64 *texture;

    buffers = gif_packet_bufs;
    area = SPR_GIF_AREA;
    Vector_ToInt(color_int, color);
    tag.words[2] = 0x412;
    tag.words[3] = 0;
    area->tex_tag.words[0] = 0x8003;
    area->tex_tag.words[1] = 0x10004000;
    area->tex_tag.words[2] = 0xE;
    area->tex_tag.words[3] = 0;
    for (i = 0; i < model->part_count; i++) {
        if (model->bones[i].hidden) {
            continue;
        }

        /* The store uses a fixed address while the later reads share a base. */
        *&SPR_GIF_AREA->current_part = &model->part_defs[i];
        Matrix_Multiply(SPR_GIF_AREA->matrix, model->view_mat, model->bones[i].mat);
        Vu0_LoadMatrix(SPR_GIF_AREA->matrix);
        SPR_GIF_AREA->vert_count = SPR_GIF_AREA->current_part->vert_count;
        SPR_GIF_AREA->norm_count = SPR_GIF_AREA->current_part->norm_count;
        point = SPR_GIF_AREA->current_part->verts;
        screen = gfx_work_buffer;
        n = SPR_GIF_AREA->vert_count / 3;
        do {
            Vu0_ProjectToScreen3(&screen[0], &screen[1], &screen[2], point[0], point[1], point[2]);
            clip_flags = screen[0].pad;
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                clip_flags |= 0x8000;
            }

            screen[0].pad = clip_flags;
            clip_flags = screen[1].pad;
            if ((u32)screen[1].pos_z > 0xFFFFFF ||
                    ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                clip_flags |= 0x8000;
            }

            screen[1].pad = clip_flags;
            clip_flags = screen[2].pad;
            if ((u32)screen[2].pos_z > 0xFFFFFF ||
                    ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                clip_flags |= 0x8000;
            }

            screen[2].pad = clip_flags;
            point += 3;
            screen += 3;
        } while (--n != 0);

        for (n = SPR_GIF_AREA->vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen(screen, point[0]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
            }

            screen++;
            point++;
        }

        strip_count = SPR_GIF_AREA->current_part->strip_count;
        strip.head = SPR_GIF_AREA->current_part->strips;
        do {
            /* A word pointer keeps the texture load separate from the cached value. */
            texture = &strip.head->tex0.word;
            dst.qw = buffers[gif_packet_index];
            tri_count = strip.head->tri_count;
            clip_history = 0;
            tag.words[0] = tri_count | 0x8000;
            src.head = strip.head + 1;
            if (model_strip_tex0 != *texture) {
                *dst.qw++ = area->tex_tag;
                dst.pair[1].data = *texture;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[0].data = strip.head->tex1;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                dst.pair[2].data = 0;
                dst.pair += 3;
                model_strip_tex0 = *texture;
            }

            tag.words[1] =
                    ((((strip.head->prim & 0x7FF) << 15) | 0x30004000) & 0xFFCFFFFF) | 0x1000000;
            *dst.qw++ = tag;
            VU0_LOAD_STRIP_COLOR(color_int);
            do {
                screen = &gfx_work_buffer[src.vert->vert_index];
                VU0_COPY_STRIP_VERTEX(dst.strip_vert, screen);
                clip_history = ((clip_history << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                if (clip_history != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }

                dst.strip_vert->st.word = src.vert->st.word;
                dst.strip_vert->q = 1.0f;
                src.vert++;
                dst.strip_vert++;
            } while (--tri_count != 0);

            strip.vert = src.vert;
            GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                    dst.qw - gif_packet_bufs[gif_packet_index]);
            /* Refreshing the table here keeps its send address live across the strips. */
            buffers = gif_packet_bufs;
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);
    }
}

void Model_DrawFoggedStrips(ModelInstance *model, f32 *color) {
    sceVu0IVECTOR color_int;
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    GifQword tex_tag;
    /* Retail reserves a matrix between the GIF tags without reading it. */
    sceVu0FMATRIX unused;
    GifQword tag;
    s32 i;
    ModelPartDef *part;
    SpriteVertex *screen;
    sceVu0FVECTOR *point;
    s32 vert_count;
    s32 count;
    s32 near;
    s32 clipped;
    ModelStripCursor strip;
    ModelStripCursor src;
    GifCursor dst;
    s32 strip_count;
    s32 remaining;
    s32 clip_history;
    uptr positions;
    f32 q;
    GifQword **bufs;

    (void)unused;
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

        part = &model->part_defs[i];
        VU0_LOAD_MATRIX_PRODUCT(model->view_mat, model->bones[i].mat);
        vert_count = part->vert_count;
        point = part->verts;
        screen = SPR_SHADOW_VERTS;
        near = 0;
        clipped = 2;
        count = vert_count / 3;
        do {
            EE_PREFETCH(0, point + 3);
            Vu0_ProjectToScreenFog3(
                    &screen[0], &screen[1], &screen[2], point[0], point[1], point[2]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
                clipped++;
            } else if (screen[0].pad < 0) {
                screen[0].pad = 0;
                near++;
            } else if (screen[0].pad > 0xFF0) {
                screen[0].pad = 0xFF0;
            }

            if ((u32)screen[1].pos_z > 0xFFFFFF ||
                    ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                screen[1].pad |= 0x8000;
                clipped++;
            } else if (screen[1].pad < 0) {
                screen[1].pad = 0;
                near++;
            } else if (screen[1].pad > 0xFF0) {
                screen[1].pad = 0xFF0;
            }

            if ((u32)screen[2].pos_z > 0xFFFFFF ||
                    ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                screen[2].pad |= 0x8000;
                clipped++;
            } else if (screen[2].pad < 0) {
                screen[2].pad = 0;
                near++;
            } else if (screen[2].pad > 0xFF0) {
                screen[2].pad = 0xFF0;
            }

            screen += 3;
            point += 3;
        } while (--count != 0);

        for (count = vert_count % 3 - 1; count != -1; count--) {
            Vu0_ProjectToScreenFog(&screen[0], point[0]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
                clipped++;
            } else if (screen[0].pad < 0) {
                screen[0].pad = 0;
                near++;
            } else if (screen[0].pad > 0xFF0) {
                screen[0].pad = 0xFF0;
            }

            screen++;
            point++;
        }

        if (near >= vert_count || clipped >= vert_count) {
            continue;
        }

        strip_count = part->strip_count;
        strip.head = part->strips;
        bufs = gif_packet_bufs;
        do {
            dst.qw = bufs[gif_packet_index];
            clip_history = 0;
            if (model_strip_tex0 != strip.head->tex0.word) {
                *dst.qw++ = tex_tag;
                dst.pair[1].data = strip.head->tex0.word;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[0].data = strip.head->tex1;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[2].data = 0;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                dst.pair += 3;
                model_strip_tex0 = strip.head->tex0.word;
            }

            remaining = strip.head->tri_count;
            tag.words[0] = remaining | 0x8000;
            tag.words[1] = ((strip.head->prim & 0x7FF) << 15) | 0x30004000 | 0x1100000;
            src.head = strip.head + 1;
            *dst.qw++ = tag;
            VU0_LOAD_STRIP_COLOR(color_int);
            positions = SPR_VERTEX_BASE;
            q = 1.0f;
            MODEL_WRITE_FOG_STRIP(src, dst, remaining, positions, screen, q, clip_history);
            strip = src;
            GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                    dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);
    }
}

void Model_DrawOpaqueFoggedStrips(ModelInstance *model, f32 *color) {
    sceVu0IVECTOR color_int;
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    GifQword tex_tag;
    /* Retail reserves a matrix between the GIF tags without reading it. */
    sceVu0FMATRIX unused;
    GifQword tag;
    s32 i;
    ModelPartDef *part;
    SpriteVertex *screen;
    sceVu0FVECTOR *point;
    s32 vert_count;
    s32 count;
    s32 near;
    s32 clipped;
    ModelStripCursor strip;
    ModelStripCursor src;
    GifCursor dst;
    s32 strip_count;
    s32 remaining;
    s32 clip_history;
    uptr positions;
    f32 q;
    GifQword **bufs;

    (void)unused;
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

        part = &model->part_defs[i];
        VU0_LOAD_MATRIX_PRODUCT(model->view_mat, model->bones[i].mat);
        vert_count = part->vert_count;
        point = part->verts;
        screen = SPR_SHADOW_VERTS;
        near = 0;
        clipped = 2;
        count = vert_count / 3;
        do {
            EE_PREFETCH(0, point + 3);
            Vu0_ProjectToScreenFog3(
                    &screen[0], &screen[1], &screen[2], point[0], point[1], point[2]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
                clipped++;
            } else if (screen[0].pad < 0) {
                screen[0].pad = 0;
                near++;
            } else if (screen[0].pad > 0xFF0) {
                screen[0].pad = 0xFF0;
            }

            if ((u32)screen[1].pos_z > 0xFFFFFF ||
                    ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                screen[1].pad |= 0x8000;
                clipped++;
            } else if (screen[1].pad < 0) {
                screen[1].pad = 0;
                near++;
            } else if (screen[1].pad > 0xFF0) {
                screen[1].pad = 0xFF0;
            }

            if ((u32)screen[2].pos_z > 0xFFFFFF ||
                    ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                screen[2].pad |= 0x8000;
                clipped++;
            } else if (screen[2].pad < 0) {
                screen[2].pad = 0;
                near++;
            } else if (screen[2].pad > 0xFF0) {
                screen[2].pad = 0xFF0;
            }

            screen += 3;
            point += 3;
        } while (--count != 0);

        for (count = vert_count % 3 - 1; count != -1; count--) {
            Vu0_ProjectToScreenFog(&screen[0], point[0]);
            if ((u32)screen[0].pos_z > 0xFFFFFF ||
                    ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                screen[0].pad |= 0x8000;
                clipped++;
            } else if (screen[0].pad < 0) {
                screen[0].pad = 0;
                near++;
            } else if (screen[0].pad > 0xFF0) {
                screen[0].pad = 0xFF0;
            }

            screen++;
            point++;
        }

        if (near >= vert_count || clipped >= vert_count) {
            continue;
        }

        strip_count = part->strip_count;
        strip.head = part->strips;
        bufs = gif_packet_bufs;
        do {
            dst.qw = bufs[gif_packet_index];
            clip_history = 0;
            if (model_strip_tex0 != strip.head->tex0.word) {
                *dst.qw++ = tex_tag;
                dst.pair[1].data = strip.head->tex0.word;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[0].data = strip.head->tex1;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[2].data = 0;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                dst.pair += 3;
                model_strip_tex0 = strip.head->tex0.word;
            }

            remaining = strip.head->tri_count;
            tag.words[0] = remaining | 0x8000;
            tag.words[1] =
                    ((((strip.head->prim & 0x7FF) << 15) | 0x30004000) & 0xFFDFFFFF) | 0x1100000;
            src.head = strip.head + 1;
            *dst.qw++ = tag;
            VU0_LOAD_STRIP_COLOR(color_int);
            positions = SPR_VERTEX_BASE;
            q = 1.0f;
            MODEL_WRITE_FOG_STRIP(src, dst, remaining, positions, screen, q, clip_history);
            strip = src;
            GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                    dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);
    }
}

void Model_DrawSkyStrips(ModelInstance *model, s32 billboard) {
    Vec4 scaled_color = model_strip_default_color;
    sceVu0IVECTOR vertex_color = { 128, 128, 128, 255 };
    /* Retail reserves space for two vectors before the fog terms. */
    sceVu0FVECTOR unused[2];
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    sceVu0FMATRIX light_matrix;
    sceVu0FMATRIX color_matrix;
    GifQword vertex_tag;
    GifQword tex_tag;
    sceVu0FMATRIX mat;
    s32 first_strip;
    u32 fog_bit;
    u32 y_offset;
    ModelPartDef *part;
    sceVu0FVECTOR *point;
    sceVu0IVECTOR *screen;
    ModelStripCursor strip;
    ModelStripCursor src;
    GifCursor dst;
    s32 i;
    s32 point_count;
    s32 remaining;
    u32 clip_history;
    u32 prim;
    const u64 *tex0;
    s32 strip_count;
    s32 strip_vertices;

    (void)unused;
    first_strip = 1;
    fog_bit = 0x100000;
    Texture_SendTexFlush();
    Vector_Scale(scaled_color.vec, entity_color_matrix.m[3], 255.0f);
    Vector_ToInt(vertex_color, scaled_color.vec);
    if (stage_control->settings.unk_61 == 0) {
        fog_bit = 0;
    }

    y_offset = 0U - ((u32)stage_params[current_stage_id].sky_y_offset << 4);
    if (billboard) {
        ModelXform_BuildSkyBillboardMatrix(model, model->rot, model->scale);
    }

    for (i = 0; i < model->part_count; i++) {
        /* The matrix builder has an implicit integer result in this caller. */
        CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                model, &model->bones[i], model->bones[i].mat);
    }

    vertex_tag.words[2] = 0x412;
    tex_tag.words[0] = 0x8005;
    tex_tag.words[1] = 0x10004000;
    tex_tag.words[2] = 0xE;
    tex_tag.words[3] = 0;
    vertex_tag.words[3] = 0;
    fog_near[3] = stage_control->settings.fog_near;
    fog_far[3] = stage_control->settings.fog_far;
    LightMatrix_BuildScaled(model, light_matrix, color_matrix);
    Vu0_LoadFogTerms(fog_near, fog_far);
    for (i = 0; i < model->part_count; i++) {
        part = &model->part_defs[i];
        point_count = part->vert_count;
        point = part->verts;
        Matrix_Multiply(mat, model->view_mat, model->bones[i].mat);
        mat[3][2] = 65536.0f;
        Vu0_LoadMatrix(mat);
        screen = SPR_SCREEN_VERTS;
        remaining = point_count / 3 - 1;
        while (remaining != -1) {
            Vu0_ProjectToScreen3(screen[0], screen[1], screen[2], point[0], point[1], point[2]);
            screen[0][1] += y_offset;
            screen[1][1] += y_offset;
            screen[2][1] += y_offset;
            screen[0][3] =
                    8192.0f - (point[0][0] * point[0][0] + point[0][1] * point[0][1]) * 0.125f;
            screen[1][3] =
                    8192.0f - (point[1][0] * point[1][0] + point[1][1] * point[1][1]) * 0.125f;
            screen[2][3] =
                    8192.0f - (point[2][0] * point[2][0] + point[2][1] * point[2][1]) * 0.125f;
            if (screen[0][3] < 0) {
                screen[0][3] = 0;
            } else if (screen[0][3] > 0xFF0) {
                screen[0][3] = 0xFF0;
            }

            screen[0][3] =
                    ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000))
                            ? screen[0][3] | 0x8000
                            : screen[0][3];
            if (screen[1][3] < 0) {
                screen[1][3] = 0;
            } else if (screen[1][3] > 0xFF0) {
                screen[1][3] = 0xFF0;
            }

            screen[1][3] =
                    ((u32)screen[1][2] > 0xFFFFFF || ((screen[1][0] | screen[1][1]) & 0xFFFF0000))
                            ? screen[1][3] | 0x8000
                            : screen[1][3];
            if (screen[2][3] < 0) {
                screen[2][3] = 0;
            } else if (screen[2][3] > 0xFF0) {
                screen[2][3] = 0xFF0;
            }

            screen[2][3] =
                    ((u32)screen[2][2] > 0xFFFFFF || ((screen[2][0] | screen[2][1]) & 0xFFFF0000))
                            ? screen[2][3] | 0x8000
                            : screen[2][3];
            point += 3;
            screen += 3;
            remaining--;
        }

        remaining = point_count % 3 - 1;
        while (remaining != -1) {
            Vu0_ProjectToScreen(screen[0], point[0]);
            screen[0][3] =
                    8192.0f - (point[0][0] * point[0][0] + point[0][1] * point[0][1]) * 0.125f;
            if (screen[0][3] < 0) {
                screen[0][3] = 0;
            } else if (screen[0][3] > 0xFF0) {
                screen[0][3] = 0xFF0;
            }

            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                screen[0][3] |= 0x8000;
            }

            screen++;
            remaining--;
            point++;
        }

        strip_count = part->strip_count;
        strip.head = part->strips;
        prim = fog_bit | 0x30004000;
        do {
            clip_history = 0;
            /* A separate strip countdown changes the lifetime of the colour address. */
            remaining = strip_count - 1;
            dst.qw = gif_packet_bufs[gif_packet_index];
            src.head = strip.head + 1;
            strip_vertices = strip.head->tri_count;
            vertex_tag.words[0] = strip_vertices | 0x8000;
            *dst.qw++ = tex_tag;
            tex0 = &strip.head->tex0.word;
            dst.pair[1].data = *tex0;
            dst.pair[1].reg = GS_REG_TEX0_1;
            dst.pair[0].data = strip.head->tex1;
            dst.pair[0].reg = GS_REG_TEX1_1;
            dst.pair[2].data = 0;
            dst.pair[2].reg = GS_REG_CLAMP_1;
            dst.pair += 3;
            dst.pair[0].data = 4;
            dst.pair[0].reg = GS_REG_TEXCLUT;
            dst.pair[1].data = *tex0;
            dst.pair[1].reg = GS_REG_TEX2_1;
            dst.pair += 2;
            vertex_tag.words[1] = ((strip.head->prim & 0x7FF) << 15) | prim;
            *dst.qw++ = vertex_tag;
            do {
                screen = &SPR_SCREEN_VERTS[src.vert->vert_index];
                VU0_COPY_SKY_VERTEX(dst.strip_vert, screen, vertex_color);
                clip_history = ((clip_history << 1) & 7) | ((screen[0][3] & 0x8000) >> 15);
                if (clip_history != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }

                dst.strip_vert->st.word = src.vert->st.word;
                dst.strip_vert->q = 1.0f;
                dst.strip_vert->rgbaq[3] = 0x80;
                src.vert++;
                dst.strip_vert++;
            } while (--strip_vertices != 0);

            strip = src;
            if (first_strip) {
                first_strip = 0;
                sceGsSyncPath(0, 0);
            }

            GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                    dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
            strip_count = remaining;
        } while (strip_count != 0);
    }
}

static inline f32 ModelShadow_WrapAngleInline(f32 angle) {
    angle += PI;
    angle -= (s32)(angle / TWO_PI) * TWO_PI;

    return angle - PI;
}

void ModelShadow_ProjectOntoSurface(ModelInstance *surface, ModelInstance *caster, f32 scale) {
    sceVu0FMATRIX shadow;
    sceVu0FMATRIX bone;
    sceVu0FVECTOR delta;
    sceVu0IVECTOR color = { 255, 255, 255, 128 };
    sceVu0FMATRIX shadow_bone;
    GifQword tag;
    GifQword tex_tag;
    s32 first;
    s32 i;
    f32 range;
    f32 inv_size;
    GifQword *start;
    GifCursor dst;
    ModelPartDef *part;
    s32 vert_count;
    s32 n;
    s32 clipped;
    SpriteVertex *screen;
    sceVu0FVECTOR *point;
    sceVu0FVECTOR *uv;
    Bone *bones;
    sceVu0FVECTOR *verts;
    f32 q;
    f32 u;
    f32 v;
    ModelStripCursor strip;
    ModelStripCursor src;
    s32 strip_count;
    s32 tri_count;
    s32 adc;

    i = 0;
    inv_size = 1.0f / (scale * 100.0f);
    range = caster->radius + 600.0f;
    scale = scale * 50.0f;
    first = 1;
    range = range * range;
    tag.words[1] = 0x302A4000;
    tag.words[2] = 0x412;
    tex_tag.words[0] = 0x8003;
    tex_tag.words[1] = 0x10004000;
    tex_tag.words[2] = 0xE;
    tag.words[3] = 0;
    tex_tag.words[3] = 0;
    for (; i < surface->part_count; i++) {
        sceVu0CopyMatrix(bone, surface->bones[i].mat);
        Vector_Subtract(delta, bone[3], caster->pos);
        if (range < delta[0] * delta[0] + delta[2] * delta[2]) {
            continue;
        }

        if (first) {
            first = 0;
            start = gif_packet_bufs[gif_packet_index];
            *start = tex_tag;
            dst.qw = start + 1;
            dst.pair[1].data = 0x8007F40599307840ULL;
            dst.pair[1].reg = GS_REG_TEX0_1;
            dst.pair[0].data = 0x60;
            dst.pair[0].reg = GS_REG_TEX1_1;
            dst.pair[2].data = 5;
            dst.pair[2].reg = GS_REG_CLAMP_1;
            GifDma_SendSprChain((uptr)start, 4);
            gif_packet_index = gif_packet_index == 0;
            start = gif_packet_bufs[gif_packet_index];
            dst.qw = start;
            sceVu0RotMatrixY(
                    shadow, identity_matrix, ModelShadow_WrapAngleInline(caster->bones[1].rot[1]));
            sceVu0TransMatrix(shadow, shadow, caster->bones[1].local_pos);
            Matrix_Multiply(shadow, caster->world_mat, shadow);
            sceVu0InversMatrix(shadow, shadow);
        }

        part = &surface->part_defs[i];
        Matrix_Multiply(bone, world_view_matrix, bone);
        vert_count = part->vert_count;
        bone[3][2] += 1000000.0f;
        if (vert_count >= 512) {
            clipped = 2;
            screen = gfx_work_buffer;
            point = part->verts;
            Vu0_LoadMatrix(bone);
            uv = ring_menu_storage.projected_uv;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                VU0_PROJECT_Q3(&screen[0], &screen[1], &screen[2], &point[0], &point[1], &point[2],
                        &uv[0], &uv[1], &uv[2]);
                if ((u32)screen[0].pos_z > 0xFFFFFF ||
                        ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                    screen[0].pad |= 0x8000;
                } else if (screen[0].pad < 0) {
                    screen[0].pad = 0;
                } else if (screen[0].pad > 0xFF0) {
                    screen[0].pad = 0xFF0;
                }

                if ((u32)screen[1].pos_z > 0xFFFFFF ||
                        ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                    screen[1].pad |= 0x8000;
                } else if (screen[1].pad < 0) {
                    screen[1].pad = 0;
                } else if (screen[1].pad > 0xFF0) {
                    screen[1].pad = 0xFF0;
                }

                if ((u32)screen[2].pos_z > 0xFFFFFF ||
                        ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                    screen[2].pad |= 0x8000;
                } else if (screen[2].pad < 0) {
                    screen[2].pad = 0;
                } else if (screen[2].pad > 0xFF0) {
                    screen[2].pad = 0xFF0;
                }

                screen += 3;
                point += 3;
                uv += 3;
            }

            bones = surface->bones;
            for (n = vert_count % 3 - 1; n != -1; n--) {
                VU0_PROJECT_Q(screen, point, uv);
                if ((u32)screen[0].pos_z > 0xFFFFFF ||
                        ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                    screen[0].pad |= 0x8000;
                } else if (screen[0].pad < 0) {
                    screen[0].pad = 0;
                } else if (screen[0].pad > 0xFF0) {
                    screen[0].pad = 0xFF0;
                }

                screen++;
                point++;
                uv++;
            }

            Matrix_Multiply(shadow_bone, shadow, bones[i].mat);
            uv = ring_menu_storage.projected_uv;
            screen = gfx_work_buffer;
            point = part->verts;
            Vu0_LoadMatrix(shadow_bone);
            for (n = vert_count - 1; n != -1; n--) {
                if (screen[0].pad & 0x8000) {
                    uv++;
                    point++;
                    screen++;
                    clipped++;
                    continue;
                }

                q = uv[0][3];
                VU0_TRANSFORM_SHADOW_VERTEX(uv, point);
                u = (uv[0][0] + scale) * inv_size;
                v = (uv[0][2] + scale) * inv_size;
                uv[0][2] = q;
                uv[0][0] = u * q;
                uv[0][1] = v * q;
                if (u < -1.0f || u > 2.0f || v < -1.0f || v > 2.0f) {
                    screen[0].pad |= 0x8000;
                    clipped++;
                }

                uv++;
                point++;
                screen++;
            }

            if (clipped < vert_count) {
                strip_count = part->strip_count;
                strip.head = part->strips;
                dst.qw = gif_packet_bufs[gif_packet_index];
                *dst.qw++ = tex_tag;
                dst.pair[1].data = 0x8007F40599307840ULL;
                dst.pair[1].reg = GS_REG_TEX0_1;
                dst.pair[0].data = 0x60;
                dst.pair[0].reg = GS_REG_TEX1_1;
                dst.pair[2].data = 5;
                dst.pair[2].reg = GS_REG_CLAMP_1;
                dst.pair += 3;
                do {
                    tri_count = strip.head->tri_count;
                    src.head = strip.head + 1;
                    adc = 0;
                    tag.words[0] = tri_count | 0x8000;
                    *dst.qw++ = tag;
                    VU0_LOAD_STRIP_COLOR(color);
                    do {
                        EE_PREFETCH(0, src.vert + 1);
                        uv = ring_menu_storage.projected_uv + src.vert->vert_index;
                        screen = gfx_work_buffer + src.vert->vert_index;
                        VU0_COPY_TEXTURED_SHADOW_VERTEX(dst.strip_vert, screen, uv);
                        adc = ((adc << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                        if (adc != 0) {
                            dst.strip_vert->xyz[3] |= 0x8000;
                        }

                        dst.strip_vert++;
                        src.vert++;
                    } while (--tri_count != 0);

                    strip = src;
                    GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                            dst.qw - gif_packet_bufs[gif_packet_index]);
                    gif_packet_index = gif_packet_index == 0;
                    dst.qw = gif_packet_bufs[gif_packet_index];
                } while (--strip_count != 0);
            }
        } else {
            screen = SPR_SHADOW_VERTS;
            clipped = 2;
            point = part->verts;
            Vu0_LoadMatrix(bone);
            uv = ring_menu_storage.projected_uv;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                VU0_PROJECT_Q3(&screen[0], &screen[1], &screen[2], &point[0], &point[1], &point[2],
                        &uv[0], &uv[1], &uv[2]);
                if ((u32)screen[0].pos_z > 0xFFFFFF ||
                        ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                    screen[0].pad |= 0x8000;
                } else if (screen[0].pad < 0) {
                    screen[0].pad = 0;
                } else if (screen[0].pad > 0xFF0) {
                    screen[0].pad = 0xFF0;
                }

                if ((u32)screen[1].pos_z > 0xFFFFFF ||
                        ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                    screen[1].pad |= 0x8000;
                } else if (screen[1].pad < 0) {
                    screen[1].pad = 0;
                } else if (screen[1].pad > 0xFF0) {
                    screen[1].pad = 0xFF0;
                }

                if ((u32)screen[2].pos_z > 0xFFFFFF ||
                        ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                    screen[2].pad |= 0x8000;
                } else if (screen[2].pad < 0) {
                    screen[2].pad = 0;
                } else if (screen[2].pad > 0xFF0) {
                    screen[2].pad = 0xFF0;
                }

                screen += 3;
                point += 3;
                uv += 3;
            }

            bones = surface->bones;
            verts = part->verts;
            for (n = vert_count % 3 - 1; n != -1; n--) {
                VU0_PROJECT_Q(screen, point, uv);
                if ((u32)screen[0].pos_z > 0xFFFFFF ||
                        ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                    screen[0].pad |= 0x8000;
                } else if (screen[0].pad < 0) {
                    screen[0].pad = 0;
                } else if (screen[0].pad > 0xFF0) {
                    screen[0].pad = 0xFF0;
                }

                screen++;
                point++;
                uv++;
            }

            point = verts;
            uv = ring_menu_storage.projected_uv;
            screen = SPR_SHADOW_VERTS;
            VU0_LOAD_MATRIX_PRODUCT(shadow, bones[i].mat);
            for (n = vert_count - 1; n != -1; n--) {
                if (screen[0].pad & 0x8000) {
                    uv++;
                    point++;
                    screen++;
                    clipped++;
                    continue;
                }

                q = uv[0][3];
                VU0_TRANSFORM_SHADOW_VERTEX(uv, point);
                u = (uv[0][0] + scale) * inv_size * q;
                v = (uv[0][2] + scale) * inv_size * q;
                if (u < -1.0f || u > 2.0f || v < -1.0f || v > 2.0f) {
                    screen[0].pad |= 0x8000;
                    clipped++;
                } else {
                    uv[0][0] = u;
                    uv[0][1] = v;
                    uv[0][2] = q;
                }

                uv++;
                point++;
                screen++;
            }

            if (clipped < vert_count) {
                strip_count = part->strip_count;
                strip.head = part->strips;
                VU0_LOAD_STRIP_COLOR(color);
                for (;;) {
                    tri_count = strip.head->tri_count;
                    src.head = strip.head + 1;
                    adc = 0;
                    tag.words[0] = tri_count | 0x8000;
                    *dst.qw++ = tag;
                    do {
                        EE_PREFETCH(0, src.vert + 1);
                        uv = ring_menu_storage.projected_uv + src.vert->vert_index;
                        screen = SPR_SHADOW_VERTS + src.vert->vert_index;
                        VU0_COPY_TEXTURED_SHADOW_VERTEX(dst.strip_vert, screen, uv);
                        adc = ((adc << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                        if (adc != 0) {
                            dst.strip_vert->xyz[3] |= 0x8000;
                        }

                        dst.strip_vert++;
                        src.vert++;
                    } while (--tri_count != 0);

                    strip = src;
                    if (strip_count != 1 &&
                            (uptr)dst.qw - (uptr)start +
                                            strip.head->tri_count * sizeof(GifStripVertex) <=
                                    0xFA0) {
                        strip_count--;
                        continue;
                    }

                    GifDma_SendSprChain((uptr)start, dst.qw - start);
                    gif_packet_index = gif_packet_index == 0;
                    start = gif_packet_bufs[gif_packet_index];
                    dst.qw = start;
                    if (--strip_count == 0) {
                        break;
                    }
                }
            }
        }
    }
}

static void DrawEnv_PutOffscreen(void);
static void DrawEnv_PutScreen(void);
static void Model_ProjectVertices(SpriteVertex *dst, sceVu0FVECTOR *src, s32 count);

void ModelShadow_DrawSilhouette(ModelInstance *model) {
    sceVu0IVECTOR color = { 0x20, 0x20, 0x20, 0x80 };
    GifQword tag;
    sceVu0FMATRIX mat;
    s32 bone_index;
    s32 part_index;
    ModelPartDef *part;
    ModelStripCursor strip;
    ModelStripCursor src;
    GifCursor dst;
    SpriteVertex *screen;
    s32 strip_count;
    s32 strip_vertices;
    s32 part_limit;

    DrawEnv_PutOffscreen();
    /* Retail calls both matrix builders without their void prototypes in scope. */
    CALL_UNPROTOTYPED(s32, ModelXform_BuildPlanarMatrix, (ModelInstance *))(model);
    for (bone_index = 0; bone_index < model->part_count; bone_index++) {
        CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                model, &model->bones[bone_index], model->bones[bone_index].mat);
    }

    sceVu0CopyMatrix(model->bones[1].mat, identity_matrix);
    if (model->render_flags & 1) {
        for (bone_index = 0; bone_index < model->part_count; bone_index++) {
            Bone_TransformChildren(&model->bones[bone_index]);
        }
    }

    tag.words[1] = 0x20024000;
    tag.words[2] = 0x41;
    tag.words[3] = 0;
    for (bone_index = 0; bone_index < model->part_count; bone_index++) {
        if (model->bones[bone_index].hidden) {
            continue;
        }

        /* Separate sentinel and vertex count locals change the bone lookup sequence. */
        part_limit = 0xFFFF;
        if (model->render_flags & 1) {
            part_index =
                    model->anim_bank->tracks[model->anim_bank->active_slot][bone_index].part_index;
            if (part_index == part_limit) {
                continue;
            }
        } else {
            part_index = bone_index;
        }

        part = &model->part_defs[part_index];
        Matrix_Multiply(mat, model->view_mat, model->bones[bone_index].mat);
        Vu0_LoadMatrix(mat);
        part_limit = part->vert_count;
        if (part_limit >= 512) {
            screen = gfx_work_buffer;
            Model_ProjectVertices(screen, part->verts, part_limit);
            strip_count = part->strip_count;
            strip.head = part->strips;
            VU0_LOAD_STRIP_COLOR(color);
            dst.qw = gif_packet_bufs[gif_packet_index];
            do {
                s32 strips_left = strip_count - 1;

                strip_vertices = strip.head->tri_count;
                tag.words[0] = strip_vertices | 0x8000;
                src.head = strip.head + 1;
                *dst.qw++ = tag;
                do {
                    EE_PREFETCH(0, src.vert + 1);
                    screen = &gfx_work_buffer[src.vert->vert_index];
                    VU0_COPY_FLAT_VERTEX(dst.point_vert, screen);
                    src.vert++;
                    dst.point_vert++;
                } while (--strip_vertices != 0);

                strip = src;
                GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                        dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
                dst.qw = gif_packet_bufs[gif_packet_index];
                strip_count = strips_left;
            } while (strip_count != 0);
        } else {
            Model_ProjectVertices(SPR_SHADOW_VERTS, part->verts, part_limit);
            strip_count = part->strip_count;
            strip.head = part->strips;
            VU0_LOAD_STRIP_COLOR(color);
            dst.qw = gif_packet_bufs[gif_packet_index];
            for (;;) {
                strip_vertices = strip.head->tri_count;
                tag.words[0] = strip_vertices | 0x8000;
                src.head = strip.head + 1;
                *dst.qw++ = tag;
                do {
                    EE_PREFETCH(0, src.vert + 1);
                    screen = &SPR_SHADOW_VERTS[src.vert->vert_index];
                    VU0_COPY_FLAT_VERTEX(dst.point_vert, screen);
                    src.vert++;
                    dst.point_vert++;
                } while (--strip_vertices != 0);

                strip = src;
                if (strip_count != 1 &&
                        ((uptr)dst.qw - (uptr)gif_packet_bufs[gif_packet_index] +
                                strip.head->tri_count * sizeof(GifPointVertex)) < 0xFF0) {
                    strip_count--;
                    continue;
                }

                GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                        dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
                dst.qw = gif_packet_bufs[gif_packet_index];
                if (--strip_count == 0) {
                    break;
                }
            }
        }
    }

    sceGsSyncPath(0, 0);
    DrawEnv_PutScreen();
}

static void DrawEnv_PutOffscreen(void) {
    GsDrawPacket packet;

    /* Retail calls the rectangle copies without the void prototype. */
    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 0, 0);
    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 64, 0);
    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 0, 64);
    CALL_UNPROTOTYPED(s32, GsVram_CopyRectReverse,
            (s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            0x3780, 2, 0, 0, 0, 64, 64, 0x3840, 2, 0, 64, 64);
    packet.tag[0] = 0x8008;
    packet.tag[1] = 0x10000000;
    packet.tag[2] = 0xE;
    packet.tag[3] = 0;
    sceGsSetDefDrawEnv(&packet.env, 0xA, 0x100, 0x80, 0, 0);
    packet.env.scissor = 0x7E000100FE0001;
    packet.env.frame = 0xA0401C2;
    FlushCache(0);
    sceGsPutDrawEnv(&packet);
}

static void DrawEnv_PutScreen(void) {
    GsDrawPacket packet;

    packet.tag[0] = 0x8008;
    packet.tag[1] = 0x10000000;
    packet.tag[2] = 0xE;
    packet.tag[3] = 0;
    packet.env = *(context1_buffer_half != 0 ? &game_dbuff.draw0 : &game_dbuff.draw1);
    FlushCache(0);
    sceGsPutDrawEnv(&packet);
}

static void Model_ProjectVertices(SpriteVertex *dst, sceVu0FVECTOR *src, s32 count) {
    s32 batch;
    s32 rem;

    batch = count / 3;
    do {
        EE_PREFETCH(0, src + 3);
        Vu0_ProjectToScreen3(dst, dst + 1, dst + 2, src, src + 1, src + 2);
        dst += 3;
        batch--;
        src += 3;
    } while (batch != 0);

    rem = count % 3;
    if (rem != 0) {
        batch = rem - 1;
        do {
            Vu0_ProjectToScreen(dst, src);
            dst++;
            batch--;
            src++;
        } while (batch != -1);
    }
}
