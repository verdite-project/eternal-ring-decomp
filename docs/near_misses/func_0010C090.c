/*
 * func_0010C090 (0x10C090): near 169 of 268 (aligned).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs func_00109FD8.headers.diff applied; STRIP_SCREEN_VERTS there is a temporary asm-label extern.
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

void func_0010C090(ModelInstance *model) {
    sceVu0IVECTOR color = { 0x20, 0x20, 0x20, 0x80 };
    GifQword tag;
    sceVu0FMATRIX mat;
    s32 i;
    s32 index;
    Bone *bones;
    ModelPartDef *part;
    ModelStripHeader *strip;
    ModelStripVert *src;
    GifCursor dst;
    sceVu0IVECTOR *v;
    s32 strip_count;
    s32 n;
    s32 count;
    sceVu0IVECTOR *screen;

    DrawEnv_PutOffscreen();
    ModelXform_BuildPlanarMatrix(model);
    for (i = 0; i < model->part_count; i++) {
        CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                model, &model->bones[i], model->bones[i].mat);
    }

    sceVu0CopyMatrix(model->bones[1].mat, identity_matrix);
    if (model->render_flags & 1) {
        for (i = 0; i < model->part_count; i++) {
            Bone_TransformChildren(&model->bones[i]);
        }
    }

    tag.words[1] = 0x20024000;
    tag.words[2] = 0x41;
    tag.words[3] = 0;
    for (i = 0; i < model->part_count; i++) {
        bones = model->bones;
        if (bones[i].hidden) {
            continue;
        }

        if (model->render_flags & 1) {
            index = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
            if (index == 0xFFFF) {
                continue;
            }
        } else {
            index = i;
        }

        Matrix_Multiply(mat, model->view_mat, &bones[i]);
        part = &model->part_defs[index];
        Vu0_LoadMatrix(mat);
        count = part->vert_count;
        if (count >= 0x200) {
            screen = STRIP_SCREEN_VERTS;
            gfx_w29_h_project_vertices(screen, part->verts, count);
            strip = part->strips;
            strip_count = part->strip_count;
            VU0_LOAD_STRIP_COLOR(color);
            dst.qw = gif_packet_bufs[gif_packet_index];
            do {
                n = strip->tri_count;
                tag.words[0] = n | 0x8000;
                src = (ModelStripVert *)(strip + 1);
                *dst.qw++ = tag;
                do {
                    EE_PREFETCH(0, src + 1);
                    v = &screen[src->vert_index];
                    VU0_COPY_SHADOW_VERTEX(dst.qw, v);
                    src++;
                    dst.qw += 2;
                } while (--n != 0);
                strip = (ModelStripHeader *)src;
                GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
                dst.qw = gif_packet_bufs[gif_packet_index];
            } while (--strip_count != 0);
        } else {
            gfx_w29_h_project_vertices(SPR_SCREEN_VERTS, part->verts, count);
            strip = part->strips;
            strip_count = part->strip_count;
            VU0_LOAD_STRIP_COLOR(color);
            dst.qw = gif_packet_bufs[gif_packet_index];
            do {
                n = strip->tri_count;
            again:
                tag.words[0] = n | 0x8000;
                src = (ModelStripVert *)(strip + 1);
                *dst.qw++ = tag;
                do {
                    EE_PREFETCH(0, src + 1);
                    v = &SPR_SCREEN_VERTS[src->vert_index];
                    VU0_COPY_SHADOW_VERTEX(dst.qw, v);
                    src++;
                    dst.qw += 2;
                } while (--n != 0);
                strip = (ModelStripHeader *)src;
                if (strip_count != 1 && (u32)((u8 *)dst.qw - (u8 *)gif_packet_bufs[gif_packet_index] + strip->tri_count * 0x20) < 0xFF0) {
                    strip_count--;
                    n = strip->tri_count;
                    goto again;
                }
                GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
                dst.qw = gif_packet_bufs[gif_packet_index];
            } while (--strip_count != 0);
        }
    }

    sceGsSyncPath(0, 0);
    DrawEnv_PutScreen();
}
