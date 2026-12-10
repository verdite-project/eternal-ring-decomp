/* Directional lighting matrix scaling helper. */
#ifndef ER_GFX_LIGHT_MATRIX_H
#define ER_GFX_LIGHT_MATRIX_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

void LightMatrix_BuildScaled(
        ModelInstance *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);

extern sceVu0FMATRIX D_001F5880;
extern sceVu0FMATRIX entity_color_matrix;
#endif
