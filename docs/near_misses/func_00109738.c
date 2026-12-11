/*
 * func_00109738 (0x109738): near 162 of 277.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_00109738.headers.diff.
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "include_asm.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"

typedef struct {
    u16 vert_index;
    u16 pad_02[3];
    u64 st;
    u8 pad_10[0x10];
} ModelStripVert;

typedef union {
    ModelStripHeader *hdr;
    ModelStripVert *vert;
} StripCursor;

extern s32 strip_screen_verts[][4] __asm__("D_002CEAC0");

#define SPR_STRIP_MATRIX ((void *)0x70000000)
#define SPR_STRIP_VERT_COUNT (*(s32 *)0x70000088)
#define SPR_STRIP_NORM_COUNT (*(s32 *)0x7000008C)
#define SPR_STRIP_PART (*(ModelPartDef **)0x700000D4)

#define VU0_LOAD_VF17(src) __asm__ volatile("lqc2 $vf17, 0x0(%0)\n" : : "r"(src))
#define VU0_COPY_STRIP_VERTEX(dst, screen) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n vnop\n vnop\n sqc2 $vf17, 0x10(%0)\n sqc2 $vf16, 0x20(%0)\n" : : "r"(dst), "r"(screen) : "memory")

void func_00109738(ModelInstance *model, f32 *color) {
    sceVu0IVECTOR color_int;
    GifQword tag;
    s32 i;
    Bone *bone;
    s32 (*screen)[4];
    sceVu0FVECTOR *point;
    s32 count;
    s32 rem;
    ModelStripHeader *strip;
    StripCursor src;
    GifCursor dst;
    s32 strip_count;
    s32 vert_count;
    s32 adc;
    s32 *v;
    s32 w;

    Vector_ToInt(color_int, color);
    tag.words[2] = 0x412;
    tag.words[3] = 0;
    SPR_GIF_AREA->tex_tag.words[0] = 0x8003;
    SPR_GIF_AREA->tex_tag.words[1] = 0x10004000;
    SPR_GIF_AREA->tex_tag.words[2] = 0xE;
    SPR_GIF_AREA->tex_tag.words[3] = 0;
    for (i = 0; i < model->part_count; i++) {
        bone = &model->bones[i];
        if (bone->hidden) {
            continue;
        }
        SPR_STRIP_PART = &model->part_defs[i];
        Matrix_Multiply(SPR_STRIP_MATRIX, model->view_mat, bone);
        Vu0_LoadMatrix(SPR_STRIP_MATRIX);
        SPR_STRIP_VERT_COUNT = SPR_STRIP_PART->vert_count;
        SPR_STRIP_NORM_COUNT = SPR_STRIP_PART->norm_count;
        point = SPR_STRIP_PART->verts;
        screen = strip_screen_verts;
        count = SPR_STRIP_VERT_COUNT / 3;
        do {
            Vu0_ProjectToScreen3(screen[0], screen[1], screen[2], point[0], point[1], point[2]);
            w = screen[0][3];
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[0][3] = w;
            w = screen[1][3];
            if ((u32)screen[1][2] > 0xFFFFFF || ((screen[1][0] | screen[1][1]) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[1][3] = w;
            w = screen[2][3];
            if ((u32)screen[2][2] > 0xFFFFFF || ((screen[2][0] | screen[2][1]) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[2][3] = w;
            point += 3;
            screen += 3;
        } while (--count != 0);
        for (rem = SPR_STRIP_VERT_COUNT % 3 - 1; rem != -1; rem--) {
            Vu0_ProjectToScreen(screen[0], point[0]);
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                screen[0][3] |= 0x8000;
            }
            screen++;
            point++;
        }
        strip = SPR_STRIP_PART->strips;
        strip_count = SPR_STRIP_PART->strip_count;
        do {
            dst.qw = gif_packet_bufs[gif_packet_index];
            vert_count = strip->tri_count;
            adc = 0;
            tag.words[0] = vert_count | 0x8000;
            src.hdr = strip + 1;
            if (D_0035B940 != *(u64 *)&strip->tex0) {
                *dst.qw++ = SPR_GIF_AREA->tex_tag;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[1].data = *(u64 *)&strip->tex0;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[0].data = strip->tex1;
                dst.pair[2].data = 0;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                dst.pair += 3;
                D_0035B940 = *(u64 *)&strip->tex0;
            }
            tag.words[1] = ((((strip->prim & 0x7FF) << 15) | 0x30004000) & 0xFFEFFFFF) | 0x1000000;
            *dst.qw++ = tag;
            VU0_LOAD_VF17(color_int);
            do {
                v = strip_screen_verts[src.vert->vert_index];
                VU0_COPY_STRIP_VERTEX(dst.strip_vert, v);
                adc = ((adc << 1) & 7) | ((v[3] & 0x8000) >> 15);
                if (adc != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }
                dst.strip_vert->st = src.vert->st;
                dst.strip_vert->q = 1.0f;
                src.vert++;
                dst.strip_vert++;
            } while (--vert_count != 0);
            strip = src.hdr;
            GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);
    }
}
INCLUDE_ASM(func_00109B88);
