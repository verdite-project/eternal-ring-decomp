/* Map entity guardian, winged strafe, and flyer pitch behaviors. */
#ifndef ER_MAP_MAP_W44_A_H
#define ER_MAP_MAP_W44_A_H

#include "common.h"
#include "actor.h"

typedef void (*MapW44AFlyerCb)(void *ctrl);

void map_w44_a_reset_action(ActorCtrl *ctrl);
void map_w44_a_reset_timers(ActorCtrl *ctrl);
s32 map_w44_a_guardian_chase_step(ActorCtrl *ctrl, ModelInstance *actor);
void map_w44_a_wing_play_idle(ActorCtrl *ctrl);
void map_w44_a_wing_strafe_step(ActorCtrl *ctrl, ModelInstance *actor);
f32 map_w44_a_wing_calc_strafe_sign(ActorCtrl *ctrl, ModelInstance *actor);
void map_w44_a_flyer_pitch_step(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035BDF0;
extern f32 D_0035BDF4;
extern f32 D_0035BDF8;
extern f32 D_0035BE40;
extern f32 D_0035BE44;
extern f32 D_0035BE48;
extern f32 D_0035BE54;
extern f32 D_0035BE58;
extern f32 D_0035BE90;
extern f32 D_0035BE94;
extern f32 D_0035BE98;
extern f32 D_0035BEA4;
#endif
