/*
 * func_0010A530 (0x10A530): near 67 of 348 (aligned).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs func_00109FD8.headers.diff applied (strip records, screen-vertex buffers, VU0 macros).
 */
#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "gs_reg.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"

void func_0010A530(ModelInstance *model, f32 *color) {
    sceVu0IVECTOR color_int;
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    GifQword tex_tag;
    sceVu0FMATRIX unused;
    GifQword tag;
    s32 i;
    Bone *bone;
    ModelPartDef *part;
    sceVu0IVECTOR *screen;
    sceVu0FVECTOR *point;
    s32 vert_count;
    s32 count;
    s32 near;
    s32 clipped;
    ModelStripHeader *strip;
    ModelStripVert *src;
    GifCursor dst;
    s32 strip_count;
    s32 n;
    s32 adc;
    sceVu0IVECTOR *v;
    GifQword **bufs;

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
        screen = SPR_SCREEN_VERTS;
        near = 0;
        clipped = 2;
        count = vert_count / 3;
        do {
            EE_PREFETCH(0, point + 3);
            Vu0_ProjectToScreenFog3(screen[0], screen[1], screen[2], point[0], point[1], point[2]);
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                screen[0][3] |= 0x8000;
                clipped++;
            } else if (screen[0][3] < 0) {
                screen[0][3] = 0;
                near++;
            } else if (screen[0][3] > 0xFF0) {
                screen[0][3] = 0xFF0;
            }
            if ((u32)screen[1][2] > 0xFFFFFF || ((screen[1][0] | screen[1][1]) & 0xFFFF0000)) {
                screen[1][3] |= 0x8000;
                clipped++;
            } else if (screen[1][3] < 0) {
                screen[1][3] = 0;
                near++;
            } else if (screen[1][3] > 0xFF0) {
                screen[1][3] = 0xFF0;
            }
            if ((u32)screen[2][2] > 0xFFFFFF || ((screen[2][0] | screen[2][1]) & 0xFFFF0000)) {
                screen[2][3] |= 0x8000;
                clipped++;
            } else if (screen[2][3] < 0) {
                screen[2][3] = 0;
                near++;
            } else if (screen[2][3] > 0xFF0) {
                screen[2][3] = 0xFF0;
            }
            screen += 3;
            point += 3;
        } while (--count != 0);

        for (count = vert_count % 3 - 1; count != -1; count--) {
            Vu0_ProjectToScreenFog(screen[0], point[0]);
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                screen[0][3] |= 0x8000;
                clipped++;
            } else if (screen[0][3] < 0) {
                screen[0][3] = 0;
                near++;
            } else if (screen[0][3] > 0xFF0) {
                screen[0][3] = 0xFF0;
            }
            screen++;
            point++;
        }

        if (near >= vert_count || clipped >= vert_count) {
            continue;
        }

        strip = part->strips;
        strip_count = part->strip_count;
        bufs = gif_packet_bufs;
        do {
            dst.qw = bufs[gif_packet_index];
            adc = 0;
            if (D_0035B940 != *(u64 *)&strip->tex0) {
                *dst.qw++ = tex_tag;
                dst.pair[1].data = *(u64 *)&strip->tex0;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[0].data = strip->tex1;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[2].data = 0;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                dst.pair += 3;
                D_0035B940 = *(u64 *)&strip->tex0;
            }

            n = strip->tri_count;
            tag.words[0] = n | 0x8000;
            tag.words[1] = ((((strip->prim & 0x7FF) << 15) | 0x30004000) & 0xFFDFFFFF) | 0x1100000;
            src = (ModelStripVert *)(strip + 1);
            *dst.qw++ = tag;
            VU0_LOAD_STRIP_COLOR(color_int);
            do {
                EE_PREFETCH(0, src + 1);
                v = &SPR_SCREEN_VERTS[src->vert_index];
                VU0_LOAD_STRIP_POS(v);
                dst.strip_vert->st = src->st;
                VU0_STORE_STRIP_VERTEX(dst.strip_vert);
                adc = ((adc << 1) & 7) | (((*v)[3] & 0x8000) >> 15);
                if (adc != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }

                dst.strip_vert->q = 1.0f;
                src++;
                dst.strip_vert++;
            } while (--n != 0);

            strip = (ModelStripHeader *)src;
            GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);
    }
}
