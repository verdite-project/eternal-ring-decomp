#ifndef ER_GAME_MATH_H
#define ER_GAME_MATH_H

#include "common.h"
#include "actor.h"
#include "sdk/libvu0.h"

/* Sine of 4096 steps of a full turn; the cosine of step i is entry i + 0x400. */
extern f32 sin_cos_table[];
extern sceVu0FMATRIX identity_matrix;
/* All sixteen elements zero: what a model's hidden parts are drawn with. */
extern sceVu0FMATRIX zero_matrix;

f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b);
void Math_StepToward(f32 *value, f32 target);
void Vu0_ProjectWorldToScreen(void *point, void *screen);
s32 Spell_FindStrongestElement(Spell *spell);
void Vector_CopyQuadword(void *dst, void *src);
void Vu0_ApplyMatrixNoTranslate(sceVu0FVECTOR dst, sceVu0FMATRIX mat, sceVu0FVECTOR vec);
void Vu0_LoadMatrix(void *matrix);
void Vu0_LoadLightDirections(void *rows);
void Vu0_LoadLightColors(void *matrix);
void Vu0_LoadFogTerms(void *first, void *second);
void Vu0_ProjectToScreen(void *screen, void *point);
void Vu0_ProjectToScreenFog(void *screen, void *point);
void Vu0_ProjectToScreen3(
        void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2);
void Vu0_ProjectToScreenFog3(
        void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2);
void Vu0_LightColor(void *color_out, void *normal, void *color);
void Vu0_LightColor3(void *color_out0, void *color_out1, void *color_out2, void *normal0,
        void *normal1, void *normal2, void *color0, void *color1, void *color2);
void Matrix_Multiply(void *dst, void *matrix, void *src);
void Vector_MultiplyComponents(void *dst, void *lhs, void *rhs);
void Vector_ToFixed4(void *dst, void *src);
void Vector_ToInt(void *dst, void *src);
void Vector_FromFixed4(void *dst, void *src);
void Vector_FromInt(void *dst, void *src);
void Vector_Add4(void *dst, void *lhs, void *rhs);
void Vector_Subtract4(void *dst, void *lhs, void *rhs);
void Vector_Scale4(void *dst, void *src, f32 scale);
void Vector_WeightedSum4(
        void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 *weights);
void Vector_Normalize(void *dst, void *src);
void Vector_Copy(void *dst, void *src);
void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
void Vector_Add(void *dst, void *lhs, void *rhs);
void Vector_Subtract(void *dst, void *lhs, void *rhs);
void Vector_Scale(void *dst, void *src, f32 scale);
void Vector_Cross(void *dst, void *lhs, void *rhs);

/* The VU0 macro-mode code of math/vu0.c, one macro per function. A host port needs a C version
   of each (VU0 arithmetic is not IEEE 754 at the edges). */
#define VU0_LOAD_MATRIX(matrix)              \
    __asm__ volatile("lqc2 $vf1, 0x0(%0)\n"  \
                     "lqc2 $vf2, 0x10(%0)\n" \
                     "lqc2 $vf3, 0x20(%0)\n" \
                     "lqc2 $vf4, 0x30(%0)\n" \
            :                                \
            : "r"(matrix))

/* dst = the matrix Vu0_LoadMatrix left in vf1-vf4 times src, for one vector and for three */
#define VU0_APPLY_LOADED_MATRIX(dst, src)                \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"             \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(dst), "r"(src)                         \
            : "memory")

#define VU0_APPLY_LOADED_MATRIX3(dst0, dst1, dst2, src0, src1, src2)           \
    __asm__ volatile("lqc2 $vf16, 0x0(%3)\n"                                   \
                     "lqc2 $vf17, 0x0(%4)\n"                                   \
                     "lqc2 $vf18, 0x0(%5)\n"                                   \
                     "vnop\n"                                                  \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"                         \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"                        \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"                        \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"                       \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"                         \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"                        \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"                        \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"                       \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"                         \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"                        \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"                        \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"                       \
                     "sqc2 $vf16, 0x0(%0)\n"                                   \
                     "sqc2 $vf17, 0x0(%1)\n"                                   \
                     "vnop\n"                                                  \
                     "sqc2 $vf18, 0x0(%2)\n"                                   \
            :                                                                  \
            : "r"(dst0), "r"(dst1), "r"(dst2), "r"(src0), "r"(src1), "r"(src2) \
            : "memory")

/* The edges a - b and c - b of a triangle and their cross product (the unnormalised normal) */
#define VU0_TRIANGLE_EDGES_NORMAL(edge_a, edge_c, normal, a, b, c)          \
    __asm__ volatile("lqc2 $vf16, 0(%3)\n"                                  \
                     "lqc2 $vf17, 0(%4)\n"                                  \
                     "lqc2 $vf18, 0(%5)\n"                                  \
                     "vnop\n"                                               \
                     "vnop\n"                                               \
                     "vsub.xyz $vf19, $vf16, $vf17\n"                       \
                     "vsub.xyz $vf20, $vf18, $vf17\n"                       \
                     "vnop\n"                                               \
                     "vnop\n"                                               \
                     "vnop\n"                                               \
                     "vopmula.xyz ACC, $vf19, $vf20\n"                      \
                     "vopmsub.xyz $vf16, $vf20, $vf19\n"                    \
                     "sqc2 $vf19, 0(%0)\n"                                  \
                     "sqc2 $vf20, 0(%1)\n"                                  \
                     "vnop\n"                                               \
                     "sqc2 $vf16, 0(%2)\n"                                  \
            :                                                               \
            : "r"(edge_a), "r"(edge_c), "r"(normal), "r"(a), "r"(b), "r"(c) \
            : "memory")

/* v.xyz = v.xyz * v.xyz */
#define VU0_VECTOR_SQUARE_XYZ(v)                      \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"          \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "vmul.xyz $vf16, $vf16, $vf16\n" \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "sqc2 $vf16, 0x0(%0)\n"          \
            :                                         \
            : "r"(v)                                  \
            : "memory")

