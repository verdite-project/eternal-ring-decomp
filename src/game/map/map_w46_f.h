/* Map W46 F flyer swoop and stalker leap behaviors. */
#ifndef ER_MAP_MAP_W46_F_H
#define ER_MAP_MAP_W46_F_H

#include "common.h"
#include "actor.h"

void map_w46_f_patrol_swoop(ActorCtrl *ctrl, ModelInstance *actor);
void map_w46_f_calc_swoop_arc(ActorCtrl *ctrl);
void map_w46_f_leap_approach(ActorCtrl *ctrl, ModelInstance *actor);
void map_w46_f_calc_leap_vel(ActorCtrl *ctrl);

extern f32 D_0035BCF8;
extern f32 D_0035BD20;
extern f32 D_0035BD24;
extern f32 D_0035BD28;
extern f32 D_0035BD2C;
extern f32 D_0035BD14;
extern f32 D_0035BD18;
extern f32 D_0035BD1C;
extern f32 D_0035BD54;
extern f32 D_0035BD58;
extern f32 D_0035BD5C;
extern f32 D_0035BD6C;
extern f32 D_0035BD74;
extern f32 D_0035BD78;
#endif
