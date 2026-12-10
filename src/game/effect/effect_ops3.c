/* Effect beam hit trigger callbacks. */
#include "effect/effect_ops.h"
#include "actor.h"
#include "game/effect.h"

s32 effect_beam_on_trigger_a(ActorCtrl *ctrl) {
    effect_beam_start_attack(ctrl);

    return 1;
}

s32 effect_beam_on_trigger_b(ActorCtrl *ctrl) {
    effect_beam_start_attack(ctrl);

    return 1;
}
