/* Entity math, angle wrapping/easing, and matrix helpers. */
#ifndef ER_ENTITY_ENTITY_ACT_H_H
#define ER_ENTITY_ENTITY_ACT_H_H

#include "common.h"
#include "sdk/libvu0.h"

extern sceVu0FMATRIX identity_matrix;

f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat);
void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat, f32 angle);
#endif
