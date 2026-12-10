/* Effect voice callback, arena range check, and origin setter. */
#include "effect/effect_ops.h"
#include "entity/entity_ops.h"
#include "math/vec_math.h"
#include "game/effect.h"
#include "game/math.h"
#include "actor.h"

void effect_free_voice_cb(ActorCtrl *ctrl) {
    entity_free_voice(ctrl, 0);
}

s32 effect_is_within_arena(f32 *pos) {
    return Vec_DistanceXZ(arena_center_pos, pos) <= 1750.0f;
}

void effect_set_origin(ActorCtrl *ctrl, f32 *vec) {
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = vec[0];
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = vec[1];
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = vec[2];
}
