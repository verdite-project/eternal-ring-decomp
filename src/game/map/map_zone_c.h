/* Map zone C beam and guardian entity behaviors. */
#ifndef ER_MAP_MAP_ZONE_C_H
#define ER_MAP_MAP_ZONE_C_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

s8 map_zone_c_get_parent_track_target(ActorCtrl *ctrl);
s32 map_zone_c_is_parent_dead(ActorCtrl *ctrl);
void map_zone_c_beam_init(ActorCtrl *ctrl);
void map_zone_c_beam_attack(ActorCtrl *ctrl, ModelInstance *actor);
void map_zone_c_guardian_wake(ActorCtrl *ctrl, ModelInstance *actor);
void map_zone_c_guardian_idle(ActorCtrl *ctrl);
void map_zone_c_guardian_attack_b(ActorCtrl *ctrl, ModelInstance *actor);
void map_zone_c_guardian_update(ActorCtrl *ctrl, ModelInstance *actor);
void map_zone_c_guardian_on_hit(ActorCtrl *ctrl);

extern f32 D_0035BF24;
extern sceVu0FMATRIX identity_matrix;
extern const Vec4 D_00354A90;
extern f32 D_0035BF2C;
extern f32 D_0035BF30;
extern f32 D_0035BF54;
#endif
