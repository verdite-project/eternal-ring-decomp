/* Entity combat advance and push recovery step handlers. */
#ifndef ER_ENTITY_ENTITY_W37_E_H
#define ER_ENTITY_ENTITY_W37_E_H

#include "common.h"
#include "actor.h"

void entity_w37_e_combat_advance(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w37_e_recover_push(ActorCtrl *ctrl, ModelInstance *actor);
#endif
