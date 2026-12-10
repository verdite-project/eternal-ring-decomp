/* Effect beam recovery state callback. */
#include "effect/effect_ops.h"
#include "actor.h"
#include "game/effect.h"
#include "game/map.h"
#include "game/entity.h"

void effect_beam_recover(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    if (entity_act_c_blend_channels(ctrl, 7, 0, ctrl->step_timer, 0x78, 1, 0.1f) != 0) {
        entity_w31_d_queue_step_handler(ctrl, func_00150350);
    }
}
