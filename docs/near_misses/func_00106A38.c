/*
 * func_00106A38 (0x106A38): first draft, 379 off on an opcode-aligned diff (1,028
 * against 1,034 instructions). Not part of the build (docs/NEAR_MISSES.md says how to try
 * it). Needs func_00106230.headers.diff applied; the macros are func_00104D48's.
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
#include "game/ring.h"
void Vu0_ApplyMatrixNoTranslate(void *dst, void *matrix, void *vec);

/* Pass 1 vertex copy: screen position and lit colour; the unused operand is the environment
   map coordinate of the same normal, which pass 2 copies too. */
#define VU0_COPY_LIT_VERTEX(vertex, screen, color, uv) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "vnop\n"                          \
                     "vnop\n"                          \
                     "sqc2 $vf16, 0x20(%0)\n"          \
                     "sqc2 $vf17, 0x10(%0)\n"          \
            :                                          \
            : "r"(vertex), "r"(screen), "r"(color), "r"(uv))

#define VU0_COPY_ENV_VERTEX(vertex, screen, color, uv) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "lqc2 $vf18, 0x0(%3)\n"           \
                     "vnop\n"                          \
                     "sqc2 $vf16, 0x20(%0)\n"          \
                     "sqc2 $vf17, 0x10(%0)\n"          \
                     "sqc2 $vf18, 0x0(%0)\n"           \
            :                                          \
            : "r"(vertex), "r"(screen), "r"(color), "r"(uv))

/* Reflection of the eye vector about three normals (d = 2 * dot(eye, normal)), z + 1. */
#define VU0_REFLECT3(out, n0, n1, n2, d0, d1, d2, one, eye) \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"                  \
                     "qmtc2.ni %3, $vf31\n"                   \
                     "lqc2 $vf26, 0x0(%7)\n"                  \
                     "lqc2 $vf17, 0x0(%1)\n"                  \
                     "lqc2 $vf18, 0x0(%2)\n"                  \
                     "vmulx.xyz $vf16, $vf16, $vf31x\n"       \
                     "qmtc2.ni %4, $vf31\n"                   \
                     "qmtc2.ni %5, $vf27\n"                   \
                     "ctc2.ni %6, $vi21\n"                    \
                     "vsub.xyz $vf16, $vf16, $vf26\n"         \
                     "vmulx.xyz $vf17, $vf17, $vf31x\n"       \
                     "vmulx.xyz $vf18, $vf18, $vf27x\n"       \
                     "vnop\n"                                 \
                     "vaddi.z $vf16, $vf16, I\n"              \
                     "vsub.xyz $vf17, $vf17, $vf26\n"         \
                     "vsub.xyz $vf18, $vf18, $vf26\n"         \
                     "vnop\n"                                 \
                     "sqc2 $vf16, 0x0(%8)\n"                  \
                     "vaddi.z $vf17, $vf17, I\n"              \
                     "vaddi.z $vf18, $vf18, I\n"              \
                     "vnop\n"                                 \
                     "vnop\n"                                 \
                     "sqc2 $vf17, 0x10(%8)\n"                 \
                     "sqc2 $vf18, 0x20(%8)\n"                 \
            :                                                 \
            : "r"(n0), "r"(n1), "r"(n2), "r"(d0), "r"(d1), "r"(d2), "r"(one), "r"(eye), "r"(out) \
            : "memory")

#define VU0_REFLECT(out, n0, d0, eye)                   \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"            \
                     "qmtc2.ni %1, $vf31\n"             \
                     "lqc2 $vf18, 0x0(%2)\n"            \
                     "vnop\n"                           \
                     "vnop\n"                           \
                     "vmulx.xyz $vf16, $vf16, $vf31x\n" \
                     "vnop\n"                           \
                     "vnop\n"                           \
                     "vnop\n"                           \
                     "vsub.xyz $vf16, $vf16, $vf18\n"   \
                     "vnop\n"                           \
                     "vnop\n"                           \
                     "vnop\n"                           \
                     "sqc2 $vf16, 0x0(%3)\n"            \
            :                                           \
            : "r"(n0), "r"(d0), "r"(eye), "r"(out)      \
            : "memory")

typedef struct {
    sceVu0FMATRIX view;
    sceVu0FMATRIX light;
    u8 pad_80[8];
    s32 vert_count;
    s32 norm_count;
    GifQword tag;
    GifQword tex_tag;
    u8 pad_B0[0x24];
    ModelPartDef *part;
} SprDrawArea;

#define SPR_DRAW ((SprDrawArea *)0x70000000)

extern sceVu0FVECTOR D_002EEAC0[];

