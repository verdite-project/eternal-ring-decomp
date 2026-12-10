/* Model patrol, alert, and flyer movement action states. */
#ifndef ER_MODEL_MODEL_ACT_A_H
#define ER_MODEL_MODEL_ACT_A_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad00[0x1CA]; /* 0x000 */
    s16 model_id; /* 0x1CA */
} ModelActAModel;

void model_act_a_init_handlers(ActorCtrl *ctrl);
void model_act_a_idle_anim(ActorCtrl *ctrl);
void model_act_a_patrol_turn(ActorCtrl *ctrl, ModelInstance *target);
void model_act_a_check_alert(ActorCtrl *ctrl);
void model_act_a_attack_step(ActorCtrl *ctrl, ModelInstance *target);
void model_act_a_on_update(ActorCtrl *ctrl, ModelInstance *target);
void model_act_a_on_damage(ActorCtrl *ctrl);
void model_act_a_on_alert(ActorCtrl *ctrl);
void model_act_a_on_death(ActorCtrl *ctrl, ModelInstance *target);
s32 model_act_a_step_turn_anim(ActorCtrl *ctrl);
void model_act_a_init_flyer(ActorCtrl *ctrl);
void model_act_a_flyer_move(ActorCtrl *ctrl);

extern f32 D_0035BA68;
extern f32 D_0035BA6C;
extern f32 D_0035BA70;
extern f32 D_0035BA74;
extern f32 D_0035BA78;
#endif
