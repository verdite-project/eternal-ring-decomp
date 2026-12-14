/*
 * func_0010B188 (0x10B188): first draft, 252 off on an opcode-aligned diff (955 against 962
 * instructions). Not part of the build (docs/NEAR_MISSES.md says how to try it).
 * Needs func_00106230.headers.diff applied; the caster fields are read by offset.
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
#include "game/ring.h"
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
#define VU0_PROJECT_Q3(s0, s1, s2, v0, v1, v2, q0, q1, q2)      \
    __asm__ volatile("lqc2 $vf16, 0x0(%3)\n"                    \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"          \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"         \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"         \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"        \
                     "lqc2 $vf17, 0x0(%4)\n"                    \
                     "lqc2 $vf18, 0x0(%5)\n"                    \
                     "vnop\n"                                   \
                     "vdiv Q, $vf0w, $vf16w\n"                  \
                     "vnop\n"                                   \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"          \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"         \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"         \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"        \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"          \
                     "vmulq.xyzw $vf26, $vf16, Q\n"             \
                     "vmulq.w $vf31, $vf0, Q\n"                 \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"         \
                     "vdiv Q, $vf0w, $vf17w\n"                  \
                     "vnop\n"                                   \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"         \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"        \
                     "vftoi4.xyzw $vf16, $vf26\n"               \
                     "sqc2 $vf31, 0x0(%6)\n"                    \
                     "vnop\n"                                   \
                     "vnop\n"                                   \
                     "vmulq.xyzw $vf27, $vf17, Q\n"             \
                     "vmulq.w $vf31, $vf0, Q\n"                 \
                     "vdiv Q, $vf0w, $vf18w\n"                  \
                     "sqc2 $vf16, 0x0(%0)\n"                    \
                     "vnop\n"                                   \
                     "vftoi4.xyzw $vf17, $vf27\n"               \
                     "sqc2 $vf31, 0x0(%7)\n"                    \
                     "vnop\n"                                   \
                     "vnop\n"                                   \
                     "vmulq.xyzw $vf28, $vf18, Q\n"             \
                     "sqc2 $vf17, 0x0(%1)\n"                    \
                     "vmulq.w $vf31, $vf0, Q\n"                 \
                     "vnop\n"                                   \
                     "vftoi4.xyzw $vf18, $vf28\n"               \
                     "vnop\n"                                   \
                     "sqc2 $vf31, 0x0(%8)\n"                    \
                     "vnop\n"                                   \
                     "sqc2 $vf18, 0x0(%2)\n"                    \
            :                                                   \
            : "r"(s0), "r"(s1), "r"(s2), "r"(v0), "r"(v1), "r"(v2), "r"(q0), "r"(q1), "r"(q2) \
            : "memory")

#define VU0_PROJECT_Q(s0, v0, q0)                \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"     \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n" \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n" \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n" \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vdiv Q, $vf0w, $vf16w\n"   \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vmulq.xyzw $vf26, $vf16, Q\n" \
                     "vmulq.w $vf31, $vf0, Q\n"  \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vftoi4.xyzw $vf16, $vf26\n" \
                     "sqc2 $vf31, 0x0(%2)\n"     \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "sqc2 $vf16, 0x0(%0)\n"     \
            :                                    \
            : "r"(s0), "r"(v0), "r"(q0)          \
            : "memory")

#define VU0_TRANSFORM(out, v0)                   \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"     \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n" \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n" \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n" \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "vnop\n"                    \
                     "sqc2 $vf16, 0x0(%0)\n"     \
            :                                    \
            : "r"(out), "r"(v0)                  \
            : "memory")

#define VU0_LOAD_COLOR(color) __asm__ volatile("lqc2 $vf17, 0x0(%0)\n" : : "r"(color))

#define VU0_COPY_SHADOW_VERTEX(vertex, screen, uv)  \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"        \
                     "lqc2 $vf18, 0x0(%2)\n"        \
                     "vnop\n"                       \
                     "sqc2 $vf17, 0x10(%0)\n"       \
                     "sqc2 $vf16, 0x20(%0)\n"       \
                     "sqc2 $vf18, 0x0(%0)\n"        \
            :                                       \
            : "r"(vertex), "r"(screen), "r"(uv))

typedef struct {
    f32 v[4];
} __attribute__((aligned(8))) ShadowColor;

extern const ShadowColor D_00354180;
extern sceVu0FMATRIX identity_matrix;

#define SPR_SHADOW_SCREEN ((sceVu0IVECTOR *)0x70000000)

void func_0010B188(ModelInstance *model, ModelInstance *caster, f32 scale) {
    sceVu0FMATRIX shadow;
    sceVu0FMATRIX bone;
    sceVu0FVECTOR delta;
    ShadowColor color;
    sceVu0FMATRIX shadow_bone;
    GifQword tag;
    GifQword tex_tag;
    sceVu0FMATRIX *bone_ptr;
    s32 first;
    s32 i;
    f32 range;
    f32 inv_size;
    f32 half_size;
    GifQword *start;
    GifCursor dst;
    ModelPartDef *part;
    s32 vert_count;
    s32 n;
    s32 last;
    s32 clipped;
    sceVu0IVECTOR *screen;
    sceVu0FVECTOR *point;
    sceVu0FVECTOR *uv;
    s32 w;
    f32 q;
    f32 u;
    f32 v;
    f32 angle;
    ModelStripHeader *strip;
    ModelStripVert *src;
    s32 strip_count;
    s32 tri_count;
    s32 adc;

    i = 0;
    range = *(f32 *)((u8 *)caster + 0x114) + 600.0f;
    inv_size = 1.0f / (scale * 100.0f);
    color = D_00354180;
    half_size = scale * 50.0f;
    first = 1;
    range = range * range;
    tag.words[1] = 0x302A4000;
    tag.words[2] = 0x412;
    tex_tag.words[0] = 0x8003;
    tex_tag.words[1] = 0x10004000;
    tex_tag.words[2] = 0xE;
    tag.words[3] = 0;
    tex_tag.words[3] = 0;
    bone_ptr = &bone;
    for (; i < model->part_count; i++) {
        sceVu0CopyMatrix(*bone_ptr, model->bones[i].mat);
        Vector_Subtract(delta, bone[3], (u8 *)caster + 0x90);
        if (range < delta[0] * delta[0] + delta[2] * delta[2]) {
            continue;
        }
        if (first) {
            first = 0;
            start = gif_packet_bufs[gif_packet_index];
            *start = tex_tag;
            dst.qw = start + 1;
            dst.pair[1].data = 0x8007F40599307840;
            dst.pair[1].reg = GS_REG_TEX0_1;
            dst.pair[0].data = 0x60;
            dst.pair[2].reg = GS_REG_CLAMP_1;
            dst.pair[0].reg = GS_REG_TEX1_1;
            dst.pair[2].data = 5;
            GifDma_SendSprChain((u32)start, 4);
            gif_packet_index = gif_packet_index == 0;
            start = gif_packet_bufs[gif_packet_index];
            dst.qw = start;
            angle = ((f32 *)caster->bones)[0x3D] + 3.1415927f;
            angle -= (s32)(angle / 6.2831855f) * 6.2831855f;
            sceVu0RotMatrixY(shadow, identity_matrix, angle - 3.1415927f);
            sceVu0TransMatrix(shadow, shadow, (u8 *)caster->bones + 0xE0);
            Matrix_Multiply(shadow, caster->world_mat, shadow);
            sceVu0InversMatrix(shadow, shadow);
        }
        part = &model->part_defs[i];
        Matrix_Multiply(*bone_ptr, world_view_matrix, *bone_ptr);
        vert_count = part->vert_count;
        bone[3][2] += 1000000.0f;
        if (vert_count >= 0x200) {
            clipped = 2;
            Vu0_LoadMatrix(*bone_ptr);
            point = part->verts;
            screen = (sceVu0IVECTOR *)gfx_work_buffer;
            uv = (sceVu0FVECTOR *)&ring_menu_storage;
            last = vert_count - 1;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                VU0_PROJECT_Q3(&screen[0], &screen[1], &screen[2], &point[0], &point[1], &point[2], &uv[0], &uv[1], &uv[2]);
                if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                    screen[0][3] |= 0x8000;
                } else if (screen[0][3] < 0) {
                    screen[0][3] = 0;
                } else if (screen[0][3] > 0xFF0) {
                    screen[0][3] = 0xFF0;
                }
                if ((u32)screen[1][2] > 0xFFFFFF || ((screen[1][0] | screen[1][1]) & 0xFFFF0000)) {
                    screen[1][3] |= 0x8000;
                } else if (screen[1][3] < 0) {
                    screen[1][3] = 0;
                } else if (screen[1][3] > 0xFF0) {
                    screen[1][3] = 0xFF0;
                }
                if ((u32)screen[2][2] > 0xFFFFFF || ((screen[2][0] | screen[2][1]) & 0xFFFF0000)) {
                    screen[2][3] |= 0x8000;
                } else if (screen[2][3] < 0) {
                    screen[2][3] = 0;
                } else if (screen[2][3] > 0xFF0) {
                    screen[2][3] = 0xFF0;
                }
                screen += 3;
                point += 3;
                uv += 3;
            }
            for (n = vert_count % 3 - 1; n != -1; n--) {
                VU0_PROJECT_Q(screen, point, uv);
                if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                    screen[0][3] |= 0x8000;
                } else if (screen[0][3] < 0) {
                    screen[0][3] = 0;
                } else if (screen[0][3] > 0xFF0) {
                    screen[0][3] = 0xFF0;
                }
                screen++;
                point++;
                uv++;
            }
            uv = (sceVu0FVECTOR *)&ring_menu_storage;
            screen = (sceVu0IVECTOR *)gfx_work_buffer;
            Matrix_Multiply(shadow_bone, shadow, model->bones[i].mat);
            point = part->verts;
            Vu0_LoadMatrix(shadow_bone);
            for (n = last; n != -1; n--) {
                w = screen[0][3];
                if (w & 0x8000) {
                    clipped++;
                } else {
                    q = uv[0][3];
                    VU0_TRANSFORM(uv, point);
                    u = (uv[0][0] + half_size) * inv_size;
                    v = (uv[0][2] + half_size) * inv_size;
                    uv[0][2] = q;
                    uv[0][0] = u * q;
                    uv[0][1] = v * q;
                    if (u < -1.0f || u > 2.0f || v < -1.0f || v > 2.0f) {
                        screen[0][3] = w | 0x8000;
                        clipped++;
                    }
                }
                uv++;
                point++;
                screen++;
            }
            if (clipped < vert_count) {
                strip = part->strips;
                strip_count = part->strip_count;
                dst.qw = gif_packet_bufs[gif_packet_index];
                *dst.qw++ = tex_tag;
                dst.pair[1].data = 0x8007F40599307840;
                dst.pair[1].reg = GS_REG_TEX0_1;
                dst.pair[0].data = 0x60;
                dst.pair[0].reg = GS_REG_TEX1_1;
                dst.pair[2].data = 5;
                dst.pair[2].reg = GS_REG_CLAMP_1;
                dst.pair += 3;
                do {
                    tri_count = strip->tri_count;
                    src = (ModelStripVert *)(strip + 1);
                    adc = 0;
                    tag.words[0] = tri_count | 0x8000;
                    *dst.qw++ = tag;
                    VU0_LOAD_COLOR(&color);
                    do {
                        EE_PREFETCH(0, src + 1);
                        screen = (sceVu0IVECTOR *)gfx_work_buffer + src->vert_index;
                        uv = (sceVu0FVECTOR *)&ring_menu_storage + src->vert_index;
                        VU0_COPY_SHADOW_VERTEX(dst.strip_vert, screen, uv);
                        adc = ((adc << 1) & 7) | (((*screen)[3] & 0x8000) >> 15);
                        if (adc != 0) {
                            dst.strip_vert->xyz[3] |= 0x8000;
                        }
                        dst.strip_vert++;
                        src++;
                    } while (--tri_count != 0);
                    strip = (ModelStripHeader *)src;
                    GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], dst.qw - gif_packet_bufs[gif_packet_index]);
                    gif_packet_index = gif_packet_index == 0;
                    dst.qw = gif_packet_bufs[gif_packet_index];
                } while (--strip_count != 0);
            }
        } else {
            screen = SPR_SHADOW_SCREEN;
            clipped = 2;
            point = part->verts;
            Vu0_LoadMatrix(*bone_ptr);
            uv = (sceVu0FVECTOR *)&ring_menu_storage;
            last = vert_count - 1;
            for (n = vert_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                VU0_PROJECT_Q3(&screen[0], &screen[1], &screen[2], &point[0], &point[1], &point[2], &uv[0], &uv[1], &uv[2]);
                if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                    screen[0][3] |= 0x8000;
                } else if (screen[0][3] < 0) {
                    screen[0][3] = 0;
                } else if (screen[0][3] > 0xFF0) {
                    screen[0][3] = 0xFF0;
                }
                if ((u32)screen[1][2] > 0xFFFFFF || ((screen[1][0] | screen[1][1]) & 0xFFFF0000)) {
                    screen[1][3] |= 0x8000;
                } else if (screen[1][3] < 0) {
                    screen[1][3] = 0;
                } else if (screen[1][3] > 0xFF0) {
                    screen[1][3] = 0xFF0;
                }
                if ((u32)screen[2][2] > 0xFFFFFF || ((screen[2][0] | screen[2][1]) & 0xFFFF0000)) {
                    screen[2][3] |= 0x8000;
                } else if (screen[2][3] < 0) {
                    screen[2][3] = 0;
                } else if (screen[2][3] > 0xFF0) {
                    screen[2][3] = 0xFF0;
                }
                screen += 3;
                point += 3;
                uv += 3;
            }
            for (n = vert_count % 3 - 1; n != -1; n--) {
                VU0_PROJECT_Q(screen, point, uv);
                if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                    screen[0][3] |= 0x8000;
                } else if (screen[0][3] < 0) {
                    screen[0][3] = 0;
                } else if (screen[0][3] > 0xFF0) {
                    screen[0][3] = 0xFF0;
                }
                screen++;
                point++;
                uv++;
            }
            point = part->verts;
            uv = (sceVu0FVECTOR *)&ring_menu_storage;
            screen = SPR_SHADOW_SCREEN;
            VU0_LOAD_MATRIX_PRODUCT(shadow, model->bones[i].mat);
            for (n = last; n != -1; n--) {
                w = screen[0][3];
                if (w & 0x8000) {
                    clipped++;
                } else {
                    q = uv[0][3];
                    VU0_TRANSFORM(uv, point);
                    u = (uv[0][0] + half_size) * inv_size * q;
                    v = (uv[0][2] + half_size) * inv_size * q;
                    if (u < -1.0f || u > 2.0f || v < -1.0f || v > 2.0f) {
                        screen[0][3] = w | 0x8000;
                        clipped++;
                    } else {
                        uv[0][0] = u;
                        uv[0][1] = v;
                        uv[0][2] = q;
                    }
                }
                uv++;
                point++;
                screen++;
            }
            if (clipped < vert_count) {
                strip = part->strips;
                strip_count = part->strip_count;
                VU0_LOAD_COLOR(&color);
                for (;;) {
                    tri_count = strip->tri_count;
                    src = (ModelStripVert *)(strip + 1);
                    adc = 0;
                    tag.words[0] = tri_count | 0x8000;
                    *dst.qw++ = tag;
                    do {
                        EE_PREFETCH(0, src + 1);
                        screen = SPR_SHADOW_SCREEN + src->vert_index;
                        uv = (sceVu0FVECTOR *)&ring_menu_storage + src->vert_index;
                        VU0_COPY_SHADOW_VERTEX(dst.strip_vert, screen, uv);
                        adc = ((adc << 1) & 7) | (((*screen)[3] & 0x8000) >> 15);
                        if (adc != 0) {
                            dst.strip_vert->xyz[3] |= 0x8000;
                        }
                        dst.strip_vert++;
                        src++;
                    } while (--tri_count != 0);
                    strip = (ModelStripHeader *)src;
                    if (strip_count != 1
                            && (u8 *)dst.qw - (u8 *)start + strip->tri_count * sizeof(GifStripVertex) <= 0xFA0) {
                        strip_count--;
                        continue;
                    }
                    GifDma_SendSprChain((u32)start, dst.qw - start);
                    gif_packet_index = gif_packet_index == 0;
                    start = gif_packet_bufs[gif_packet_index];
                    dst.qw = start;
                    if (--strip_count == 0) {
                        break;
                    }
                }
            }
        }
    }
}
