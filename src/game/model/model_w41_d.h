/* Model sentinel dash launch and bipedal creature initialization and patrol states. */
#ifndef ER_MODEL_MODEL_W41_D_H
#define ER_MODEL_MODEL_W41_D_H

#include "common.h"
#include "actor.h"

void model_w41_d_sentinel_start_dash(ActorCtrl *ctrl, s32 band);
void model_w41_d_init_biped(ActorCtrl *ctrl);
void model_w41_d_idle_or_approach(ActorCtrl *ctrl);
void model_w41_d_patrol(ActorCtrl *ctrl, ModelInstance *target);
#endif
