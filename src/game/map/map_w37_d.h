/* Colossus melee attack, core beam attack, and hover wait states (0x00143790 - 0x00143CFB). */
#ifndef MAP_W37_D_H
#define MAP_W37_D_H

#include "common.h"
#include "actor.h"

void map_w37_d_colossus_melee_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_w37_d_colossus_beam_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_w37_d_colossus_hover_wait(ActorCtrl *ctrl);

extern f32 D_0035BC48;
#endif
