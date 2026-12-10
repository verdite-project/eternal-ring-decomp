/* Model approach and pursuit step state machine (0x00139EE0). */
#ifndef ER_MODEL_MODEL_W43_E_H
#define ER_MODEL_MODEL_W43_E_H

#include "common.h"
#include "actor.h"

void model_w43_e_approach_step(ActorCtrl *ctrl, ModelInstance *target);

extern f32 D_0035BA5C;
extern f32 D_0035BA60;
extern f32 D_0035BA64;

void func_0013A050(ActorCtrl *ctrl, ModelInstance *target);
#endif
