/* Wyvern boss close-range combo attack step handler (0x00156420 - 0x00156677). */
#ifndef ER_ENEMY_ENEMY_W41_E_H
#define ER_ENEMY_ENEMY_W41_E_H

#include "common.h"
#include "actor.h"
#include "game/entity.h"

// match: retail caller passes actor in $a0 to empty enemy_wyvern_nop stub
extern void enemy_wyvern_nop(ModelInstance *actor);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);

extern f32 D_0035C118;
extern f32 D_0035C11C;
extern f32 D_0035C120;
extern f32 D_0035C124;

void enemy_w41_e_wyvern_combo_step(ActorCtrl *ctrl, ModelInstance *actor);
#endif
