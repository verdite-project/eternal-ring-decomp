/* See func_00104D48.headers.diff for the shared graphics declarations. */
#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game_work.h"
#include "gs_reg.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"

#define CLIP_SCREEN_VERTEX(v, z_limit)                                          \
    if ((u32)(v).pos_z > (z_limit) || (((v).pos_x | (v).pos_y) & 0xFFFF0000)) { \
        (v).pad |= 0x8000;                                                      \
        clipped++;                                                              \
    } else {                                                                    \
        if ((v).pad < 0) {                                                      \
            (v).pad = 0;                                                        \
        } else if ((v).pad > 0xFF0) {                                           \
            (v).pad = 0xFF0;                                                    \
        }                                                                       \
        if ((v).pos_x < 0x6A20 || (v).pos_x > 0x95E0 || (v).pos_y < 0x76A0 ||   \
                (v).pos_y > 0x8960) {                                           \
            clipped++;                                                          \
        }                                                                       \
    }

void func_00104D48(ModelInstance *model, s32 unused_mode) {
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
    s32 adc;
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
    /* The light builder has an implicit integer result in this caller. */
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
                    CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
                    screen++;
                    source.vec++;
                }
            }

            n = vert_count - link->vert_count;
            VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[i].mat);
            vert_count = n;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, source.vec + 3);
                Vu0_ProjectToScreenFog3(
                        &screen[0], &screen[1], &screen[2], source.vec[0], source.vec[1], source.vec[2]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
                CLIP_SCREEN_VERTEX(screen[1], 0xFFFFFF);
                CLIP_SCREEN_VERTEX(screen[2], 0xFFFFFF);
                screen += 3;
                source.vec += 3;
            }

            for (n = vert_count % 3 - 1; n != -1; n--) {
                Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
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
                adc = 0;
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
                    screen = &gfx_work_buffer[src.vert->vert_index];
                    VU0_COPY_COLORED_STRIP_VERTEX(
                            dst.strip_vert, screen, &model_lit_colors[src.vert->norm_index]);
                    adc = ((adc << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                    if (adc != 0) {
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
                    CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
                    screen++;
                    source.vec++;
                }
            }

            n = vert_count - link->vert_count;
            VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[i].mat);
            vert_count = n;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, source.vec + 3);
                Vu0_ProjectToScreenFog3(
                        &screen[0], &screen[1], &screen[2], source.vec[0], source.vec[1], source.vec[2]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFF0);
                CLIP_SCREEN_VERTEX(screen[1], 0xFFFFF0);
                CLIP_SCREEN_VERTEX(screen[2], 0xFFFFF0);
                screen += 3;
                source.vec += 3;
            }

            for (n = vert_count % 3 - 1; n != -1; n--) {
                Vu0_ProjectToScreenFog(&screen[0], source.vec[0]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFF0);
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
                adc = 0;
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
                do {
                    current = src.vert;
                    EE_PREFETCH(0, current + 1);
                    screen = &SPR_SHADOW_VERTS[current->vert_index];
                    uv = &current->st;
                    VU0_LOAD_STRIP_VERTEX(screen, &lit.color[current->norm_index]);
                    /* Reading ST through the cursor keeps its address separate from the load. */
                    src.st = uv;
                    st = *src.st;
                    VU0_STORE_STRIP_VERTEX_ST(dst.strip_vert);
                    dst.strip_vert->st = st;
                    src.vert = current;
                    adc = ((adc << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                    if (adc != 0) {
                        dst.strip_vert->xyz[3] |= 0x8000;
                    }

                    dst.strip_vert->q = 1.0f;
                    src.vert++;
                    dst.strip_vert++;
                } while (--tri_count != 0);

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
