/* Entity target-band dispatchers, height check, and ID helpers. */
#ifndef ER_ENTITY_ENTITY_W41_B_H
#define ER_ENTITY_ENTITY_W41_B_H

#include "common.h"
#include "actor.h"

ActorStepFn entity_w41_b_set_band_step_handler(ActorCtrl *ctrl, ActorStepFn fn0, ActorStepFn fn1,
        ActorStepFn fn2, ActorStepFn fn3, ActorStepFn fn4);
ActorStepFn entity_w41_b_call_band_handler(ActorCtrl *ctrl, ActorStepFn fn0, ActorStepFn fn1,
        ActorStepFn fn2, ActorStepFn fn3, ActorStepFn fn4);
ActorStepFn entity_w41_b_change_band_step_handler(ActorCtrl *ctrl, ActorStepFn fn0, ActorStepFn fn1,
        ActorStepFn fn2, ActorStepFn fn3, ActorStepFn fn4);
#endif
