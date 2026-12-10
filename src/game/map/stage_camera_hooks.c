#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/math.h"
#include "sdk/libvu0.h"
#include "sdk/stdlib.h"
#include "include_asm.h"

void Stage_SpawnViewParticle(void) {
    f32 cam_pos[4];
    f32 pos[4];
    f32 vel[4];
    Vec4 dir;
    Vec4 color;
    Vec4 scale;
    sceVu0FMATRIX mat;
    f32 yaw;
    f32 pitch;
    f32 off_x;
    s32 dist;
    f32 off_z;

    pitch = -1.0f;
    yaw = PI - game_camera.rot[1];
    dir = D_003543C0;
    color = D_003543B0;
    scale = D_00354390;
    if (PI < yaw) {
        yaw -= TWO_PI;
    }

    if (yaw < -PI) {
        yaw += TWO_PI;
    }

    sceVu0RotMatrixX(mat, identity_matrix, -pitch);
    sceVu0RotMatrixY(mat, mat, -yaw);
    Vector_Copy(cam_pos, game_camera.pos);
    Vector_ApplyMatrix(&dir, mat, &dir);
    dist = rand() % 800;
    Vector_Scale(pos, &dir, dist);
    Vector_Add(pos, pos, cam_pos);
    off_x = rand() % 2400 - 1200.0f;
    off_z = rand() % 2400 - 1200.0f;
    pos[0] += off_x;
    pos[2] += off_z;
    Particle_Spawn(0x5D, 0x3B, pos, vel, &scale, &color);
}

void func_001270E0(void) {
    ModelInstance *prop;
    s32 count;
    s32 i;
    f32 limit;

    count = stage_control->prop_count;
    limit = game_camera.pos[1] + 1000.0f;
    if (game_camera.pos[1] < -2000.0f) {
        prop = stage_prop_model_slots;
        for (i = 0; i < count; i++) {
            prop->flags &= ~1;
            if (limit < prop->pos[1]) {
                prop->flags |= 1;
            }

            prop++;
        }
    } else {
        prop = stage_prop_model_slots;
        for (i = 0; i < count; i++) {
            prop->flags &= ~1;
            prop++;
        }
    }
}
