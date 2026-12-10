/* Model arena boundary effect helper. */
#include "common.h"
#include "model/model_behav.h"
#include "entity/entity_ctrl.h"
#include "game/math.h"
#include "actor.h"
#include "game/model.h"

extern s32 func_0012F9C0(void *ctrl, s32 channel);

void model_behav_arena_effect(ActorCtrl *ctrl, f32 *pos) {
    s32 inside = (Vec_DistanceXZ(arena_center_pos, pos) <= 1750.0f);

    if (inside != 0) {
        entity_spawn_effect_simple(0x16, pos, D_0032FE30);
        func_0012F9C0(ctrl, 7);
    } else {
        func_0012F9C0(ctrl, 6);
    }
}
