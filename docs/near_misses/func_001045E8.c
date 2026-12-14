/*
 * func_001045E8 (0x1045E8): draft, 35 off on an opcode-aligned diff (474 against 471
 * instructions). Not part of the build (docs/NEAR_MISSES.md says how to try it). Builds
 * against the tree headers; the local types stand in for header records.
 */
#include "common.h"
#include "actor.h"
#include "ee_cache.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"

typedef struct {
    f32 v[4];
} __attribute__((aligned(8))) LightColorF;

typedef struct {
    u16 tri_count;
    u16 pad_02[2];
    u16 prim;
    u8 pad_08[0x18];
} LitStripHeader;

typedef struct {
    u16 vert_index;
    u16 norm_index;
    u8 pad_04[0x1C];
} LitStripVert;

typedef struct {
    u32 rgbaq[4];
} LitColor;

typedef struct {
    LitColor rgbaq;
    SpriteVertex xyz;
} LitVertex;

typedef struct {
    sceVu0FMATRIX view;
    sceVu0FMATRIX light;
    u8 pad_80[8];
    s32 vert_count;
    s32 norm_count;
    GifQword tag;
    u8 pad_A0[0x30];
    LitVertex *cursor;
    ModelPartDef *part;
    LitStripHeader *strip;
    LitStripVert *vert;
} SprLitArea;

#define SPR_LIT ((SprLitArea *)0x70000000)

extern const LightColorF D_00354140;
extern LitColor D_002EEAC0[];

static inline s32 LitStrip_CopyVertexInline(s32 adc) {
    SpriteVertex *screen;

    screen = &gfx_work_buffer[(*&SPR_LIT->vert)->vert_index];
    adc = ((adc << 1) & 7) | ((screen->pad & 0x8000) >> 15);
    (*&SPR_LIT->cursor)->xyz = *screen;
    if (adc != 0) {
        (*&SPR_LIT->cursor)->xyz.pad |= 0x8000;
    }
    (*&SPR_LIT->cursor)->rgbaq = D_002EEAC0[(*&SPR_LIT->vert)->norm_index];
    (*&SPR_LIT->cursor)->rgbaq.rgbaq[3] = 0x80;
    (*&SPR_LIT->cursor) = (*&SPR_LIT->cursor) + 1;
    (*&SPR_LIT->vert) = (*&SPR_LIT->vert) + 1;
    return adc;
}

static inline void LitPacket_PutTagInline(void) {
    GifQword *dst;

    dst = (GifQword *)(*&SPR_LIT->cursor);
    *dst = (*&SPR_LIT->tag);
    (*&SPR_LIT->cursor) = (LitVertex *)(dst + 1);
}

void func_001045E8(ModelInstance *model, s32 build) {
    LightColorF color;
    s32 first;
    void *light;
    s32 i;
    s32 part_index;
    SpriteVertex *screen;
    sceVu0FVECTOR *point;
    LitColor *lit;
    Uint128 *normal;
    s32 n;
    s32 strips;
    s32 tris;
    s32 adc;
    s32 w;
    GifQword *start;
    s32 size;

    color = D_00354140;
    first = 1;
    if (build) {
        ModelXform_BuildInstanceMatrix(model);
    }
    for (i = 0; i < model->part_count; i++) {
        ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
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
    light = (*&SPR_LIT->light);
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }
            part_index = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part_index = i;
        }
        (*&SPR_LIT->part) = &model->part_defs[part_index];
        Matrix_Multiply((*&SPR_LIT->view), world_view_matrix, model->bones[i].mat);
        Matrix_Multiply(light, &D_001F5880, model->bones[i].mat);
        Vu0_LoadMatrix((*&SPR_LIT->view));
        Vu0_LoadLightDirections(light);
        Vu0_LoadLightColors(&entity_color_matrix);
        screen = gfx_work_buffer;
        (*&SPR_LIT->vert_count) = (*&SPR_LIT->part)->vert_count;
        (*&SPR_LIT->norm_count) = (*&SPR_LIT->part)->norm_count;
        point = (*&SPR_LIT->part)->verts;
        for (n = (*&SPR_LIT->vert_count) / 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen3(&screen[0], &screen[1], &screen[2], point[0], point[1], point[2]);
            w = screen[0].pad;
            if ((u32)screen[0].pos_z > 0xFFFFFF || ((screen[0].pos_x | screen[0].pos_y) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[0].pad = w;
            w = screen[1].pad;
            if ((u32)screen[1].pos_z > 0xFFFFFF || ((screen[1].pos_x | screen[1].pos_y) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[1].pad = w;
            w = screen[2].pad;
            if ((u32)screen[2].pos_z > 0xFFFFFF || ((screen[2].pos_x | screen[2].pos_y) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[2].pad = w;
            point += 3;
            screen += 3;
        }
        for (n = (*&SPR_LIT->vert_count) % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreen(screen, point);
            if ((u32)screen->pos_z > 0xFFFFFF || ((screen->pos_x | screen->pos_y) & 0xFFFF0000)) {
                screen->pad |= 0x8000;
            }
            screen++;
            point++;
        }
        screen = (SpriteVertex *)D_002EEAC0;
        point = (sceVu0FVECTOR *)(*&SPR_LIT->part)->norms;
        for (n = (*&SPR_LIT->norm_count) / 3 - 1; n != -1; n--) {
            Vu0_LightColor3(&screen[0], &screen[1], &screen[2], point[0], point[1], point[2], &color, &color,
                            &color);
            screen += 3;
            point += 3;
        }
        for (n = (*&SPR_LIT->norm_count) % 3 - 1; n != -1; n--) {
            Vu0_LightColor(screen, point, &color);
            screen++;
            point++;
        }
        strips = (*&SPR_LIT->part)->strip_count;
        (*&SPR_LIT->strip) = (LitStripHeader *)(*&SPR_LIT->part)->strips;
        for (strips--; strips != -1; strips--) {
            tris = (*&SPR_LIT->strip)->tri_count;
            (*&SPR_LIT->tag).words[0] = tris | 0x8000;
            (*&SPR_LIT->cursor) = (LitVertex *)gif_packet_bufs[gif_packet_index];
            (*&SPR_LIT->vert) = (LitStripVert *)((*&SPR_LIT->strip) + 1);
            (*&SPR_LIT->tag).words[1] = ((((*&SPR_LIT->strip)->prim & 0x7FF) << 15) | 0x20004000) & 0xFFE7FFFF;
            LitPacket_PutTagInline();
            adc = 0;
            for (tris--; tris != -1; tris--) {
                adc = LitStrip_CopyVertexInline(adc);
            }
            (*&SPR_LIT->strip) = (LitStripHeader *)(*&SPR_LIT->vert);
            if (first) {
                first = 0;
                sceGsSyncPath(0, 0);
            }
            start = gif_packet_bufs[gif_packet_index];
            size = (GifQword *)(*&SPR_LIT->cursor) - start;
            if (size != 0) {
                GifDma_SendSprChain((u32)start, size);
                gif_packet_index = gif_packet_index == 0;
                (*&SPR_LIT->cursor) = (LitVertex *)gif_packet_bufs[gif_packet_index];
            }
        }
        start = gif_packet_bufs[gif_packet_index];
        size = (GifQword *)(*&SPR_LIT->cursor) - start;
        if (size != 0) {
            GifDma_SendSprChain((u32)start, size);
            gif_packet_index = gif_packet_index == 0;
            (*&SPR_LIT->cursor) = (LitVertex *)gif_packet_bufs[gif_packet_index];
        }
    }
}
