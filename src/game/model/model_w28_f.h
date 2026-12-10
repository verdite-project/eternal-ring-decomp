/* Model bipedal creature movement, attack, and sub-controller action states. */
#ifndef ER_MODEL_MODEL_W28_F_H
#define ER_MODEL_MODEL_W28_F_H

#include "common.h"
#include "actor.h"

void model_w28_f_walk_approach(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_turn_to_target(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_melee_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_leap_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_on_damage(ActorCtrl *ctrl);
void model_w28_f_on_alert(ActorCtrl *ctrl);
void model_w28_f_on_death(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_nop(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_blend_idle(ActorCtrl *ctrl);
void model_w28_f_sub_watch_target(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_roar_attack(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_sub_damage_idle(ActorCtrl *ctrl, ModelInstance *target);
void model_w28_f_on_update(ActorCtrl *ctrl, ModelInstance *target);
f32 model_w28_f_face_target(ActorCtrl *ctrl, ModelInstance *target, f32 rate);
s32 model_w28_f_step_idle_anim(ActorCtrl *ctrl, s32 timer);
void model_w28_f_reset_walk(ActorCtrl *ctrl);
s32 model_w28_f_step_walk_cycle(ActorCtrl *ctrl, ModelInstance *target);

extern f32 D_0035BA18;
extern f32 D_0035BA1C;
extern f32 D_0035BA20;
extern f32 D_0035BA24;
extern f32 D_0035BA28;
extern f32 D_0035BA2C;
extern f32 D_0035BA30;
extern f32 D_0035BA4C;
extern f32 D_0035BA50;
extern f32 D_0035BA54;
extern f32 D_0035BA58;
#endif