/* Load the matrix product into the VU0 projection registers. */
#define VU0_LOAD_MATRIX_PRODUCT(lhs, rhs)                \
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
            : "r"(lhs), "r"(rhs))

/* Project positions and write the reciprocal W into component 3 of each texture vector. */
#define VU0_PROJECT_Q3(s0, s1, s2, v0, v1, v2, q0, q1, q2)                                    \
    __asm__ volatile("lqc2 $vf16, 0x0(%3)\n"                                                  \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"                                        \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"                                       \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"                                      \
                     "lqc2 $vf17, 0x0(%4)\n"                                                  \
                     "lqc2 $vf18, 0x0(%5)\n"                                                  \
                     "vnop\n"                                                                 \
                     "vdiv Q, $vf0w, $vf16w\n"                                                \
                     "vnop\n"                                                                 \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"                                        \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"                                       \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"                                      \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"                                        \
                     "vmulq.xyzw $vf26, $vf16, Q\n"                                           \
                     "vmulq.w $vf31, $vf0, Q\n"                                               \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"                                       \
                     "vdiv Q, $vf0w, $vf17w\n"                                                \
                     "vnop\n"                                                                 \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"                                       \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"                                      \
                     "vftoi4.xyzw $vf16, $vf26\n"                                             \
                     "sqc2 $vf31, 0x0(%6)\n"                                                  \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vmulq.xyzw $vf27, $vf17, Q\n"                                           \
                     "vmulq.w $vf31, $vf0, Q\n"                                               \
                     "vdiv Q, $vf0w, $vf18w\n"                                                \
                     "sqc2 $vf16, 0x0(%0)\n"                                                  \
                     "vnop\n"                                                                 \
                     "vftoi4.xyzw $vf17, $vf27\n"                                             \
                     "sqc2 $vf31, 0x0(%7)\n"                                                  \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vmulq.xyzw $vf28, $vf18, Q\n"                                           \
                     "sqc2 $vf17, 0x0(%1)\n"                                                  \
                     "vmulq.w $vf31, $vf0, Q\n"                                               \
                     "vnop\n"                                                                 \
                     "vftoi4.xyzw $vf18, $vf28\n"                                             \
                     "vnop\n"                                                                 \
                     "sqc2 $vf31, 0x0(%8)\n"                                                  \
                     "vnop\n"                                                                 \
                     "sqc2 $vf18, 0x0(%2)\n"                                                  \
            :                                                                                 \
            : "r"(s0), "r"(s1), "r"(s2), "r"(v0), "r"(v1), "r"(v2), "r"(q0), "r"(q1), "r"(q2) \
            : "memory")

#define VU0_PROJECT_Q(s0, v0, q0)                        \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"             \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vdiv Q, $vf0w, $vf16w\n"           \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulq.xyzw $vf26, $vf16, Q\n"      \
                     "vmulq.w $vf31, $vf0, Q\n"          \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf16, $vf26\n"        \
                     "sqc2 $vf31, 0x0(%2)\n"             \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(s0), "r"(v0), "r"(q0)                  \
            : "memory")

/* A VU0 load reads the entire quadword. An array operand changes the stack layout. */
#define VU0_QUADWORD(addr) (*(const Uint128 *)(addr))

/* Only the texture vector is written. A global memory clobber would reload the clip flag. */
#define VU0_TRANSFORM_SHADOW_VERTEX(out, v0)             \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"             \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, %0\n"                  \
            : "=m"(*(out))                               \
            : "r"(v0), "m"(VU0_QUADWORD(v0)))

#define VU0_LOAD_STRIP_COLOR(color) \
    __asm__ volatile("lqc2 $vf17, 0x0(%0)\n" : : "r"(color) : "memory")

/* The VU colour persists for one strip. Each vertex receives it and the projected position. */
#define VU0_COPY_STRIP_VERTEX(vertex, screen)            \
    __asm__ volatile("lqc2 $vf16, %2\n"                  \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf17, %0\n"                  \
                     "sqc2 $vf16, %1\n"                  \
            : "=m"((vertex)->rgbaq), "=m"((vertex)->xyz) \
            : "m"(*(screen)))

/* The flat draw supplies both addresses explicitly to keep the packet cursor increment separate. */
#define VU0_COPY_FLAT_VERTEX(vertex, screen)  \
    __asm__ volatile("lqc2 $vf16, 0x0(%2)\n"  \
                     "vnop\n"                 \
                     "vnop\n"                 \
                     "sqc2 $vf17, 0x0(%1)\n"  \
                     "sqc2 $vf16, 0x10(%1)\n" \
            : "=m"(*(vertex))                 \
            : "r"(vertex), "r"(screen), "m"(*(screen)))

/* Both loads use addresses, so the memory clobber covers their inputs. */
#define VU0_COPY_SKY_VERTEX(vertex, screen, color)       \
    __asm__ volatile("lqc2 $vf16, 0(%2)\n"               \
                     "lqc2 $vf17, 0(%3)\n"               \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, %0\n"                  \
                     "sqc2 $vf17, %1\n"                  \
            : "=m"((vertex)->xyz), "=m"((vertex)->rgbaq) \
            : "r"(screen), "r"(color)                    \
            : "memory")

#define VU0_COPY_TEXTURED_SHADOW_VERTEX(vertex, screen, uv) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"                \
                     "lqc2 $vf18, 0x0(%2)\n"                \
                     "vnop\n"                               \
                     "sqc2 $vf17, 0x10(%0)\n"               \
                     "sqc2 $vf16, 0x20(%0)\n"               \
                     "sqc2 $vf18, 0x0(%0)\n"                \
            :                                               \
            : "r"(vertex), "r"(screen), "r"(uv)             \
            : "memory")

#define VU0_LOAD_STRIP_POS(screen) \
    __asm__ volatile("lqc2 $vf16, %0\n" : : "m"(VU0_QUADWORD(screen)))

#define VU0_STORE_STRIP_VERTEX(vertex)  \
    __asm__ volatile("vnop\n"           \
                     "sqc2 $vf17, %0\n" \
                     "sqc2 $vf16, %1\n" \
            : "=m"((vertex)->rgbaq), "=m"((vertex)->xyz))

#define VU0_COPY_LIT_VERTEX(vertex, screen, color) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"       \
                     "lqc2 $vf17, 0x0(%2)\n"       \
                     "vnop\n"                      \
                     "vnop\n"                      \
                     "sqc2 $vf16, 0x20(%0)\n"      \
                     "sqc2 $vf17, 0x10(%0)\n"      \
            :                                      \
            : "r"(vertex), "r"(screen), "r"(color) \
            : "memory")

