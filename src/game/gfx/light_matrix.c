/* Model light and colour matrices: plain, point-light tinted, or hit-flashed. */
#include "gfx/model_matrix.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/math.h"

void LightMatrix_BuildScaled(
        ModelInstance *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color) {
    sceVu0CopyMatrix(out_light, D_001F5880.m);
    sceVu0DivVectorXYZ(out_light[0], out_light[0], params->scale[0]);
    sceVu0DivVectorXYZ(out_light[1], out_light[1], params->scale[1]);
    sceVu0DivVectorXYZ(out_light[2], out_light[2], params->scale[2]);
    sceVu0CopyMatrix(out_color, entity_color_matrix.m);
}

void LightMatrix_Build(ModelInstance *model, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color) {
    sceVu0FVECTOR dir;
    sceVu0FMATRIX base;
    f32 dist;
    f32 fade;
    f32 flash;
    f32 keep;

    if (model->flags & 8) {
        Vector_Subtract(dir, model->point_light, model->pos);
        dist = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        dir[0] = dir[0] < D_0035B948[0] ? -dir[0] * dir[0] : dir[0] * dir[0];
        dir[1] = dir[1] < D_0035B948[0] ? -dir[1] * dir[1] : dir[1] * dir[1];
        dir[2] = dir[2] < D_0035B948[0] ? -dir[2] * dir[2] : dir[2] * dir[2];
        Vector_Normalize(dir, dir);
        sceVu0CopyMatrix(base, D_001F5880.m);
        fade = dist / ((ModelPointLight *)model->point_light)->pos[3];
        if (fade > 1.0f) {
            fade = 1.0f;
        }

        fade = 1.0f - fade;
        Vector_Scale(dir, dir, fade);
        base[0][0] += dir[0];
        base[0][1] += dir[0];
        base[0][2] += dir[0];
        base[1][0] += dir[1];
        base[1][1] += dir[1];
        base[1][2] += dir[1];
        base[2][0] += dir[2];
        base[2][1] += dir[2];
        base[2][2] += dir[2];
        sceVu0RotMatrixX(out_light, identity_matrix, WRAP_ANGLE(model->rot[0]));
        sceVu0RotMatrixY(out_light, out_light, WRAP_ANGLE(model->rot[1]));
        sceVu0RotMatrixZ(out_light, out_light, WRAP_ANGLE(model->rot[2]));
        Matrix_Multiply(out_light, base, out_light);
        Vector_Scale(out_light[0], out_light[0], 1.0f / model->scale[0]);
        Vector_Scale(out_light[1], out_light[1], 1.0f / model->scale[1]);
        Vector_Scale(out_light[2], out_light[2], 1.0f / model->scale[2]);
        Vector_Scale(dir, ((ModelPointLight *)model->point_light)->color, fade);
        sceVu0CopyMatrix(out_color, entity_color_matrix.m);
        Vector_Add(out_color[0], out_color[0], dir);
        Vector_Add(out_color[1], out_color[1], dir);
        Vector_Add(out_color[2], out_color[2], dir);
    } else if (model->flash_timer != 0) {
        flash = model->flash_timer * 0.03125f;
        sceVu0CopyMatrix(out_light, D_001F5880.m);
        keep = 1.0f - flash;
        Vector_Scale(out_light[0], out_light[0], 1.0f / model->scale[0]);
        Vector_Scale(out_light[1], out_light[1], 1.0f / model->scale[1]);
        Vector_Scale(out_light[2], out_light[2], 1.0f / model->scale[2]);
        out_color[0][0] = entity_color_matrix.m[0][0] * keep + flash;
        out_color[1][0] = entity_color_matrix.m[1][0] * keep + flash;
        out_color[2][0] = entity_color_matrix.m[2][0] * keep + flash;
        out_color[0][1] = entity_color_matrix.m[0][1] * keep;
        out_color[1][1] = entity_color_matrix.m[1][1] * keep;
        out_color[2][1] = entity_color_matrix.m[2][1] * keep;
        out_color[0][2] = entity_color_matrix.m[0][2] * keep;
        out_color[1][2] = entity_color_matrix.m[1][2] * keep;
        out_color[2][2] = entity_color_matrix.m[2][2] * keep;
        out_color[0][3] = entity_color_matrix.m[0][3];
        out_color[1][3] = entity_color_matrix.m[1][3];
        out_color[2][3] = entity_color_matrix.m[2][3];
        Vector_Copy(out_color[3], entity_color_matrix.m[3]);
    } else {
        sceVu0CopyMatrix(out_light, D_001F5880.m);
        sceVu0DivVectorXYZ(out_light[0], out_light[0], model->scale[0]);
        sceVu0DivVectorXYZ(out_light[1], out_light[1], model->scale[1]);
        sceVu0DivVectorXYZ(out_light[2], out_light[2], model->scale[2]);
        sceVu0CopyMatrix(out_color, entity_color_matrix.m);
    }
}
