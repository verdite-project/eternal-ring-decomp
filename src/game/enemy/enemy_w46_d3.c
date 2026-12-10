/* Wyvern boss breath spell spawn helper (0x001575D8 - 0x001576C3). */
#include "common.h"
#include "enemy/enemy_w46_d.h"
#include "actor.h"
#include "game/math.h"
#include "game/enemy.h"
#include "game/entity.h"

void enemy_w46_d_wyvern_spawn_breath(ActorCtrl *ctrl, ModelInstance *actor) {
    sceVu0FMATRIX rot_mat;
    f32 local_offset[4];
    f32 spawn_pos[4];
    f32 dir[4];

    entity_act_h_rot_matrix_x(rot_mat, actor->bones[40].mat,
            ((D_0035C0E8 * PI) / 180.0f) * ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] *
                    D_0035C0EC);
    local_offset[0] = 0.0f;
    local_offset[1] = D_0035C0F0;
    local_offset[2] = -D_0035C0F4;
    local_offset[3] = 0.0f;
    Vector_ApplyMatrix(spawn_pos, actor->bones[40].mat, local_offset);
    Vector_Add(spawn_pos, actor->bones[40].mat[3], spawn_pos);
    Vector_Scale(dir, rot_mat[2], -1.0f);
    entity_w30_e_spawn_spell_dir(ctrl, 0x9A, 1, spawn_pos, dir);
}
