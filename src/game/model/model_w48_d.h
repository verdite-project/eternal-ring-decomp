/* Model combat charge attack and dodge/turn readiness helpers. */
#ifndef ER_MODEL_MODEL_W48_D_H
#define ER_MODEL_MODEL_W48_D_H

#include "common.h"
#include "actor.h"

void model_w48_d_charge_attack(ActorCtrl *ctrl, ModelInstance *target);
s32 model_w48_d_can_dodge_or_turn(ActorCtrl *ctrl, ModelInstance *target, s32 should_turn);

extern f32 D_001FF46C[];
extern f32 D_0035B9F4;
extern f32 D_0035B9F8;
extern f32 D_0035B9FC;
extern f32 D_0035BA00;
#endif
