/* Map enemy strafe, flyer, stalker, beholder, and sentry state helpers. */
#ifndef ER_MAP_MAP_W46_A_H
#define ER_MAP_MAP_W46_A_H

#include "common.h"
#include "sdk/libvu0.h"
#include "actor.h"

f32 map_w46_a_strafe_orbit_step(ActorCtrl *ctrl, f32 max_dist);
void map_w46_a_flyer_init(ActorCtrl *ctrl);
void map_w46_a_stalker_die_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w46_a_beholder_init(ActorCtrl *ctrl);
void map_w46_a_beholder_hover_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w46_a_beholder_beam_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w46_a_beholder_die_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w46_a_sentry_init(ActorCtrl *ctrl);

extern sceVu0FMATRIX identity_matrix;
extern f32 D_0035BD30;
extern f32 D_0035BD34;
extern f32 D_0035BD3C;
extern f32 D_0035BD40;
extern f32 D_0035BD98;
extern f32 D_0035BD9C;
extern f32 D_0035BDA0;
extern f32 D_0035BDA4;
extern f32 D_0032FF70[];
extern f32 D_0035BDA8;
extern f32 D_0035BDAC;
extern f32 D_0035BDB0;
extern f32 D_0035BDB4;

void func_00149700(ActorCtrl *ctrl, ModelInstance *actor);
#endif
