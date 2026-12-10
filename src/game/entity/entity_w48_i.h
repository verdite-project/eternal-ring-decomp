/* Entity debug mode initialization and player combat alert blend/push handlers. */
#ifndef ER_ENTITY_ENTITY_W48_I_H
#define ER_ENTITY_ENTITY_W48_I_H

#include "common.h"
#include "actor.h"

typedef void (*EntityW48IUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);

extern u8 player_combat_flag[];

extern s32 entity_act_e_debug_enter_menu(ActorCtrl *ctrl, void *hit);
#endif