#define VU0_LOAD_LIT_VERTEX(screen, color)   \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n" \
                     "lqc2 $vf17, 0x0(%1)\n" \
            :                                \
            : "r"(screen), "r"(color)        \
            : "memory")
#define VU0_STORE_LIT_VERTEX(vertex)    \
    __asm__ volatile("vnop\n"           \
                     "sqc2 $vf16, %0\n" \
                     "sqc2 $vf17, %1\n" \
            : "=m"((vertex)->xyz), "=m"((vertex)->rgbaq))

#define VU0_LIGHT_COLORS3(normal0, normal1, normal2, color0, color1, color2) \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"                                 \
                     "lqc2 $vf17, 0x0(%1)\n"                                 \
                     "lqc2 $vf18, 0x0(%2)\n"                                 \
            :                                                                \
            : "r"(normal0), "r"(normal1), "r"(normal2));                     \
    __asm__ volatile("lqc2 $vf19, 0x0(%0)\n"                                 \
                     "lqc2 $vf20, 0x0(%1)\n"                                 \
                     "lqc2 $vf21, 0x0(%2)\n"                                 \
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
            : "r"(color0), "r"(color1), "r"(color2))

#define VU0_STORE_COLORS3(color_out0, color_out1, color_out2)   \
    __asm__ volatile("vnop\n"                                   \
                     "vnop\n"                                   \
                     "vnop\n"                                   \
                     "sqc2 $vf16, 0x0(%0)\n"                    \
                     "sqc2 $vf17, 0x0(%1)\n"                    \
                     "sqc2 $vf18, 0x0(%2)\n"                    \
            :                                                   \
            : "r"(color_out0), "r"(color_out1), "r"(color_out2) \
            : "memory")

#define VU0_LIGHT_COLOR_N(color_out, normal, color)      \
    __asm__ volatile("lqc2 $vf16, 0(%0)\n"               \
                     "lqc2 $vf19, 0(%1)\n"               \
            :                                            \
            : "r"(normal), "r"(color));                  \
    __asm__ volatile("vmulax.xyzw ACC, $vf5, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf6, $vf16y\n"  \
                     "vmaddz.xyzw $vf16, $vf7, $vf16z\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmaxx.xyzw $vf16, $vf16, $vf0x\n"  \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
            :                                            \
            :);                                          \
    __asm__ volatile("vmulax.xyzw ACC, $vf8, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf9, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf10, $vf16z\n" \
                     "vmaddw.xyzw $vf16, $vf11, $vf0w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmul.xyzw $vf16, $vf16, $vf19\n"   \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi0.xyzw $vf16, $vf16\n"        \
            :                                            \
            :);                                          \
    __asm__ volatile("vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0(%0)\n"               \
            :                                            \
            : "r"(color_out)                             \
            : "memory")

/* Retail computes all three addresses in both passes. Only the overlay loads the UV. */
#define VU0_COPY_ENV_BASE_VERTEX(vertex, screen, color, unused_uv) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"                       \
                     "lqc2 $vf17, 0x0(%2)\n"                       \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "sqc2 $vf16, 0x20(%0)\n"                      \
                     "sqc2 $vf17, 0x10(%0)\n"                      \
            :                                                      \
            : "r"(vertex), "r"(screen), "r"(color), "r"(unused_uv) \
            : "memory")

#define VU0_COPY_ENV_OVERLAY_VERTEX(vertex, screen, color, uv) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"                   \
                     "lqc2 $vf17, 0x0(%2)\n"                   \
                     "lqc2 $vf18, 0x0(%3)\n"                   \
                     "vnop\n"                                  \
                     "sqc2 $vf16, 0x20(%0)\n"                  \
                     "sqc2 $vf17, 0x10(%0)\n"                  \
                     "sqc2 $vf18, 0x0(%0)\n"                   \
            :                                                  \
            : "r"(vertex), "r"(screen), "r"(color), "r"(uv)    \
            : "memory")

/* Reflection of the eye vector about three normals (d = 2 * dot(eye, normal)), z + 1. */
#define VU0_REFLECT3(out, n0, n1, n2, d0, d1, d2, one, eye)                                      \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"                                                     \
                     "qmtc2.ni %3, $vf31\n"                                                      \
                     "lqc2 $vf26, 0x0(%7)\n"                                                     \
                     "lqc2 $vf17, 0x0(%1)\n"                                                     \
                     "lqc2 $vf18, 0x0(%2)\n"                                                     \
                     "vmulx.xyz $vf16, $vf16, $vf31x\n"                                          \
                     "qmtc2.ni %4, $vf31\n"                                                      \
                     "qmtc2.ni %5, $vf27\n"                                                      \
                     "ctc2.ni %6, $vi21\n"                                                       \
                     "vsub.xyz $vf16, $vf16, $vf26\n"                                            \
                     "vmulx.xyz $vf17, $vf17, $vf31x\n"                                          \
                     "vmulx.xyz $vf18, $vf18, $vf27x\n"                                          \
                     "vnop\n"                                                                    \
                     "vaddi.z $vf16, $vf16, I\n"                                                 \
                     "vsub.xyz $vf17, $vf17, $vf26\n"                                            \
                     "vsub.xyz $vf18, $vf18, $vf26\n"                                            \
                     "vnop\n"                                                                    \
                     "sqc2 $vf16, 0x0(%8)\n"                                                     \
                     "vaddi.z $vf17, $vf17, I\n"                                                 \
                     "vaddi.z $vf18, $vf18, I\n"                                                 \
                     "vnop\n"                                                                    \
                     "vnop\n"                                                                    \
                     "sqc2 $vf17, 0x10(%8)\n"                                                    \
                     "sqc2 $vf18, 0x20(%8)\n"                                                    \
            :                                                                                    \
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

