/* Wyvern boss target-band dispatch and chase state machine (0x00155BA0 - 0x00156177). */
#ifndef ER_ENEMY_ENEMY_W30_A_H
#define ER_ENEMY_ENEMY_W30_A_H

#include "common.h"
#include "actor.h"

extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern f32 entity_ctrl_abs_yaw_diff_to_target(ActorCtrl *ctrl);
extern s32 entity_act_c_blend_channels(ActorCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer,
        s16 blend, s32 loop, f32 blend_speed);
extern void enemy_act_c_lunge(ActorCtrl *ctrl, ModelInstance *actor);
extern void enemy_wyvern_action_idle(ActorCtrl *ctrl);
extern void enemy_wyvern_reset_swim(ActorCtrl *ctrl);
extern s32 enemy_wyvern_step_swim(ActorCtrl *ctrl, s32 unused, s32 sync_sub);
extern s32 enemy_wyvern_check_dead(ActorCtrl *ctrl);
extern void func_00155CA8(ActorCtrl *ctrl, ModelInstance *actor);
extern void func_00156178(ActorCtrl *ctrl);
extern void enemy_w37_j_wyvern_sweep_step(ActorCtrl *ctrl);

extern f32 D_0035C0F8;
extern f32 D_0035C114;

f32 enemy_w30_a_linked_dist_xz(ActorCtrl *ctrl);
s32 enemy_w30_a_dispatch_by_band(ActorCtrl *ctrl, void *mid_handler, void *far_handler);
void enemy_w30_a_enter_wyvern_init(ActorCtrl *ctrl);
void enemy_w30_a_wyvern_alert(ActorCtrl *ctrl);
void enemy_w30_a_wyvern_chase(ActorCtrl *ctrl);
#endif
