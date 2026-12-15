/* See func_00109FD8.headers.diff for the shared graphics declarations. */
#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "gs_reg.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/ring.h"
#include "game/math.h"
#include "sdk/libgraph.h"
#include "sdk/math.h"
#include "sdk/libvu0.h"

void func_00106A38(ModelInstance *model, s32 unused_mode, u64 unused_tex0) {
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
    sceVu0FVECTOR *environment;
    u16 norm_index;
    s32 n;
    s32 w;
    s32 alpha;
    f32 d0, d1, d2;
    f32 factor;
    f32 x0, y0, x1, y1, x2, y2;
    ModelStripHeader *strip;
    ModelStripCursor src;
    ModelStripVertex *current;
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

        /* Reading through the table pointer keeps the part load ahead of the OP2 link. */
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
            Vu0_ProjectToScreenFog3(
                    &screen[0], &screen[1], &screen[2], source.vec[0], source.vec[1], source.vec[2]);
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
                d0 = eye[0] * source.vec[0][0] + eye[1] * source.vec[0][1] + eye[2] * source.vec[0][2];
                d1 = eye[0] * source.vec[1][0] + eye[1] * source.vec[1][1] + eye[2] * source.vec[1][2];
                d2 = eye[0] * source.vec[2][0] + eye[1] * source.vec[2][1] + eye[2] * source.vec[2][2];
                d0 += d0;
                d1 += d1;
                d2 += d2;
                reflected = refl;
                VU0_REFLECT3(reflected, &source.vec[0], &source.vec[1], &source.vec[2], d0, d1, d2, 1.0f, eye);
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
                factor = eye[0] * source.vec[0][0] + eye[1] * source.vec[0][1] + eye[2] * source.vec[0][2];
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
            environment = ring_menu_storage.projected_uv;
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
                current = src.vert;
                norm_index = current->norm_index;
                screen = gfx_work_buffer + current->vert_index;
                /* Keep the packed ST address in the cursor until the texture copy. */
                src.st = &current->st;
                VU0_COPY_SKY_VERTEX(dst.strip_vert, screen, &model_lit_colors[norm_index]);
                clip_history = ((clip_history << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                if (clip_history != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }

                dst.strip_vert->st.word = src.st->word;
                dst.strip_vert->q = 1.0f;
                src.vert = current + 1;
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
                    VU0_COPY_ENV_VERTEX(dst.strip_vert, screen, &model_lit_colors[src.vert->norm_index],
                            environment + src.vert->norm_index);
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
