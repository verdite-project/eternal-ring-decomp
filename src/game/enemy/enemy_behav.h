/* Enemy flyer, stalker, and hover behavior structs and prototypes. */
#ifndef ER_ENEMY_ENEMY_BEHAV_H
#define ER_ENEMY_ENEMY_BEHAV_H

#include "common.h"
#include "actor.h"

void enemy_leap_slam(ActorCtrl *ctrl);
void enemy_leap_pursue(ActorCtrl *ctrl, ModelInstance *target);
void enemy_behav_step_sub(ActorCtrl *ctrl, ModelInstance *target);
void enemy_behav_recover_push(ActorCtrl *ctrl);
void enemy_behav_hit_react(ActorCtrl *ctrl, ModelInstance *target);
void enemy_behav_burst_die(ActorCtrl *ctrl, ModelInstance *target);
s32 enemy_check_strafe_input(ActorCtrl *ctrl);
void enemy_set_orbit_dir(ActorCtrl *ctrl, f32 dir);
s32 enemy_update_strafe_approach(ActorCtrl *ctrl);
void enemy_flip_orbit_dir(ActorCtrl *ctrl);
void enemy_flyer_idle(ActorCtrl *ctrl);
void enemy_flyer_swoop(ActorCtrl *ctrl, ModelInstance *target);
void enemy_flyer_pause(ActorCtrl *ctrl);
void enemy_flyer_on_hit(ActorCtrl *ctrl);
void enemy_flyer_on_wake(ActorCtrl *ctrl);
void enemy_stalker_init(ActorCtrl *ctrl);
void enemy_stalker_patrol(ActorCtrl *ctrl, ModelInstance *target);
void enemy_stalker_wait(ActorCtrl *ctrl);
void enemy_stalker_die_fade(ActorCtrl *ctrl, ModelInstance *target);
void enemy_hover_orbit(ActorCtrl *ctrl, ModelInstance *target);

extern f32 D_0035BD3C;
extern f32 D_0035BD58;
extern f32 D_0035BD60;
extern f32 D_0035BD64;
extern f32 D_0035BD70;
extern f32 D_0035BD40;
extern f32 D_0035BD50;
extern f32 D_0035BD84;
extern f32 D_0035BD88;
extern f32 D_0035BD8C;
#endif