#define VU0_LOAD_LIGHT_DIRECTIONS(rows)      \
    __asm__ volatile("lqc2 $vf5, 0x0(%0)\n"  \
                     "lqc2 $vf6, 0x10(%0)\n" \
                     "lqc2 $vf7, 0x20(%0)\n" \
            :                                \
            : "r"(rows))

#define VU0_LOAD_LIGHT_COLORS(matrix)         \
    __asm__ volatile("lqc2 $vf8, 0x0(%0)\n"   \
                     "lqc2 $vf9, 0x10(%0)\n"  \
                     "lqc2 $vf10, 0x20(%0)\n" \
                     "lqc2 $vf11, 0x30(%0)\n" \
            :                                 \
            : "r"(matrix))

#define VU0_LOAD_FOG_TERMS(first, second)    \
    __asm__ volatile("lqc2 $vf12, 0x0(%0)\n" \
                     "lqc2 $vf13, 0x0(%1)\n" \
            :                                \
            : "r"(first), "r"(second))

#define VU0_PROJECT_TO_SCREEN(screen, point)             \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"             \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vdiv Q, $vf0w, $vf16w\n"           \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulq.xyzw $vf26, $vf16, Q\n"      \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf16, $vf26\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(screen), "r"(point)                    \
            : "memory")

