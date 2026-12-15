#include "common.h"
#include "actor.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

#define SHADOW_CLIP(v)                                                             \
    ((v).pad = ((u32)(v).pos_z > 0xFFFFFF || ((v).pos_x | (v).pos_y) & 0xFFFF0000) \
                       ? (v).pad | 0x8000                                          \
                       : (v).pad)

static inline void ModelShadow_WriteTagInline(s32 n) {
    ModelStripCursor strip;

    SPR_GIF_AREA->prim_tag.words[0] = n | 0x8000;
    strip.head = SPR_GIF_AREA->strip_head + 1;
    SPR_GIF_AREA->strip_vert = strip.vert;
    SPR_GIF_AREA->prim_tag.words[1] =
            ((SPR_GIF_AREA->strip_head->prim & 0x7FF) << 15 | 0x20004000) & 0xFFE7FFFF;
    SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
    *SPR_GIF_AREA->cursor.qw++ = SPR_GIF_AREA->prim_tag;
}

static inline void ModelShadow_AdvanceStripInline(void) {
    ModelStripCursor strip;

    strip.vert = SPR_GIF_AREA->strip_vert;
    SPR_GIF_AREA->strip_head = strip.head;
}

static inline u16 ModelShadow_VertexIndexInline(void) {
    return SPR_GIF_AREA->strip_vert->vert_index;
}

static inline void ModelShadow_CopyVertexInline(SpriteVertex *screen, s32 adc) {
    SPR_GIF_AREA->cursor.point_vert->xyz = *screen;
    /* Read the cursor again after the vertex copy at its fixed scratchpad address. */
    (*&SPR_GIF_AREA->cursor.qw)[1].words[2] += 0x2000;
    if (adc != 0) {
        (*&SPR_GIF_AREA->cursor.qw)[1].words[3] |= 0x8000;
    }
}

static inline void ModelShadow_WriteColorInline(GifQword *color) {
    SPR_GIF_AREA->cursor.qw[0] = *color;
    SPR_GIF_AREA->strip_vert++;
    SPR_GIF_AREA->cursor.qw += 2;
}

void ModelShadow_Draw(ModelInstance *model) {
    /* Retail copies this initial colour even though it sends black. */
    Vec4 base_color = { { 128.0f, 128.0f, 128.0f, 255.0f } };
    GifQword color;
    sceVu0FVECTOR *verts;
    SpriteVertex *screen;
    s32 i;
    s32 part;
    s32 n;
    s32 strips;
    s32 triangles;
    s32 adc;
    s32 qwc;

    (void)base_color;
    memset(&color, 0, sizeof(color));
    color.words[3] = 0x80;
    /* Retail calls both matrix builders without prototypes in scope. */
    CALL_UNPROTOTYPED(s32, ModelXform_BuildShadowViewMatrix, (ModelInstance *))(model);
    for (i = 0; i < model->part_count; i++) {
        CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                model, &model->bones[i], model->bones[i].mat);
    }

    if (model->render_flags & 1) {
        for (i = 0; i < model->part_count; i++) {
            Bone_TransformChildren(&model->bones[i]);
        }
    }

    /* Keep the two tag stores at their independent scratchpad addresses. */
    *&SPR_GIF_AREA->prim_tag.words[2] = 0x41;
    *&SPR_GIF_AREA->prim_tag.words[3] = 0;
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part = i;
        }

        SPR_GIF_AREA->current_part = &model->part_defs[part];
        Matrix_Multiply(SPR_GIF_AREA->matrix, model->view_mat, model->bones[i].mat);
        Vu0_LoadMatrix(SPR_GIF_AREA);
        verts = SPR_GIF_AREA->current_part->verts;
        SPR_GIF_AREA->vert_count = SPR_GIF_AREA->current_part->vert_count;
        screen = gfx_work_buffer;
        for (n = SPR_GIF_AREA->vert_count / 3 - 1; n != -1; n--) {
            VU0_PROJECT3_LOAD(verts[0], verts[1], verts[2]);
            VU0_PROJECT3_STORE(&screen[0], &screen[1], &screen[2]);
            SHADOW_CLIP(screen[0]);
            SHADOW_CLIP(screen[1]);
            SHADOW_CLIP(screen[2]);
            verts += 3;
            screen += 3;
        }

        for (n = SPR_GIF_AREA->vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen(screen, verts);
            SHADOW_CLIP(screen[0]);
            verts++;
            screen++;
        }

        SPR_GIF_AREA->strip_head = SPR_GIF_AREA->current_part->strips;
        strips = SPR_GIF_AREA->current_part->strip_count;
        for (strips--; strips != -1; strips--) {
            triangles = SPR_GIF_AREA->strip_head->tri_count;
            ModelShadow_WriteTagInline(triangles);
            adc = 0;
            for (triangles--; triangles != -1; triangles--) {
                screen = &gfx_work_buffer[ModelShadow_VertexIndexInline()];
                adc = ((adc << 1) & 7) | ((screen->pad & 0x8000) >> 15);
                ModelShadow_CopyVertexInline(screen, adc);
                ModelShadow_WriteColorInline(&color);
            }

            ModelShadow_AdvanceStripInline();
            qwc = SPR_GIF_AREA->cursor.qw - gif_packet_bufs[gif_packet_index];
            if (qwc != 0) {
                /* Retail calls the DMA sender without a prototype in scope. */
                CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, s32))(
                        (u32)gif_packet_bufs[gif_packet_index], qwc);
                gif_packet_index = gif_packet_index == 0;
                SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
            }
        }

        qwc = SPR_GIF_AREA->cursor.qw - gif_packet_bufs[gif_packet_index];
        if (qwc != 0) {
            /* Retail calls the DMA sender without a prototype in scope. */
            CALL_UNPROTOTYPED(s32, GifDma_SendSprChain, (u32, s32))(
                    (u32)gif_packet_bufs[gif_packet_index], qwc);
            gif_packet_index = gif_packet_index == 0;
            SPR_GIF_AREA->cursor.qw = gif_packet_bufs[gif_packet_index];
        }
    }
}
