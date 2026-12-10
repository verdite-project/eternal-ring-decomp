/* Directional lighting matrix scaling helper. */
#include "gfx/light_matrix.h"
#include "actor.h"
#include "game/gfx.h"

void LightMatrix_BuildScaled(
        ModelInstance *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color) {
    sceVu0CopyMatrix(out_light, D_001F5880);
    sceVu0DivVectorXYZ(out_light[0], out_light[0], params->scale[0]);
    sceVu0DivVectorXYZ(out_light[1], out_light[1], params->scale[1]);
    sceVu0DivVectorXYZ(out_light[2], out_light[2], params->scale[2]);
    sceVu0CopyMatrix(out_color, entity_color_matrix.m);
}
