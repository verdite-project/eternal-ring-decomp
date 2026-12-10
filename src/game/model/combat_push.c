#include "common.h"
#include "actor.h"
#include "game/model.h"

void ModelCombat_TriggerArenaEffects(ActorCtrl *ctrl) {
    ModelInstance *actor = ctrl->actor;

    if (actor->channel_anims[0] != 1) {
        return;
    }

    if (actor->bones[21].frame_timer == 10) {
        model_combat_arena_push(ctrl, 21, D_0032FE10);
    }

    if (actor->bones[18].frame_timer == 40) {
        model_combat_arena_push(ctrl, 18, D_0032FE00);
    }
}
