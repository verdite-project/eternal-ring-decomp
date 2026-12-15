/* See func_00109FD8.md and func_00109FD8.headers.diff for the shared vertex loop. */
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
    /* Retail reserves a matrix between the GIF tags without reading it. */
    sceVu0FMATRIX unused;
    GifQword tag;
    s32 i;
    ModelPartDef *part;
    sceVu0IVECTOR *screen;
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
    s32 clip_flags;
    GsST st;
    const GsST *uv;
    ModelStripVertex *current;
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
            do {
                current = src.vert;
                EE_PREFETCH(0, current + 1);
                uv = &current->st;
                screen = &SPR_SCREEN_VERTS[current->vert_index];
                VU0_LOAD_STRIP_POS(screen);
                /* Reading ST through the cursor keeps its address separate from the load. */
                src.st = uv;
                st = *src.st;
                src.vert = current;
                VU0_STORE_STRIP_VERTEX(dst.strip_vert);
                dst.strip_vert->st = st;

                clip_flags = (*screen)[3];
                clip_history = ((clip_history << 1) & 7) | ((clip_flags & 0x8000) >> 15);
                if (clip_history != 0) {
                    clip_flags = dst.strip_vert->xyz[3];
                    dst.strip_vert->xyz[3] = clip_flags | 0x8000;
                }

                dst.strip_vert->q = 1.0f;
                src.vert++;
                dst.strip_vert++;
            } while (--remaining != 0);

            strip = src;
            GifDma_SendSprChain((uptr)gif_packet_bufs[gif_packet_index],
                    dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);
    }
}
