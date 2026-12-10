/* VU0 macro-mode helpers: vector and matrix arithmetic on 16-byte vectors (four floats), and the transform,
   projection and lighting steps of model drawing, which keep their matrices in VU0 registers between calls
   (vf1-vf4 the projection matrix, vf5-vf7 the light directions, vf8-vf11 the light colors, vf12/vf13 the fog
   terms). */
#include "game/math.h"

/* Copies one 16-byte vector (the same code as libvu0's sceVu0CopyVector). */
void Vector_Copy(void *dst, void *src) {
    /* libvu0 copies through a fixed general register, which no C spelling picks */
    __asm__ volatile("lq $6, 0x0(%1)\n"
                     "sq $6, 0x0(%0)\n"
            :
            : "r"(dst), "r"(src)
            : "$6", "memory");
}

/* Copies one 16-byte vector: the same code as Vector_Copy, a second copy of it. */
void Vector_CopyQuadword(void *dst, void *src) {
    /* libvu0 copies through a fixed general register, which no C spelling picks */
    __asm__ volatile("lq $6, 0x0(%1)\n"
                     "sq $6, 0x0(%0)\n"
            :
            : "r"(dst), "r"(src)
            : "$6", "memory");
}

/* Loads the matrix the projections apply into vf1 to vf4. */
void Vu0_LoadMatrix(void *matrix) {
    VU0_LOAD_MATRIX(matrix);
}

/* Loads the three light directions Vu0_LightColor takes the normal against into vf5 to vf7. */
void Vu0_LoadLightDirections(void *rows) {
    VU0_LOAD_LIGHT_DIRECTIONS(rows);
}

/* Loads the three light colors and the ambient color (the last row) Vu0_LightColor uses into vf8 to vf11. */
void Vu0_LoadLightColors(void *matrix) {
    VU0_LOAD_LIGHT_COLORS(matrix);
}

/* Loads the two terms the fog projections build w from (w = first.w + second.w / w) into vf12 and vf13. */
void Vu0_LoadFogTerms(void *first, void *second) {
    VU0_LOAD_FOG_TERMS(first, second);
}

/* Applies the vf1-vf4 matrix to a point, divides by w and stores the result as fixed point with 4 fraction
   bits: the screen position. */
void Vu0_ProjectToScreen(void *screen, void *point) {
    VU0_PROJECT_TO_SCREEN(screen, point);
}

/* Vu0_ProjectToScreen with the fog value in w: vf12.w + vf13.w / w. */
void Vu0_ProjectToScreenFog(void *screen, void *point) {
    VU0_PROJECT_TO_SCREEN_FOG(screen, point);
}

/* Vu0_ProjectToScreen for the three points of a triangle, interleaved. */
void Vu0_ProjectToScreen3(
        void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2) {
    VU0_PROJECT_TO_SCREEN3(screen0, screen1, screen2, point0, point1, point2);
}

/* Vu0_ProjectToScreenFog for the three points of a triangle, interleaved. */
void Vu0_ProjectToScreenFog3(
        void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2) {
    VU0_PROJECT_TO_SCREEN_FOG3(screen0, screen1, screen2, point0, point1, point2);
}

/* Lights a vertex: the normal against the vf5-vf7 directions (negative amounts count as 0), those amounts
   through the vf8-vf11 colors plus the ambient row, times the vertex color; stored as integers. */
void Vu0_LightColor(void *color_out, void *normal, void *color) {
    VU0_LIGHT_COLOR(color_out, normal, color);
}

/* Vu0_LightColor for the three vertices of a triangle, interleaved. */
void Vu0_LightColor3(void *color_out0, void *color_out1, void *color_out2, void *normal0,
        void *normal1, void *normal2, void *color0, void *color1, void *color2) {
    VU0_LIGHT_COLOR3(
            color_out0, color_out1, color_out2, normal0, normal1, normal2, color0, color1, color2);
}

/* dst = matrix * src, 4x4 matrices. */
void Matrix_Multiply(void *dst, void *matrix, void *src) {
    VU0_MATRIX_MULTIPLY(dst, matrix, src);
}

/* dst = matrix * src, all four components. */
void Vector_ApplyMatrix(void *dst, void *matrix, void *src) {
    VU0_VECTOR_APPLY_MATRIX(dst, matrix, src);
}

/* dst = lhs * rhs component by component, all four components. */
void Vector_MultiplyComponents(void *dst, void *lhs, void *rhs) {
    VU0_VECTOR_MULTIPLY_COMPONENTS(dst, lhs, rhs);
}

/* Converts a float vector to fixed point with 4 fraction bits. */
void Vector_ToFixed4(void *dst, void *src) {
    VU0_VECTOR_TO_FIXED4(dst, src);
}

/* Converts a float vector to integers. */
void Vector_ToInt(void *dst, void *src) {
    VU0_VECTOR_TO_INT(dst, src);
}

/* Converts a fixed point vector with 4 fraction bits to floats. */
void Vector_FromFixed4(void *dst, void *src) {
    VU0_VECTOR_FROM_FIXED4(dst, src);
}

/* Converts an integer vector to floats. */
void Vector_FromInt(void *dst, void *src) {
    VU0_VECTOR_FROM_INT(dst, src);
}

/* dst = lhs + rhs (x, y, z only). */
void Vector_Add(void *dst, void *lhs, void *rhs) {
    VU0_VECTOR_ADD(dst, lhs, rhs);
}

/* dst = lhs + rhs, all four components. */
void Vector_Add4(void *dst, void *lhs, void *rhs) {
    VU0_VECTOR_ADD4(dst, lhs, rhs);
}

/* dst = lhs - rhs (x, y, z only). */
void Vector_Subtract(void *dst, void *lhs, void *rhs) {
    VU0_VECTOR_SUBTRACT(dst, lhs, rhs);
}

/* dst = lhs - rhs, all four components. */
void Vector_Subtract4(void *dst, void *lhs, void *rhs) {
    VU0_VECTOR_SUBTRACT4(dst, lhs, rhs);
}

/* dst = src * scale (x, y, z only). */
void Vector_Scale(void *dst, void *src, f32 scale) {
    VU0_VECTOR_SCALE(dst, src, scale);
}

/* dst = src * scale, all four components. */
void Vector_Scale4(void *dst, void *src, f32 scale) {
    VU0_VECTOR_SCALE4(dst, src, scale);
}

/* dst = lhs x rhs, the cross product. */
void Vector_Cross(void *dst, void *lhs, void *rhs) {
    VU0_VECTOR_CROSS(dst, lhs, rhs);
}

/* dst = vector0 * weights.x + vector1 * weights.y + vector2 * weights.z + vector3 * weights.w (x, y, z only). */
void Vector_WeightedSum4(
        void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 *weights) {
    VU0_VECTOR_WEIGHTED_SUM4(dst, vector0, vector1, vector2, vector3, weights);
}

/* dst = src scaled to length 1 (x, y, z only). */
void Vector_Normalize(void *dst, void *src) {
    VU0_VECTOR_NORMALIZE(dst, src);
}
