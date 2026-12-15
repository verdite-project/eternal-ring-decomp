#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/math.h"

void Wyvern_Update(ActorCtrl *ctrl, ModelInstance *actor) {
    ActorWorkWyvern *work = ACTOR_WORK(ctrl, ActorWorkWyvern);
    f32 *target;
    s32 i;
    Bone *bones;
    f32 *head;

    for (i = 0; i < 6; i++) {
        target = wyvern_chain_points[i];
        Vector_Copy(target, actor->bones[i + 13].mat[3]);
        target[1] = actor->pos[1];
    }

    wyvern_chain_points[6][0] = 0.0f;
    head = wyvern_chain_points[6];
    head[2] = -90.0f;
    head[1] = 0.0f;
    head[3] = 0.0f;
    Vector_ApplyMatrix(head, actor->bones[18].mat, head);
    Vector_Add(head, head, actor->bones[18].mat[3]);
    head[1] = actor->pos[1];
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_w31_a_update_actor_matrices(actor);
    Wyvern_AimBodyChain(actor, wyvern_chain_points);
    work->action_timer++;
    work->action(ctrl);
    entity_act_c_step_ctrl_masked(ctrl, 4);
    if (work->track_target != 0) {
        enemy_w40_g_update_tail_aim(ctrl, actor);
    } else {
        bones = actor->bones;
        bones[39].skip_anim = 0;
        bones[40].skip_anim = 0;
        entity_act_c_step_ctrl_masked(ctrl, 8);
    }

    work->hit_flag = 0;
    work->move_timer--;
    work->breath_pitch *= 0.8f;
}
