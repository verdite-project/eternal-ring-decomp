/* VU0 vector and matrix helpers (math/vu0.c). Vectors are 16 bytes, four f32s (or four ints after a
   conversion); matrices are four such rows. */
#ifndef ER_MATH_VU0_H
#define ER_MATH_VU0_H

#include "common.h"

/* Copies one 16-byte vector. */
void Vector_Copy(void *dst, void *src);
/* Copies one 16-byte vector: the same code as Vector_Copy. */
/* Loads the matrix the projections apply into VU0 (vf1-vf4). */
/* Loads the three light directions Vu0_LightColor uses (vf5-vf7). */
/* Loads the three light colors and the ambient color Vu0_LightColor uses (vf8-vf11). */
/* Loads the two terms the fog projections build w from (vf12, vf13). */
/* Projects a point with the loaded matrix and stores the screen position as fixed point with 4 fraction bits. */
/* Vu0_ProjectToScreen with the fog value in w. */
/* Vu0_ProjectToScreen for three points. */
/* Vu0_ProjectToScreenFog for three points. */
/* Lights a vertex color with the loaded lights and stores it as integers. */
/* Vu0_LightColor for three vertices. */
/* dst = matrix * src, 4x4 matrices. */
/* dst = matrix * src, all four components. */
void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
/* dst = lhs * rhs component by component. */
/* Float vector to fixed point with 4 fraction bits. */
/* Float vector to integers. */
/* Fixed point vector with 4 fraction bits to floats. */
/* Integer vector to floats. */
/* dst = lhs + rhs (x, y, z). */
void Vector_Add(void *dst, void *lhs, void *rhs);
/* dst = lhs + rhs (all four). */
/* dst = lhs - rhs (x, y, z). */
void Vector_Subtract(void *dst, void *lhs, void *rhs);
/* dst = lhs - rhs (all four). */
/* dst = src * scale (x, y, z). */
void Vector_Scale(void *dst, void *src, f32 scale);
/* dst = src * scale (all four). */
/* dst = lhs x rhs. */
void Vector_Cross(void *dst, void *lhs, void *rhs);
/* dst = the four vectors weighted by the four components of weights (x, y, z). */
/* dst = src scaled to length 1 (x, y, z). */
#endif
