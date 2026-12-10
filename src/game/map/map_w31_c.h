/* Map zone enemy behavior state handlers and ambush/no-op helpers. */
#ifndef ER_MAP_MAP_W31_C_H
#define ER_MAP_MAP_W31_C_H

#include "common.h"
#include "actor.h"

void map_w31_c_recover_push(ActorCtrl *ctrl);
void map_w31_c_on_wake(ActorCtrl *ctrl);
void map_w31_c_init_hit_react(ActorCtrl *ctrl);
void map_w31_c_init_burst_die(ActorCtrl *ctrl);
void map_w31_c_state_ambush(ActorCtrl *ctrl);
#endif