void func_00106A38(ModelInstance *model) {
    sceVu0FVECTOR eye;
    sceVu0FMATRIX light;
    sceVu0FVECTOR color = { 128.0f, 128.0f, 128.0f, 128.0f };
    sceVu0FVECTOR fog_near;
    sceVu0FVECTOR fog_far;
    sceVu0FMATRIX color_mat;
    sceVu0FVECTOR refl[3];
    s32 i;
    s32 first;
    u32 prim_bits;
    void *light_dirs;
    s32 part_index;
    ModelPartDef *part;
    ModelOp2Link *link;
    sceVu0IVECTOR *screen;
    sceVu0FVECTOR *point;
    sceVu0FVECTOR *uv;
    s32 n;
    s32 w;
    f32 d0, d1, d2;
    f32 r0, r1, r2;
    f32 x0, y0, x1, y1, x2, y2;
    ModelStripHeader *strip;
    ModelStripVert *src;
    GifCursor dst;
    s32 strip_count;
    s32 tri_count;
    s32 adc;
    u32 prim;
    s32 *col;
    s32 *pos;

    prim_bits = 0x100000;
    if (stage_control->fog.fog_on == 0) {
        prim_bits = 0;
    }
    SPR_DRAW->tex_tag.words[0] = 0x8003;
    SPR_DRAW->tag.words[2] = 0x412;
    SPR_DRAW->tex_tag.words[1] = 0x10004000;
    SPR_DRAW->tex_tag.words[2] = 0xE;
    first = 1;
    fog_near[3] = D_001FF330.v[2];
    i = 0;
    fog_far[3] = D_001FF330.v[3];
    SPR_DRAW->tex_tag.words[3] = 0;
    SPR_DRAW->tag.words[3] = 0;
    Vu0_LoadFogTerms(fog_near, fog_far);
    light_dirs = SPR_DRAW->light;
    for (; i < model->part_count; i++) {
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

        screen = (sceVu0IVECTOR *)gfx_work_buffer;
        part = &model->part_defs[part_index];
        link = &model->op2_extra[part_index];
        SPR_DRAW->vert_count = part->vert_count;
        SPR_DRAW->norm_count = part->norm_count;
        point = part->verts;
        SPR_DRAW->part = part;
        if (link->vert_count != 0) {
            Matrix_Multiply(SPR_DRAW->view, world_view_matrix, model->bones[link->part_id].mat);
            Vu0_LoadMatrix(SPR_DRAW->view);
            for (n = link->vert_count - 1; n != -1; n--) {
                Vu0_ProjectToScreenFog(screen[0], point[0]);
                if (screen[0][3] < 0) {
                    screen[0][3] = 0;
                } else if (screen[0][3] > 0xFF0) {
                    screen[0][3] = 0xFF0;
                }
                if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                    screen[0][3] |= 0x8000;
                }
                screen++;
                point++;
            }
        }

        SPR_DRAW->vert_count = SPR_DRAW->vert_count - link->vert_count;
        Matrix_Multiply(SPR_DRAW->view, world_view_matrix, model->bones[i].mat);
        Vu0_LoadMatrix(SPR_DRAW->view);
        n = SPR_DRAW->vert_count / 3;
        do {
            EE_PREFETCH(0, point + 3);
            Vu0_ProjectToScreenFog3(screen[0], screen[1], screen[2], point[0], point[1], point[2]);
            if (screen[0][3] < 0) {
                screen[0][3] = 0;
            } else if (screen[0][3] > 0xFF0) {
                screen[0][3] = 0xFF0;
            }
            w = screen[0][3];
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[0][3] = w;
            if (screen[1][3] < 0) {
                screen[1][3] = 0;
            } else if (screen[1][3] > 0xFF0) {
                screen[1][3] = 0xFF0;
            }
            w = screen[1][3];
            if ((u32)screen[1][2] > 0xFFFFFF || ((screen[1][0] | screen[1][1]) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[1][3] = w;
            if (screen[2][3] < 0) {
                screen[2][3] = 0;
            } else if (screen[2][3] > 0xFF0) {
                screen[2][3] = 0xFF0;
            }
            w = screen[2][3];
            if ((u32)screen[2][2] > 0xFFFFFF || ((screen[2][0] | screen[2][1]) & 0xFFFF0000)) {
                w |= 0x8000;
            }
            screen[2][3] = w;
            point += 3;
            screen += 3;
        } while (--n != 0);
        for (n = SPR_DRAW->vert_count % 3 - 1; n != -1; n--) {
            Vu0_ProjectToScreenFog(screen[0], point[0]);
            if (screen[0][3] < 0) {
                screen[0][3] = 0;
            } else if (screen[0][3] > 0xFF0) {
                screen[0][3] = 0xFF0;
            }
            if ((u32)screen[0][2] > 0xFFFFFF || ((screen[0][0] | screen[0][1]) & 0xFFFF0000)) {
                screen[0][3] |= 0x8000;
            }
            screen++;
            point++;
        }

        screen = (sceVu0IVECTOR *)D_002EEAC0;
        point = (sceVu0FVECTOR *)SPR_DRAW->part->norms;
        LightMatrix_Build(model, light, color_mat);
        Vu0_LoadLightColors(color_mat);
        if (link->vert_count != 0) {
            n = model->op2_extra[part_index].norm_count;
            Matrix_Multiply(light_dirs, light, model->bones[link->part_id].mat);
            Vu0_LoadLightDirections(light_dirs);
            for (n--; n != -1; n--) {
                VU0_LIGHT_COLOR_N(screen, point, color);
                screen++;
                point++;
            }
        }
        Matrix_Multiply(light_dirs, light, model->bones[i].mat);
        Vu0_LoadLightDirections(light_dirs);
        SPR_DRAW->norm_count = SPR_DRAW->norm_count - link->norm_count;
        for (n = SPR_DRAW->norm_count / 3 - 1; n != -1; n--) {
            EE_PREFETCH(0, point + 3);
            VU0_LIGHT_COLORS3(&point[0], &point[1], &point[2], color, color, color);
            VU0_STORE_COLORS3(&screen[0], &screen[1], &screen[2]);
            screen += 3;
            point += 3;
        }
        for (n = SPR_DRAW->norm_count % 3 - 1; n != -1; n--) {
            Vu0_LightColor(screen, point, color);
            screen++;
            point++;
        }

        if (model->bones[i].unk_79) {
            sceVu0InversMatrix(light, model->bones[i].mat);
            uv = (sceVu0FVECTOR *)&ring_menu_storage;
            Vector_ApplyMatrix(eye, light, &game_camera);
            Vu0_ApplyMatrixNoTranslate(eye, D_001FF180, eye);
            sceVu0Normalize(eye, eye);
            SPR_DRAW->norm_count = SPR_DRAW->part->norm_count;
            point = (sceVu0FVECTOR *)SPR_DRAW->part->norms;
            for (n = SPR_DRAW->norm_count / 3 - 1; n != -1; n--) {
                EE_PREFETCH(0, point + 3);
                d0 = eye[0] * point[0][0] + eye[1] * point[0][1] + eye[2] * point[0][2];
                d1 = eye[0] * point[1][0] + eye[1] * point[1][1] + eye[2] * point[1][2];
                d2 = eye[0] * point[2][0] + eye[1] * point[2][1] + eye[2] * point[2][2];
                d0 += d0;
                d1 += d1;
                d2 += d2;
                VU0_REFLECT3(refl, &point[0], &point[1], &point[2], d0, d1, d2, 1.0f, eye);
                r0 = 0.5f / sqrtf(refl[0][0] * refl[0][0] + refl[0][1] * refl[0][1] + refl[0][2] * refl[0][2]);
                r1 = 0.5f / sqrtf(refl[1][0] * refl[1][0] + refl[1][1] * refl[1][1] + refl[1][2] * refl[1][2]);
                r2 = 0.5f / sqrtf(refl[2][0] * refl[2][0] + refl[2][1] * refl[2][1] + refl[2][2] * refl[2][2]);
                point += 3;
                x0 = refl[0][0] * r0 + 0.5f;
                y0 = refl[0][1] * r0 + 0.5f;
                x1 = refl[1][0] * r1 + 0.5f;
                y1 = refl[1][1] * r1 + 0.5f;
                x2 = refl[2][0] * r2 + 0.5f;
                y2 = refl[2][1] * r2 + 0.5f;
                uv[0][0] = x0;
                uv[0][1] = y0;
                uv[0][2] = 1.0f;
                uv[1][0] = x1;
                uv[1][1] = y1;
                uv[1][2] = 1.0f;
                uv[2][0] = x2;
                uv[2][1] = y2;
                uv[2][2] = 1.0f;
                uv += 3;
            }
            for (n = SPR_DRAW->norm_count % 3 - 1; n != -1; n--) {
                d0 = eye[0] * point[0][0] + eye[1] * point[0][1] + eye[2] * point[0][2];
                d0 += d0;
                VU0_REFLECT(refl, &point[0], d0, eye);
                refl[0][2] += 1.0f;
                r0 = 0.5f / sqrtf(refl[0][0] * refl[0][0] + refl[0][1] * refl[0][1] + refl[0][2] * refl[0][2]);
                point++;
                uv[0][2] = 1.0f;
                uv[0][1] = refl[0][1] * r0 + 0.5f;
                uv[0][0] = refl[0][0] * r0 + 0.5f;
                uv++;
            }
        }

        if (first) {
            first = 0;
            sceGsSyncPath(0, 0);
        }

        prim = prim_bits | 0x30004000;
        strip = SPR_DRAW->part->strips;
        strip_count = SPR_DRAW->part->strip_count;
        do {
            tri_count = strip->tri_count;
            dst.qw = gif_packet_bufs[gif_packet_index];
            SPR_DRAW->tag.words[0] = tri_count | 0x8000;
            *dst.qw++ = SPR_DRAW->tex_tag;
            adc = 0;
            src = (ModelStripVert *)(strip + 1);
            dst.pair[1].reg = GS_REG_TEX0_1;
            dst.pair[1].data = strip->tex0;
            dst.pair[0].reg = GS_REG_TEX1_1;
            dst.pair[0].data = strip->tex1;
            dst.pair[2].reg = GS_REG_CLAMP_1;
            dst.pair[2].data = 0;
            dst.pair += 3;
            SPR_DRAW->tag.words[1] = ((strip->prim & 0x7FF) << 15) | prim;
            *dst.qw++ = SPR_DRAW->tag;
            do {
                EE_PREFETCH(0, src + 1);
                uv = (sceVu0FVECTOR *)&ring_menu_storage + src->norm_index;
                pos = (s32 *)((sceVu0IVECTOR *)gfx_work_buffer + src->vert_index);
                VU0_COPY_LIT_VERTEX(dst.strip_vert, pos, &D_002EEAC0[src->norm_index], uv);
                adc = ((adc << 1) & 7) | ((pos[3] & 0x8000) >> 15);
                if (adc != 0) {
                    dst.strip_vert->xyz[3] |= 0x8000;
                }
                tri_count--;
                dst.strip_vert->q = 1.0f;
                dst.strip_vert->st = src->st;
                src++;
                dst.strip_vert++;
            } while (tri_count != 0);
            if (first) {
                first = 0;
                sceGsSyncPath(0, 0);
            }
            strip = (ModelStripHeader *)src;
            GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], dst.qw - gif_packet_bufs[gif_packet_index]);
            gif_packet_index = gif_packet_index == 0;
        } while (--strip_count != 0);

        if (model->bones[i].unk_79) {
            strip = SPR_DRAW->part->strips;
            strip_count = SPR_DRAW->part->strip_count;
            do {
                tri_count = strip->tri_count;
                dst.qw = gif_packet_bufs[gif_packet_index];
                SPR_DRAW->tag.words[0] = tri_count | 0x8000;
                *dst.qw++ = SPR_DRAW->tex_tag;
                dst.pair[1].data = 0x8007CC05DD31F240;
                dst.pair[1].reg = GS_REG_TEX0_2;
                dst.pair[0].data = 0x60;
                dst.pair[0].reg = GS_REG_TEX1_2;
                dst.pair[2].reg = GS_REG_CLAMP_2;
                adc = 0;
                dst.pair[2].data = 0;
                src = (ModelStripVert *)(strip + 1);
                dst.pair += 3;
                SPR_DRAW->tag.words[1] = ((strip->prim & 0x7FF) << 15) | 0x31204000;
                *dst.qw++ = SPR_DRAW->tag;
                do {
                    EE_PREFETCH(0, src + 1);
                    uv = (sceVu0FVECTOR *)&ring_menu_storage + src->norm_index;
                    pos = (s32 *)((sceVu0IVECTOR *)gfx_work_buffer + src->vert_index);
                    VU0_COPY_ENV_VERTEX(dst.strip_vert, pos, &D_002EEAC0[src->norm_index], uv);
                    dst.strip_vert->xyz[2] += 2000;
                    w = dst.strip_vert->xyz[3];
                    adc = ((adc << 1) & 7) | ((pos[3] & 0x8000) >> 15);
                    dst.strip_vert->rgbaq[3] = w >> 5;
                    if (adc != 0) {
                        dst.strip_vert->xyz[3] = w | 0x8000;
                    }
                    dst.strip_vert++;
                    src++;
                } while (--tri_count != 0);
                strip = (ModelStripHeader *)src;
                GifDma_SendSprChain((u32)gif_packet_bufs[gif_packet_index], dst.qw - gif_packet_bufs[gif_packet_index]);
                gif_packet_index = gif_packet_index == 0;
            } while (--strip_count != 0);
        }
    }
}
