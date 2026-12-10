/* Wyvern boss sweep step handler (0x00156678 - 0x0015688F). */
#ifndef ER_ENEMY_ENEMY_W37_J_H
#define ER_ENEMY_ENEMY_W37_J_H

#include "common.h"
#include "actor.h"

extern s32 entity_act_c_blend_channels(ActorCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer,
        s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void enemy_w30_a_wyvern_alert(ActorCtrl *ctrl);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern void enemy_w46_d_wyvern_spawn_breath(ActorCtrl *ctrl, ModelInstance *actor);

extern f32 D_0035C0FC;

void enemy_w37_j_wyvern_sweep_step(ActorCtrl *ctrl, ModelInstance *actor);
#endif
