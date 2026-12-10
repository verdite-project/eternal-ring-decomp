#include "common.h"
#include "entity/entity_util.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"

void enemy_wyvern_aim_body_chain(ModelInstance *actor, f32 (*targets)[4]) {
    f32 pos[4];
    f32 delta[8];
    f32 aim[4];
    s32 pass;
    s32 i;
    s32 bone;

    for (pass = 0; pass < 1; pass++) {
        for (i = 0, bone = 12; i < 7; i++, bone++) {
            Vector_ApplyMatrix(pos, actor->bones[bone - 1].mat, actor->bones[i].local_pos);
            Vector_Add(pos, pos, actor->bones[bone - 1].mat[3]);
            Vector_Subtract(delta, targets[i], pos);
            Vector_Subtract(aim, pos, delta);
            entity_aim_bone_clamped_deg(actor, bone, bone - 1, aim, D_00330380[i], D_003303F0[i]);
            entity_w31_a_build_bone_matrix(&actor->bones[bone], actor->bones[bone - 1].mat);
        }
    }
}
