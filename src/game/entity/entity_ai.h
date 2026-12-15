/* Entity sentinel, caster, and patrol AI state machines and helpers. */
#ifndef ER_ENTITY_ENTITY_AI_H
#define ER_ENTITY_ENTITY_AI_H

#include "common.h"
#include "actor.h"
#include "game/entity.h"

typedef void (*EntityAiUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*EntityAiHitFn)(ActorCtrl *ctrl);
typedef void (*EntityAiDamageFn)(ActorCtrl *ctrl, ModelInstance *actor);

extern s32 current_stage_id;
extern f32 D_003302E0[];
extern f32 D_0035C0A8;
extern f32 D_0035C0AC;
extern f32 D_0035C0C0;
extern AimLimits D_00330310;
extern AimLimits D_00330320;
extern f32 D_0035C070;
extern f32 D_0035C074;
#endif
