/*
 * func_00106230 (0x106230): near 43 of 513 (aligned).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs func_00106230.headers.diff applied; the macro below belongs in game/math.h.
 */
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

/* One strip vertex: the screen position into vf16, then colour (vf17) and position stored and
   the ST word copied through a general register, as one asm block (the separate address of the
   ST word is what retail shows). */
#define VU0_COPY_STRIP_VERTEX_ST(vertex, screen, st_src, tmp) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"                  \
                     "ld %0, 0x0(%2)\n"                       \
                     "vnop\n"                                 \
                     "sqc2 $vf17, 0x10(%3)\n"                 \
                     "sqc2 $vf16, 0x20(%3)\n"                 \
                     "sd %0, 0x0(%3)\n"                       \
            : "=r"(tmp)                                       \
            : "r"(screen), "r"(st_src), "r"(vertex))

void func_00106230(ModelInstance *model, s32 arg) {
    sceVu0FVECTOR color = { 128.0f, 128.0f, 128.0f, 128.0f };
    sceVu0IVECTOR color_int = { 0x80, 0x80, 0x80, 0x80 };
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    sceVu0FMATRIX unused[2]; /* only gives the frame its retail size */
    sceVu0FMATRIX mat;
    GifQword tag;
    GifQword tex_tag;
    s32 i;
    s32 first;
    u32 prim_bits;
    s32 part_index;
    ModelPartDef *part;
    ModelOp2Link *link;
    sceVu0IVECTOR *screen;
    sceVu0FVECTOR *point;
    s32 vert_count;
    s32 n;
    s32 clipped;
    ModelStripHeader *strip;
    ModelStripVert *src;
    GifCursor dst;
    GifQword *start;
    s32 strip_count;
    s32 tri_count;
    s32 adc;
    u64 st;

    prim_bits = 0x1000000;
    first = 1;
    if (stage_control->fog.fog_on) {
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
        screen = SPR_SCREEN_VERTS;
        clipped = 0;
        if (link->vert_count != 0) {
            Matrix_Multiply(mat, world_view_matrix, model->bones[link->part_id].mat);
            Vu0_LoadMatrix(mat);
            for (n = link->vert_count; --n != -1;) {
                EE_PREFETCH(0, point + 1);
                Vu0_ProjectToScreenFog(screen[0], point[0]);
                if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                    screen[0][3] |= 0x8000;
                    clipped++;
                } else {
                    if (screen[0][3] < 0) {
                        screen[0][3] = 0;
                    } else if (screen[0][3] > 0xFF0) {
                        screen[0][3] = 0xFF0;
                    }
                    if (screen[0][0] < 0x6A20 || screen[0][0] > 0x95E0 || screen[0][1] < 0x76A0
                            || screen[0][1] > 0x8960) {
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
            Vu0_ProjectToScreenFog3(screen[0], screen[1], screen[2], point[0], point[1], point[2]);
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                screen[0][3] |= 0x8000;
                clipped++;
            } else {
                if (screen[0][3] < 0) {
                    screen[0][3] = 0;
                } else if (screen[0][3] > 0xFF0) {
                    screen[0][3] = 0xFF0;
                }
                if (screen[0][0] < 0x6A20 || screen[0][0] > 0x95E0 || screen[0][1] < 0x76A0
                        || screen[0][1] > 0x8960) {
                    clipped++;
                }
            }
            if ((u32)screen[1][2] > 0xFFFFFF || ((screen[1][0] | screen[1][1]) & 0xFFFF0000)) {
                screen[1][3] |= 0x8000;
                clipped++;
            } else {
                if (screen[1][3] < 0) {
                    screen[1][3] = 0;
                } else if (screen[1][3] > 0xFF0) {
                    screen[1][3] = 0xFF0;
                }
                if (screen[1][0] < 0x6A20 || screen[1][0] > 0x95E0 || screen[1][1] < 0x76A0
                        || screen[1][1] > 0x8960) {
                    clipped++;
                }
            }
            if ((u32)screen[2][2] > 0xFFFFFF || ((screen[2][0] | screen[2][1]) & 0xFFFF0000)) {
                screen[2][3] |= 0x8000;
                clipped++;
            } else {
                if (screen[2][3] < 0) {
                    screen[2][3] = 0;
                } else if (screen[2][3] > 0xFF0) {
                    screen[2][3] = 0xFF0;
                }
                if (screen[2][0] < 0x6A20 || screen[2][0] > 0x95E0 || screen[2][1] < 0x76A0
                        || screen[2][1] > 0x8960) {
                    clipped++;
                }
            }
            screen += 3;
            point += 3;
        }

        for (n = vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreenFog(screen[0], point[0]);
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                screen[0][3] |= 0x8000;
                clipped++;
            } else {
                if (screen[0][3] < 0) {
                    screen[0][3] = 0;
                } else if (screen[0][3] > 0xFF0) {
                    screen[0][3] = 0xFF0;
                }
                if (screen[0][0] < 0x6A20 || screen[0][0] > 0x95E0 || screen[0][1] < 0x76A0
                        || screen[0][1] > 0x8960) {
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
            tri_count = strip->tri_count;
            *dst.qw++ = tex_tag;
            dst.pair[0].reg = GS_REG_TEX1_2;
            dst.pair[0].data = strip->tex1;
            dst.pair[1].reg = GS_REG_TEX0_2;
            dst.pair[1].data = strip->tex0;
            dst.pair[2].reg = GS_REG_CLAMP_2;
            dst.pair[2].data = 0;
            dst.pair += 3;
            tag.words[0] = tri_count | 0x8000;
            tag.words[1] = (((strip->prim & 0x7FF) << 15) | 0x30004000) & 0xFFDFFFFF | prim_bits;
            *dst.qw++ = tag;
            src = (ModelStripVert *)(strip + 1);
            VU0_LOAD_STRIP_COLOR(color_int);
            adc = 0;
            do {
                EE_PREFETCH(0, src + 1);
                screen = &SPR_SCREEN_VERTS[src->vert_index];
                VU0_COPY_STRIP_VERTEX_ST(dst.strip_vert, screen, &src->st, st);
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

            GifDma_SendSprChain((u32)start, dst.qw - start);
            gif_packet_index = gif_packet_index == 0;
            dst.qw = gif_packet_bufs[gif_packet_index];
            start = dst.qw;
            if (--strip_count == 0) {
                break;
            }
        }
    }
}