#define VU0_PROJECT_TO_SCREEN_FOG(screen, point)         \
    __asm__ volatile("lqc2 $vf16, 0(%1)\n"               \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vdiv Q, $vf0w, $vf16w\n"           \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmula.w ACC, $vf12, $vf0\n"        \
                     "vmaddq.w $vf26, $vf13, Q\n"        \
                     "vmulq.xyz $vf26, $vf16, Q\n"       \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf16, $vf26\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0(%0)"                 \
            :                                            \
            : "r"(screen), "r"(point))

/* VU0_PROJECT_TO_SCREEN that also copies one quadword (a vertex colour) from src to dst while the
   division runs. */
#define VU0_PROJECT_TO_SCREEN_COPY(screen, point, dst, src) \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"                \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"      \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"     \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"     \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"    \
                     "lqc2 $vf17, 0x0(%3)\n"                \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vdiv Q, $vf0w, $vf16w\n"              \
                     "sqc2 $vf17, 0x0(%2)\n"                \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vmulq.xyzw $vf26, $vf16, Q\n"         \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vftoi4.xyzw $vf16, $vf26\n"           \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "vnop\n"                               \
                     "sqc2 $vf16, 0x0(%0)\n"                \
            :                                               \
            : "r"(screen), "r"(point), "r"(dst), "r"(src)   \
            : "memory")

/* Batch projection leaves the scratchpad out of the clobber list. Retail tests the first
   screen x coordinate before the loop. */
#define VU0_PROJECT_TO_SCREEN3_BATCH(screen0, screen1, screen2, point0, point1, point2) \
    __asm__ volatile("lqc2 $vf16, 0(%3)\n"                                              \
                     "lqc2 $vf17, 0(%4)\n"                                              \
                     "lqc2 $vf18, 0(%5)\n"                                              \
                     "vnop\n"                                                           \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"                                  \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"                                 \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"                                 \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"                                \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"                                  \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"                                 \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"                                 \
                     "vdiv Q, $vf0w, $vf16w\n"                                          \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"                                \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"                                  \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"                                 \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"                                 \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"                                \
                     "vnop\n"                                                           \
                     "vmulq.xyzw $vf26, $vf16, Q\n"                                     \
                     "vdiv Q, $vf0w, $vf17w\n"                                          \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vftoi4.xyzw $vf16, $vf26\n"                                       \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vmulq.xyzw $vf27, $vf17, Q\n"                                     \
                     "vdiv Q, $vf0w, $vf18w\n"                                          \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vftoi4.xyzw $vf17, $vf27\n"                                       \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vmulq.xyzw $vf28, $vf18, Q\n"                                     \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vnop\n"                                                           \
                     "vftoi4.xyzw $vf18, $vf28\n"                                       \
                     "vnop\n"                                                           \
                     "sqc2 $vf16, 0(%0)\n"                                              \
                     "sqc2 $vf17, 0(%1)\n"                                              \
                     "sqc2 $vf18, 0(%2)\n"                                              \
            :                                                                           \
            : "r"(screen0), "r"(screen1), "r"(screen2), "r"(point0), "r"(point1), "r"(point2))

/* The shadow pass computes its three destination addresses between projection and storage. */
#define VU0_PROJECT3_LOAD(point0, point1, point2)        \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"             \
                     "lqc2 $vf17, 0x0(%1)\n"             \
                     "lqc2 $vf18, 0x0(%2)\n"             \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"  \
                     "vdiv Q, $vf0w, $vf16w\n"           \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"  \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n" \
                     "vnop\n"                            \
                     "vmulq.xyzw $vf26, $vf16, Q\n"      \
                     "vdiv Q, $vf0w, $vf17w\n"           \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf16, $vf26\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulq.xyzw $vf27, $vf17, Q\n"      \
                     "vdiv Q, $vf0w, $vf18w\n"           \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf17, $vf27\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulq.xyzw $vf28, $vf18, Q\n"      \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf18, $vf28"          \
            :                                            \
            : "r"(point0), "r"(point1), "r"(point2))

#define VU0_PROJECT3_STORE(screen0, screen1, screen2)  \
    __asm__ volatile("vnop\n"                          \
                     "vnop\n"                          \
                     "vnop\n"                          \
                     "sqc2 $vf16, 0x0(%0)\n"           \
                     "sqc2 $vf17, 0x0(%1)\n"           \
                     "sqc2 $vf18, 0x0(%2)"             \
            :                                          \
            : "r"(screen0), "r"(screen1), "r"(screen2) \
            : "memory")

#define VU0_PROJECT_TO_SCREEN3(screen0, screen1, screen2, point0, point1, point2)             \
    __asm__ volatile("lqc2 $vf16, 0(%3)\n"                                                    \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"                                        \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"                                       \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"                                      \
                     "lqc2 $vf17, 0(%4)\n"                                                    \
                     "lqc2 $vf18, 0(%5)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vdiv Q, $vf0w, $vf16w\n"                                                \
                     "vnop\n"                                                                 \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"                                        \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"                                       \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"                                      \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"                                        \
                     "vmulq.xyzw $vf26, $vf16, Q\n"                                           \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"                                       \
                     "vdiv Q, $vf0w, $vf17w\n"                                                \
                     "vnop\n"                                                                 \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"                                       \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"                                      \
                     "vftoi4.xyzw $vf16, $vf26\n"                                             \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vmulq.xyzw $vf27, $vf17, Q\n"                                           \
                     "vdiv Q, $vf0w, $vf18w\n"                                                \
                     "sqc2 $vf16, 0(%0)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vftoi4.xyzw $vf17, $vf27\n"                                             \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vmulq.xyzw $vf28, $vf18, Q\n"                                           \
                     "sqc2 $vf17, 0(%1)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vftoi4.xyzw $vf18, $vf28\n"                                             \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "sqc2 $vf18, 0(%2)\n"                                                    \
            :                                                                                 \
            : "r"(screen0), "r"(screen1), "r"(screen2), "r"(point0), "r"(point1), "r"(point2) \
            : "memory")

#define VU0_PROJECT_TO_SCREEN_FOG3(screen0, screen1, screen2, point0, point1, point2)         \
    __asm__ volatile("lqc2 $vf16, 0(%3)\n"                                                    \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"                                        \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"                                       \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"                                      \
                     "lqc2 $vf17, 0(%4)\n"                                                    \
                     "lqc2 $vf18, 0(%5)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vdiv Q, $vf0w, $vf16w\n"                                                \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"                                        \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"                                       \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"                                      \
                     "vnop\n"                                                                 \
                     "vmula.w ACC, $vf12, $vf0\n"                                             \
                     "vmaddq.w $vf26, $vf13, Q\n"                                             \
                     "vmulq.xyz $vf26, $vf16, Q\n"                                            \
                     "vdiv Q, $vf0w, $vf17w\n"                                                \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"                                        \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"                                       \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"                                      \
                     "vftoi4.xyzw $vf16, $vf26\n"                                             \
                     "vmula.w ACC, $vf12, $vf0\n"                                             \
                     "vmaddq.w $vf27, $vf13, Q\n"                                             \
                     "vmulq.xyz $vf27, $vf17, Q\n"                                            \
                     "vdiv Q, $vf0w, $vf18w\n"                                                \
                     "sqc2 $vf16, 0(%0)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vftoi4.xyzw $vf17, $vf27\n"                                             \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vmula.w ACC, $vf12, $vf0\n"                                             \
                     "vmaddq.w $vf28, $vf13, Q\n"                                             \
                     "vmulq.xyz $vf28, $vf18, Q\n"                                            \
                     "sqc2 $vf17, 0(%1)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vftoi4.xyzw $vf18, $vf28\n"                                             \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "sqc2 $vf18, 0(%2)\n"                                                    \
            :                                                                                 \
            : "r"(screen0), "r"(screen1), "r"(screen2), "r"(point0), "r"(point1), "r"(point2) \
            : "memory")

#define VU0_LIGHT_COLOR(color_out, normal, color)        \
    __asm__ volatile("lqc2 $vf16, 0(%1)\n"               \
                     "lqc2 $vf19, 0(%2)\n"               \
                     "vmulax.xyzw ACC, $vf5, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf6, $vf16y\n"  \
                     "vmaddz.xyzw $vf16, $vf7, $vf16z\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmaxx.xyzw $vf16, $vf16, $vf0x\n"  \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulax.xyzw ACC, $vf8, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf9, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf10, $vf16z\n" \
                     "vmaddw.xyzw $vf16, $vf11, $vf0w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmul.xyzw $vf16, $vf16, $vf19\n"   \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi0.xyzw $vf16, $vf16\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0(%0)\n"               \
            :                                            \
            : "r"(color_out), "r"(normal), "r"(color)    \
            : "memory")

#define VU0_LIGHT_COLOR3(                                                                      \
        color_out0, color_out1, color_out2, normal0, normal1, normal2, color0, color1, color2) \
    __asm__ volatile("lqc2 $vf16, 0(%3)\n"                                                     \
                     "vmulax.xyzw ACC, $vf5, $vf16x\n"                                         \
                     "vmadday.xyzw ACC, $vf6, $vf16y\n"                                        \
                     "vmaddz.xyzw $vf16, $vf7, $vf16z\n"                                       \
                     "lqc2 $vf17, 0(%4)\n"                                                     \
                     "vmulax.xyzw ACC, $vf5, $vf17x\n"                                         \
                     "vmadday.xyzw ACC, $vf6, $vf17y\n"                                        \
                     "vmaddz.xyzw $vf17, $vf7, $vf17z\n"                                       \
                     "vmaxx.xyzw $vf16, $vf16, $vf0x\n"                                        \
                     "lqc2 $vf19, 0(%6)\n"                                                     \
                     "lqc2 $vf18, 0(%5)\n"                                                     \
                     "vmulax.xyzw ACC, $vf8, $vf16x\n"                                         \
                     "vmadday.xyzw ACC, $vf9, $vf16y\n"                                        \
                     "vmaddaz.xyzw ACC, $vf10, $vf16z\n"                                       \
                     "vmaddw.xyzw $vf16, $vf11, $vf0w\n"                                       \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n"                                         \
                     "vmadday.xyzw ACC, $vf6, $vf18y\n"                                        \
                     "vmaddz.xyzw $vf18, $vf7, $vf18z\n"                                       \
                     "vmaxx.xyzw $vf17, $vf17, $vf0x\n"                                        \
                     "vmul.xyzw $vf16, $vf16, $vf19\n"                                         \
                     "vmulax.xyzw ACC, $vf8, $vf17x\n"                                         \
                     "vmadday.xyzw ACC, $vf9, $vf17y\n"                                        \
                     "vmaddaz.xyzw ACC, $vf10, $vf17z\n"                                       \
                     "vmaddw.xyzw $vf17, $vf11, $vf0w\n"                                       \
                     "vftoi0.xyzw $vf16, $vf16\n"                                              \
                     "vmaxx.xyzw $vf18, $vf18, $vf0x\n"                                        \
                     "lqc2 $vf20, 0(%7)\n"                                                     \
                     "vmul.xyzw $vf17, $vf17, $vf20\n"                                         \
                     "sqc2 $vf16, 0(%0)\n"                                                     \
                     "vmulax.xyzw ACC, $vf8, $vf18x\n"                                         \
                     "vmadday.xyzw ACC, $vf9, $vf18y\n"                                        \
                     "vmaddaz.xyzw ACC, $vf10, $vf18z\n"                                       \
                     "vmaddw.xyzw $vf18, $vf11, $vf0w\n"                                       \
                     "vftoi0.xyzw $vf17, $vf17\n"                                              \
                     "vnop\n"                                                                  \
                     "lqc2 $vf21, 0(%8)\n"                                                     \
                     "vmul.xyzw $vf18, $vf18, $vf21\n"                                         \
                     "sqc2 $vf17, 0(%1)\n"                                                     \
                     "vnop\n"                                                                  \
                     "vnop\n"                                                                  \
                     "vftoi0.xyzw $vf18, $vf18\n"                                              \
                     "vnop\n"                                                                  \
                     "vnop\n"                                                                  \
                     "vnop\n"                                                                  \
                     "sqc2 $vf18, 0(%2)\n"                                                     \
            :                                                                                  \
            : "r"(color_out0), "r"(color_out1), "r"(color_out2), "r"(normal0), "r"(normal1),   \
            "r"(normal2), "r"(color0), "r"(color1), "r"(color2)                                \
            : "memory")

#define VU0_MATRIX_MULTIPLY(dst, matrix, src)            \
    __asm__ volatile("lqc2 $vf1, 0x0(%1)\n"              \
                     "lqc2 $vf2, 0x10(%1)\n"             \
                     "lqc2 $vf3, 0x20(%1)\n"             \
                     "lqc2 $vf4, 0x30(%1)\n"             \
                     "lqc2 $vf22, 0x0(%2)\n"             \
                     "lqc2 $vf23, 0x10(%2)\n"            \
                     "lqc2 $vf24, 0x20(%2)\n"            \
                     "lqc2 $vf25, 0x30(%2)\n"            \
                     "vmulax.xyzw ACC, $vf1, $vf22x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf22y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf22z\n"  \
                     "vmaddw.xyzw $vf22, $vf4, $vf22w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf23x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf23y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf23z\n"  \
                     "vmaddw.xyzw $vf23, $vf4, $vf23w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf24x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf24y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf24z\n"  \
                     "vmaddw.xyzw $vf24, $vf4, $vf24w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf25x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf25y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf25z\n"  \
                     "vmaddw.xyzw $vf25, $vf4, $vf25w\n" \
                     "sqc2 $vf22, 0x0(%0)\n"             \
                     "sqc2 $vf23, 0x10(%0)\n"            \
                     "sqc2 $vf24, 0x20(%0)\n"            \
                     "sqc2 $vf25, 0x30(%0)\n"            \
            :                                            \
            : "r"(dst), "r"(matrix), "r"(src)            \
            : "memory")

/* Multiplies a matrix in place by the one VU0_LOAD_MATRIX loaded, with the pipeline waits of the
   bone hierarchy pass. Six statements, not one: the compiler counts each asm statement as one
   instruction when it pads short loops, and the hierarchy loop is not padded. */
#define VU0_MATRIX_MULTIPLY_IN_PLACE(matrix)               \
    __asm__ volatile("lqc2 $vf22, 0x0(%0)\n"               \
                     "lqc2 $vf23, 0x10(%0)\n"              \
                     "lqc2 $vf24, 0x20(%0)\n"              \
                     "lqc2 $vf25, 0x30(%0)\n"              \
            :                                              \
            : "r"(matrix));                                \
    __asm__ volatile("vnop\n"                              \
                     "vnop\n"                              \
                     "vnop\n"                              \
                     "vmulax.xyzw ACC, $vf1, $vf22x\n"     \
                     "vmadday.xyzw ACC, $vf2, $vf22y\n"    \
                     "vmaddaz.xyzw ACC, $vf3, $vf22z\n"    \
                     "vmaddw.xyzw $vf22, $vf4, $vf22w\n"); \
    __asm__ volatile("vnop\n"                              \
                     "vnop\n"                              \
                     "vnop\n"                              \
                     "vmulax.xyzw ACC, $vf1, $vf23x\n"     \
                     "vmadday.xyzw ACC, $vf2, $vf23y\n"    \
                     "vmaddaz.xyzw ACC, $vf3, $vf23z\n"    \
                     "vmaddw.xyzw $vf23, $vf4, $vf23w\n"); \
    __asm__ volatile("vnop\n"                              \
                     "vnop\n"                              \
                     "vnop\n"                              \
                     "vmulax.xyzw ACC, $vf1, $vf24x\n"     \
                     "vmadday.xyzw ACC, $vf2, $vf24y\n"    \
                     "vmaddaz.xyzw ACC, $vf3, $vf24z\n"    \
                     "vmaddw.xyzw $vf24, $vf4, $vf24w\n"); \
    __asm__ volatile("vnop\n"                              \
                     "vnop\n"                              \
                     "vnop\n"                              \
                     "vmulax.xyzw ACC, $vf1, $vf25x\n"     \
                     "vmadday.xyzw ACC, $vf2, $vf25y\n"    \
                     "vmaddaz.xyzw ACC, $vf3, $vf25z\n"    \
                     "vmaddw.xyzw $vf25, $vf4, $vf25w\n"); \
    __asm__ volatile("vnop\n"                              \
                     "vnop\n"                              \
                     "vnop\n"                              \
                     "sqc2 $vf22, 0x0(%0)\n"               \
                     "sqc2 $vf23, 0x10(%0)\n"              \
                     "sqc2 $vf24, 0x20(%0)\n"              \
                     "sqc2 $vf25, 0x30(%0)\n"              \
            :                                              \
            : "r"(matrix))

#define VU0_VECTOR_APPLY_MATRIX(dst, matrix, src)        \
    __asm__ volatile("lqc2 $vf1, 0x0(%1)\n"              \
                     "lqc2 $vf2, 0x10(%1)\n"             \
                     "lqc2 $vf3, 0x20(%1)\n"             \
                     "lqc2 $vf4, 0x30(%1)\n"             \
                     "lqc2 $vf16, 0x0(%2)\n"             \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(dst), "r"(matrix), "r"(src)            \
            : "memory")

#define VU0_VECTOR_MULTIPLY_COMPONENTS(dst, lhs, rhs)  \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "vmul.xyzw $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"           \
            :                                          \
            : "r"(dst), "r"(lhs), "r"(rhs)             \
            : "memory")

