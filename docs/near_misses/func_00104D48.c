/*
 * func_00104D48 (0x104D48): near 117 of 1337 (aligned; the draft is 1333 long).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs func_00106230.headers.diff applied; the macros below belong in game/math.h.
 */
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

#define VU0_COPY_STRIP_VERTEX(vertex, screen, color) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"         \
                     "lqc2 $vf17, 0x0(%2)\n"         \
                     "vnop\n"                        \
                     "vnop\n"                        \
                     "sqc2 $vf16, 0x20(%0)\n"        \
                     "sqc2 $vf17, 0x10(%0)\n"        \
            :                                        \
            : "r"(vertex), "r"(screen), "r"(color))

#define VU0_COPY_STRIP_VERTEX_ST(vertex, screen, color, st_src, tmp) \
    __asm__ volatile("lqc2 $vf16, 0x0(%2)\n"                         \
                     "lqc2 $vf17, 0x0(%3)\n"                         \
                     "ld %0, 0x0(%4)\n"                              \
                     "vnop\n"                                        \
                     "sqc2 $vf16, 0x20(%1)\n"                        \
                     "sqc2 $vf17, 0x10(%1)\n"                        \
                     "sd %0, 0x0(%1)\n"                              \
            : "=r"(tmp)                                              \
            : "r"(vertex), "r"(screen), "r"(color), "r"(st_src))

#define VU0_LOAD_MATRIX_PRODUCT(matrix, src)             \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"             \
                     "lqc2 $vf17, 0x10(%0)\n"            \
                     "lqc2 $vf18, 0x20(%0)\n"            \
                     "lqc2 $vf19, 0x30(%0)\n"            \
                     "lqc2 $vf22, 0x0(%1)\n"             \
                     "lqc2 $vf23, 0x10(%1)\n"            \
                     "lqc2 $vf24, 0x20(%1)\n"            \
                     "lqc2 $vf25, 0x30(%1)\n"            \
                     "vmulax.xyzw ACC, $vf16, $vf22x\n"  \
                     "vmadday.xyzw ACC, $vf17, $vf22y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf22z\n" \
                     "vmaddw.xyzw $vf1, $vf19, $vf22w\n" \
                     "vmulax.xyzw ACC, $vf16, $vf23x\n"  \
                     "vmadday.xyzw ACC, $vf17, $vf23y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf23z\n" \
                     "vmaddw.xyzw $vf2, $vf19, $vf23w\n" \
                     "vmulax.xyzw ACC, $vf16, $vf24x\n"  \
                     "vmadday.xyzw ACC, $vf17, $vf24y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf24z\n" \
                     "vmaddw.xyzw $vf3, $vf19, $vf24w\n" \
                     "vmulax.xyzw ACC, $vf16, $vf25x\n"  \
                     "vmadday.xyzw ACC, $vf17, $vf25y\n" \
                     "vmaddaz.xyzw ACC, $vf18, $vf25z\n" \
                     "vmaddw.xyzw $vf4, $vf19, $vf25w\n" \
            :                                            \
            : "r"(matrix), "r"(src))

