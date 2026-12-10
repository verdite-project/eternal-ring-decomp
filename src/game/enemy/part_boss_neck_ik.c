#include "common.h"
#include "actor.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/gfx.h"
#include "game/math.h"

/* local: its callers declare the second parameter four different ways, so game/entity.h has none yet */
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat);

void PartBoss_SolveNeckChain(ModelInstance *actor, f32 *pos) {
    sceVu0FMATRIX mat;
    f32 points[7][4];
    f32 dir[4];
    f32 local[4];
    sceVu0FMATRIX inv;
    sceVu0FMATRIX part;
    f32 len;
    s32 i;

    Vector_Copy(points[6], pos);
    for (i = 22; i >= 17; i--) {
        Vector_Subtract(dir, pos, actor->bones[i].mat[3]);
        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        Vector_Scale(dir, dir,
                sqrtf(actor->bones[i + 1].local_pos[0] * actor->bones[i + 1].local_pos[0] +
                        actor->bones[i + 1].local_pos[1] * actor->bones[i + 1].local_pos[1] +
                        actor->bones[i + 1].local_pos[2] * actor->bones[i + 1].local_pos[2]) /
                        len);
        Vector_Subtract(pos, pos, dir);
        Vector_Copy(points[i - 17], pos);
    }

    sceVu0CopyMatrix(mat, actor->bones[2].mat);
    for (i = 17; i < 23; i++) {
        Vector_Subtract(dir, points[i - 16], points[i - 17]);
        entity_act_h_transpose_matrix(inv, mat);
        Vector_ApplyMatrix(local, inv, dir);
        collision_act_c_clamp_bone_euler(actor->bones[i].rot, local, D_0035BB54 * PI / 180.0f,
                D_0035BB58 * PI / 180.0f, D_0035BB5C);
        while (actor->bones[i].rot[0] > PI) {
            actor->bones[i].rot[0] -= TWO_PI;
        }

        while (actor->bones[i].rot[0] < -PI) {
            actor->bones[i].rot[0] += TWO_PI;
        }

        while (actor->bones[i].rot[1] > PI) {
            actor->bones[i].rot[1] -= TWO_PI;
        }

        while (actor->bones[i].rot[1] < -PI) {
            actor->bones[i].rot[1] += TWO_PI;
        }

        while (actor->bones[i].rot[2] > PI) {
            actor->bones[i].rot[2] -= TWO_PI;
        }

        while (actor->bones[i].rot[2] < -PI) {
            actor->bones[i].rot[2] += TWO_PI;
        }

        ModelXform_BuildPartMatrix(actor, &actor->bones[i], part);
        Matrix_Multiply(mat, mat, part);
        sceVu0CopyMatrix(actor->bones[i].mat, mat);
    }
}