#define VU0_VECTOR_TO_FIXED4(dst, src)            \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"      \
                     "vftoi4.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(dst), "r"(src)                  \
            : "memory")

#define VU0_VECTOR_TO_INT(dst, src)               \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"      \
                     "vftoi0.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(dst), "r"(src)                  \
            : "memory")

#define VU0_VECTOR_FROM_FIXED4(dst, src)          \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"      \
                     "vitof4.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(dst), "r"(src)                  \
            : "memory")

#define VU0_VECTOR_FROM_INT(dst, src)             \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"      \
                     "vitof0.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(dst), "r"(src)                  \
            : "memory")

#define VU0_VECTOR_ADD(dst, lhs, rhs)                 \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"          \
                     "lqc2 $vf17, 0x0(%2)\n"          \
                     "vadd.xyz $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"          \
            :                                         \
            : "r"(dst), "r"(lhs), "r"(rhs)            \
            : "memory")

#define VU0_VECTOR_ADD4(dst, lhs, rhs)                 \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "vadd.xyzw $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"           \
            :                                          \
            : "r"(dst), "r"(lhs), "r"(rhs)             \
            : "memory")

#define VU0_VECTOR_SUBTRACT(dst, lhs, rhs)            \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"          \
                     "lqc2 $vf17, 0x0(%2)\n"          \
                     "vsub.xyz $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"          \
            :                                         \
            : "r"(dst), "r"(lhs), "r"(rhs)            \
            : "memory")

