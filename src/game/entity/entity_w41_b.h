/* Entity target-band dispatchers, height check, and ID helpers. */
#ifndef ER_ENTITY_ENTITY_W41_B_H
#define ER_ENTITY_ENTITY_W41_B_H

#include "common.h"
#include "actor.h"

typedef void (*EntityW41BStepFn)(ActorCtrl *ctrl, ModelInstance *actor);

s32 entity_w41_b_pick_band_value(ActorCtrl *ctrl, s32 val0, s32 val1, s32 val2, s32 val3, s32 val4);
EntityW41BStepFn entity_w41_b_set_band_step_handler(ActorCtrl *ctrl, EntityW41BStepFn fn0,
        EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4);
EntityW41BStepFn entity_w41_b_call_band_handler(ActorCtrl *ctrl, EntityW41BStepFn fn0,
        EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4);
EntityW41BStepFn entity_w41_b_change_band_step_handler(ActorCtrl *ctrl, EntityW41BStepFn fn0,
        EntityW41BStepFn fn1, EntityW41BStepFn fn2, EntityW41BStepFn fn3, EntityW41BStepFn fn4);
s32 entity_w41_b_is_at_or_above_max_height(ActorCtrl *ctrl);
u16 entity_w41_b_get_entity_id(ActorCtrl *ctrl);
s32 entity_w41_b_has_entity_id(ActorCtrl *ctrl, s32 target_id);
#endif