#define VU0_LIGHT_COLORS3(normal0, normal1, normal2, color0, color1, color2) \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"                                 \
                     "lqc2 $vf17, 0x0(%1)\n"                                 \
                     "lqc2 $vf18, 0x0(%2)\n"                                 \
                     "lqc2 $vf19, 0x0(%3)\n"                                 \
                     "lqc2 $vf20, 0x0(%4)\n"                                 \
                     "lqc2 $vf21, 0x0(%5)\n"                                 \
                     "vmulax.xyzw ACC, $vf5, $vf16x\n"                       \
                     "vmadday.xyzw ACC, $vf6, $vf16y\n"                      \
                     "vmaddz.xyzw $vf16, $vf7, $vf16z\n"                     \
                     "vmulax.xyzw ACC, $vf5, $vf17x\n"                       \
                     "vmadday.xyzw ACC, $vf6, $vf17y\n"                      \
                     "vmaddz.xyzw $vf17, $vf7, $vf17z\n"                     \
                     "vmaxx.xyzw $vf16, $vf16, $vf0x\n"                      \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n"                       \
                     "vmadday.xyzw ACC, $vf6, $vf18y\n"                      \
                     "vmaddz.xyzw $vf18, $vf7, $vf18z\n"                     \
                     "vmaxx.xyzw $vf17, $vf17, $vf0x\n"                      \
                     "vmulax.xyzw ACC, $vf8, $vf16x\n"                       \
                     "vmadday.xyzw ACC, $vf9, $vf16y\n"                      \
                     "vmaxx.xyzw $vf18, $vf18, $vf0x\n"                      \
                     "vmaddaz.xyzw ACC, $vf10, $vf16z\n"                     \
                     "vmaddw.xyzw $vf16, $vf11, $vf0w\n"                     \
                     "vmulax.xyzw ACC, $vf8, $vf17x\n"                       \
                     "vmadday.xyzw ACC, $vf9, $vf17y\n"                      \
                     "vmaddaz.xyzw ACC, $vf10, $vf17z\n"                     \
                     "vmaddw.xyzw $vf17, $vf11, $vf0w\n"                     \
                     "vmul.xyzw $vf16, $vf16, $vf19\n"                       \
                     "vmulax.xyzw ACC, $vf8, $vf18x\n"                       \
                     "vmadday.xyzw ACC, $vf9, $vf18y\n"                      \
                     "vmaddaz.xyzw ACC, $vf10, $vf18z\n"                     \
                     "vmaddw.xyzw $vf18, $vf11, $vf0w\n"                     \
                     "vmul.xyzw $vf17, $vf17, $vf20\n"                       \
                     "vftoi0.xyzw $vf16, $vf16\n"                            \
                     "vnop\n"                                                \
                     "vmul.xyzw $vf18, $vf18, $vf21\n"                       \
                     "vftoi0.xyzw $vf17, $vf17\n"                            \
                     "vnop\n"                                                \
                     "vnop\n"                                                \
                     "vftoi0.xyzw $vf18, $vf18\n"                            \
            :                                                                \
            : "r"(normal0), "r"(normal1), "r"(normal2), "r"(color0), "r"(color1), "r"(color2))

#define VU0_STORE_COLORS3(color_out0, color_out1, color_out2) \
    __asm__ volatile("vnop\n"                                  \
                     "vnop\n"                                  \
                     "vnop\n"                                  \
                     "sqc2 $vf16, 0x0(%0)\n"                   \
                     "sqc2 $vf17, 0x0(%1)\n"                   \
                     "sqc2 $vf18, 0x0(%2)\n"                   \
            :                                                  \
            : "r"(color_out0), "r"(color_out1), "r"(color_out2) \
            : "memory")

