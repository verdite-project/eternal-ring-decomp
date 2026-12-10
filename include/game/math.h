#ifndef ER_GAME_MATH_H
#define ER_GAME_MATH_H

#include "common.h"

f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b);
void Math_StepTowardZero(f32 *value, f32 offset);
void Vu0_SetModelMatrix(void *matrix, void *vec);
void Vector_CopyQuadword(void *dst, void *src);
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
#endif