#define VU0_VECTOR_SUBTRACT4(dst, lhs, rhs)            \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "vsub.xyzw $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"           \
            :                                          \
            : "r"(dst), "r"(lhs), "r"(rhs)             \
            : "memory")

#define VU0_VECTOR_SCALE(dst, src, scale)               \
    __asm__ volatile("mfc1 $2, %2\n"                    \
                     "lqc2 $vf16, 0x0(%1)\n"            \
                     "qmtc2 $2, $vf31\n"                \
                     "vmulx.xyz $vf16, $vf16, $vf31x\n" \
                     "sqc2 $vf16, 0x0(%0)\n"            \
            :                                           \
            : "r"(dst), "r"(src), "f"(scale)            \
            : "$2", "memory")

#define VU0_VECTOR_SCALE4(dst, src, scale)               \
    __asm__ volatile("mfc1 $2, %2\n"                     \
                     "lqc2 $vf16, 0x0(%1)\n"             \
                     "qmtc2 $2, $vf31\n"                 \
                     "vmulx.xyzw $vf16, $vf16, $vf31x\n" \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(dst), "r"(src), "f"(scale)             \
            : "$2", "memory")

#define VU0_VECTOR_CROSS(dst, lhs, rhs)                  \
    __asm__ volatile("lqc2 $vf16, 0x0(%1)\n"             \
                     "lqc2 $vf17, 0x0(%2)\n"             \
                     "vopmula.xyz ACC, $vf16, $vf17\n"   \
                     "vopmsub.xyz $vf16, $vf17, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(dst), "r"(lhs), "r"(rhs)               \
            : "memory")

#define VU0_VECTOR_WEIGHTED_SUM4(dst, vector0, vector1, vector2, vector3, weights)           \
    __asm__ volatile("lqc2 $vf16, 0x0(%5)\n"                                                 \
                     "lqc2 $vf1, 0x0(%1)\n"                                                  \
                     "lqc2 $vf2, 0x0(%2)\n"                                                  \
                     "lqc2 $vf3, 0x0(%3)\n"                                                  \
                     "lqc2 $vf4, 0x0(%4)\n"                                                  \
                     "vmulax.xyz ACC, $vf1, $vf16x\n"                                        \
                     "vmadday.xyz ACC, $vf2, $vf16y\n"                                       \
                     "vmaddaz.xyz ACC, $vf3, $vf16z\n"                                       \
                     "vmaddw.xyz $vf16, $vf4, $vf16w\n"                                      \
                     "sqc2 $vf16, 0x0(%0)\n"                                                 \
            :                                                                                \
            : "r"(dst), "r"(vector0), "r"(vector1), "r"(vector2), "r"(vector3), "r"(weights) \
            : "memory")

#define VU0_VECTOR_NORMALIZE(dst, src)                \
    __asm__ volatile("lqc2 $vf16, 0(%1)\n"            \
                     "vmul.xyz $vf17, $vf16, $vf16\n" \
                     "vaddx.z $vf17, $vf17, $vf17x\n" \
                     "vaddy.z $vf17, $vf17, $vf17y\n" \
                     "vsqrt Q, $vf17z\n"              \
                     "vwaitq\n"                       \
                     "vmulq.xyzw $vf17, $vf0, Q\n"    \
                     "vdiv Q, $vf0w, $vf17w\n"        \
                     "vwaitq\n"                       \
                     "vmulq.xyz $vf16, $vf16, Q\n"    \
                     "sqc2 $vf16, 0(%0)\n"            \
            :                                         \
            : "r"(dst), "r"(src)                      \
            : "memory")

/* VU0 sequences the triangle collision tests write inline. */

/* The edges a - b and c - b of a triangle, and its unit normal written to two places. */
#define VU0_TRIANGLE_EDGES_UNIT_NORMAL(edge_a, edge_c, normal, normal_copy, a, b, c)          \
    __asm__ volatile("lqc2 $vf16, 0(%4)\n"                                                    \
                     "lqc2 $vf17, 0(%5)\n"                                                    \
                     "lqc2 $vf18, 0(%6)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vsub.xyz $vf19, $vf16, $vf17\n"                                         \
                     "vsub.xyz $vf20, $vf18, $vf17\n"                                         \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vopmula.xyz ACC, $vf19, $vf20\n"                                        \
                     "vopmsub.xyz $vf16, $vf20, $vf19\n"                                      \
                     "sqc2 $vf19, 0(%0)\n"                                                    \
                     "sqc2 $vf20, 0(%1)\n"                                                    \
                     "vnop\n"                                                                 \
                     "vmul.xyz $vf17, $vf16, $vf16\n"                                         \
                     "vaddx.xyz $vf17, $vf17, $vf17x\n"                                       \
                     "vaddy.xyz $vf17, $vf17, $vf17y\n"                                       \
                     "vrsqrt Q, $vf0w, $vf17z\n"                                              \
                     "vwaitq\n"                                                               \
                     "vmulq.xyz $vf16, $vf16, Q\n"                                            \
                     "sqc2 $vf16, 0(%2)\n"                                                    \
                     "sqc2 $vf16, 0(%3)\n"                                                    \
            :                                                                                 \
            : "r"(edge_a), "r"(edge_c), "r"(normal), "r"(normal_copy), "r"(a), "r"(b), "r"(c) \
            : "memory")

/* The edges a - b and c - b of a triangle and their cross product (the unnormalised normal). */
#define VU0_TRIANGLE_EDGES_NORMAL(edge_a, edge_c, normal, a, b, c)          \
    __asm__ volatile("lqc2 $vf16, 0(%3)\n"                                  \
                     "lqc2 $vf17, 0(%4)\n"                                  \
                     "lqc2 $vf18, 0(%5)\n"                                  \
                     "vnop\n"                                               \
                     "vnop\n"                                               \
                     "vsub.xyz $vf19, $vf16, $vf17\n"                       \
                     "vsub.xyz $vf20, $vf18, $vf17\n"                       \
                     "vnop\n"                                               \
                     "vnop\n"                                               \
                     "vnop\n"                                               \
                     "vopmula.xyz ACC, $vf19, $vf20\n"                      \
                     "vopmsub.xyz $vf16, $vf20, $vf19\n"                    \
                     "sqc2 $vf19, 0(%0)\n"                                  \
                     "sqc2 $vf20, 0(%1)\n"                                  \
                     "vnop\n"                                               \
                     "sqc2 $vf16, 0(%2)\n"                                  \
            :                                                               \
            : "r"(edge_a), "r"(edge_c), "r"(normal), "r"(a), "r"(b), "r"(c) \
            : "memory")

/* v.xyz = v.xyz * v.xyz */
#define VU0_VECTOR_SQUARE_XYZ(v)                      \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"          \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "vmul.xyz $vf16, $vf16, $vf16\n" \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "vnop\n"                         \
                     "sqc2 $vf16, 0x0(%0)\n"          \
            :                                         \
            : "r"(v)                                  \
            : "memory")

/* square.xyz = square.xyz squared, and offset.xyz = point - base */
#define VU0_SQUARE_AND_OFFSET(square, point, base, offset)    \
    __asm__ volatile("lqc2 $vf16, 0x0(%0)\n"                  \
                     "lqc2 $vf17, 0x0(%1)\n"                  \
                     "lqc2 $vf18, 0x0(%2)\n"                  \
                     "vnop\n"                                 \
                     "vmul.xyz $vf16, $vf16, $vf16\n"         \
                     "vnop\n"                                 \
                     "vsub.xyz $vf19, $vf17, $vf18\n"         \
                     "vnop\n"                                 \
                     "sqc2 $vf16, 0x0(%0)\n"                  \
                     "vnop\n"                                 \
                     "sqc2 $vf19, 0x0(%3)\n"                  \
            :                                                 \
            : "r"(square), "r"(point), "r"(base), "r"(offset) \
            : "memory")
#endif
