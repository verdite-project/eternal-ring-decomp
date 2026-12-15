#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "gs_reg.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"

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

INCLUDE_ASM(func_00104D48);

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

INCLUDE_ASM(func_00106A38);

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