#define VU0_LIGHT_COLOR_N(color_out, normal, color) \
    __asm__ volatile("lqc2 $vf16, 0(%0)\n" \
                     "lqc2 $vf19, 0(%1)\n" \
            : : "r"(normal), "r"(color)); \
    __asm__ volatile("vmulax.xyzw ACC, $vf5, $vf16x\n" \
                     "vmadday.xyzw ACC, $vf6, $vf16y\n" \
                     "vmaddz.xyzw $vf16, $vf7, $vf16z\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmaxx.xyzw $vf16, $vf16, $vf0x\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
            : : ); \
    __asm__ volatile("vmulax.xyzw ACC, $vf8, $vf16x\n" \
                     "vmadday.xyzw ACC, $vf9, $vf16y\n" \
                     "vmaddaz.xyzw ACC, $vf10, $vf16z\n" \
                     "vmaddw.xyzw $vf16, $vf11, $vf0w\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vmul.xyzw $vf16, $vf16, $vf19\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "vftoi0.xyzw $vf16, $vf16\n" \
            : : ); \
    __asm__ volatile("vnop\n" \
                     "vnop\n" \
                     "vnop\n" \
                     "sqc2 $vf16, 0(%0)\n" \
            : : "r"(color_out) : "memory")
#define MODEL_SCREEN_VERTS ((sceVu0IVECTOR *)gfx_work_buffer)
#define MODEL_LIT_COLORS ((sceVu0IVECTOR *)gfx_work_buffer + 0x2000)

/* A projected vertex is clipped when its depth or x/y overflow, or when it lies off the screen;
   an overflowing one is flagged for the strip's drawing kick. */
#define CLIP_SCREEN_VERTEX(v, z_limit)                                             \
    if ((u32)(v)[2] > (z_limit) || (((v)[0] | (v)[1]) & 0xFFFF0000)) {           \
        (v)[3] |= 0x8000;                                                          \
        clipped++;                                                                 \
    } else {                                                                       \
        if ((v)[3] < 0) {                                                          \
            (v)[3] = 0;                                                            \
        } else if ((v)[3] > 0xFF0) {                                               \
            (v)[3] = 0xFF0;                                                        \
        }                                                                          \
        if ((v)[0] < 0x6A20 || (v)[0] > 0x95E0 || (v)[1] < 0x76A0 || (v)[1] > 0x8960) { \
            clipped++;                                                             \
        }                                                                          \
    }

void func_00104D48(ModelInstance *model) {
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
    u32 prim_bits;
    ModelPartDef *part;
    ModelOp2Link *link;
    sceVu0IVECTOR *screen;
    sceVu0IVECTOR *lit;
    sceVu0FVECTOR *point;
    s32 vert_count;
    s32 norm_count;
    s32 count;
    s32 n;
    s32 clipped;
    ModelStripHeader *strip;
    ModelStripVert *src;
    GifCursor dst;
    GifQword *start;
    s32 strip_count;
    ModelStripHeader *strips;
    s32 strips_left;
    s32 tri_count;
    s32 adc;
    u32 prim;
    u64 st;

    prim_bits = 0x200000;
    first = 1;
    if (stage_control->fog.fog_on) {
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
    LightMatrix_Build(model, light_dirs, light_colors);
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
        point = part->verts;
        if (vert_count + norm_count >= 0x200) {
            screen = MODEL_SCREEN_VERTS;
            clipped = 0;
            if (link->vert_count != 0) {
                VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[link->part_id].mat);
                for (n = link->vert_count - 1; n != -1; n--) {
                    EE_PREFETCH(0, point + 1);
                    Vu0_ProjectToScreenFog(screen[0], point[0]);
                    CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
                    screen++;
                    point++;
                }
            }

            n = vert_count - link->vert_count;
            VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[i].mat);
            vert_count = n;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                Vu0_ProjectToScreenFog3(screen[0], screen[1], screen[2], point[0], point[1], point[2]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
                CLIP_SCREEN_VERTEX(screen[1], 0xFFFFFF);
                CLIP_SCREEN_VERTEX(screen[2], 0xFFFFFF);
                screen += 3;
                point += 3;
            }

            for (n = vert_count % 3 - 1; n != -1; n--) {
                Vu0_ProjectToScreenFog(screen[0], point[0]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
                screen++;
                point++;
            }

            if (clipped >= part->vert_count) {
                continue;
            }

            point = (sceVu0FVECTOR *)part->norms;
            screen = MODEL_LIT_COLORS;
            Vu0_LoadLightColors(light_colors);
            if (link->vert_count != 0) {
                count = model->op2_extra[part_index].norm_count;
                Matrix_Multiply3x3(mat, light_dirs, model->bones[link->part_id].mat);
                Vu0_LoadLightDirections(mat);
                for (n = count - 1; n != -1; n--) {
                    VU0_LIGHT_COLOR_N(screen, point, color);
                    screen++;
                    point++;
                }
            }

            Matrix_Multiply3x3(mat, light_dirs, model->bones[i].mat);
            Vu0_LoadLightDirections(mat);
            norm_count -= link->norm_count;
            for (n = norm_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                VU0_LIGHT_COLORS3(point, point + 1, point + 2, color, color, color);
                VU0_STORE_COLORS3(screen, screen + 1, screen + 2);
                screen += 3;
                point += 3;
            }

            strips_left = part->strip_count;
            strips = part->strips;
            for (n = norm_count % 3 - 1; n != -1; n--) {
                VU0_LIGHT_COLOR_N(screen, point, color);
                screen++;
                point++;
            }
            strip_count = strips_left;
            strip = strips;

            prim = prim_bits | 0x30004000;
            do {
                dst.qw = gif_packet_bufs[gif_packet_index];
                tri_count = strip->tri_count;
                tag.words[0] = tri_count | 0x8000;
                src = (ModelStripVert *)(strip + 1);
                adc = 0;
                tag.words[1] = ((strip->prim & 0x7FF) << 15) | prim;
                *dst.qw++ = tex_tag;
                dst.pair[1].data = strip->tex0;
                dst.pair[1].reg = GS_REG_TEX0_1;
                dst.pair[0].data = strip->tex1;
                dst.pair[0].reg = GS_REG_TEX1_1;
                dst.pair[2].data = 0;
                dst.pair[2].reg = GS_REG_CLAMP_1;
                dst.pair += 3;
                *dst.qw++ = tag;
                do {
                    EE_PREFETCH(0, src + 1);
                    screen = &MODEL_SCREEN_VERTS[src->vert_index];
                    VU0_COPY_STRIP_VERTEX(dst.strip_vert, screen, &MODEL_LIT_COLORS[src->norm_index]);
                    adc = ((adc << 1) & 7) | (((*screen)[3] & 0x8000) >> 15);
                    if (adc != 0) {
                        dst.strip_vert->xyz[3] |= 0x8000;
                    }

                    dst.strip_vert->q = 1.0f;
                    dst.strip_vert->st = src->st;
                    src++;
                    dst.strip_vert++;
                } while (--tri_count != 0);

                strip = (ModelStripHeader *)src;
                if (first) {
                    first = 0;
                    sceGsSyncPath(0, 0);
                }

                GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index],
                        dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
            } while (--strip_count != 0);
        } else {
            screen = SPR_SCREEN_VERTS;
            clipped = 0;
            if (link->vert_count != 0) {
                VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[link->part_id].mat);
                for (n = link->vert_count - 1; n != -1; n--) {
                    EE_PREFETCH(0, point + 1);
                    Vu0_ProjectToScreenFog(screen[0], point[0]);
                    CLIP_SCREEN_VERTEX(screen[0], 0xFFFFFF);
                    screen++;
                    point++;
                }
            }

            n = vert_count - link->vert_count;
            VU0_LOAD_MATRIX_PRODUCT(world_view_matrix, model->bones[i].mat);
            vert_count = n;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                Vu0_ProjectToScreenFog3(screen[0], screen[1], screen[2], point[0], point[1], point[2]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFF0);
                CLIP_SCREEN_VERTEX(screen[1], 0xFFFFF0);
                CLIP_SCREEN_VERTEX(screen[2], 0xFFFFF0);
                screen += 3;
                point += 3;
            }

            for (n = vert_count % 3 - 1; n != -1; n--) {
                Vu0_ProjectToScreenFog(screen[0], point[0]);
                CLIP_SCREEN_VERTEX(screen[0], 0xFFFFF0);
                screen++;
                point++;
            }

            if (clipped >= part->vert_count) {
                continue;
            }

            point = (sceVu0FVECTOR *)part->norms;
            Vu0_LoadLightColors(light_colors);
            lit = screen;
            count = link->norm_count;
            if (count != 0) {
                Matrix_Multiply3x3(mat, light_dirs, model->bones[link->part_id].mat);
                Vu0_LoadLightDirections(mat);
                for (n = count - 1; n != -1; n--) {
                    VU0_LIGHT_COLOR_N(screen, point, color);
                    screen++;
                    point++;
                }
            }

            Matrix_Multiply3x3(mat, light_dirs, model->bones[i].mat);
            Vu0_LoadLightDirections(mat);
            Vu0_LoadLightColors(light_colors);
            norm_count -= link->norm_count;
            for (n = norm_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                VU0_LIGHT_COLORS3(point, point + 1, point + 2, color, color, color);
                VU0_STORE_COLORS3(screen, screen + 1, screen + 2);
                screen += 3;
                point += 3;
            }

            strips_left = part->strip_count;
            strips = part->strips;
            for (n = norm_count % 3 - 1; n != -1; n--) {
                VU0_LIGHT_COLOR_N(screen, point, color);
                screen++;
                point++;
            }
            strip_count = strips_left;
            strip = strips;

            prim = prim_bits | 0x30004000;
            dst.qw = gif_packet_bufs[gif_packet_index];
            start = dst.qw;
            for (;;) {
                tri_count = strip->tri_count;
                *dst.qw++ = tex_tag;
                dst.pair[1].reg = GS_REG_TEX0_1;
                dst.pair[1].data = strip->tex0;
                dst.pair[0].reg = GS_REG_TEX1_1;
                dst.pair[0].data = strip->tex1;
                dst.pair[2].reg = GS_REG_CLAMP_1;
                dst.pair[2].data = 0;
                dst.pair += 3;
                tag.words[0] = tri_count | 0x8000;
                tag.words[1] = ((strip->prim & 0x7FF) << 15) | prim;
                *dst.qw++ = tag;
                src = (ModelStripVert *)(strip + 1);
                adc = 0;
                do {
                    EE_PREFETCH(0, src + 1);
                    screen = &SPR_SCREEN_VERTS[src->vert_index];
                    VU0_COPY_STRIP_VERTEX_ST(dst.strip_vert, screen, &lit[src->norm_index], &src->st, st);
                    adc = ((adc << 1) & 7) | (((*screen)[3] & 0x8000) >> 15);
                    if (adc != 0) {
                        dst.strip_vert->xyz[3] |= 0x8000;
                    }

                    dst.strip_vert->q = 1.0f;
                    src++;
                    dst.strip_vert++;
                } while (--tri_count != 0);

                strip = (ModelStripHeader *)src;
                if (strip_count != 1
                        && (u8 *)dst.qw - (u8 *)start + strip->tri_count * sizeof(GifStripVertex)
                                <= 0xFB0) {
                    strip_count--;
                    continue;
                }

                if (first) {
                    first = 0;
                    sceGsSyncPath(0, 0);
                }

                GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index],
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
