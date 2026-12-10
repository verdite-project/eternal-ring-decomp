/* Enemy linked action callbacks and state helpers (0x00154B38 - 0x00155B9F). */
#ifndef ER_ENEMY_ENEMY_ACT_C_H
#define ER_ENEMY_ENEMY_ACT_C_H

#include "common.h"
#include "actor.h"

extern void entity_act_c_step_ctrl_masked(ActorCtrl *ctrl, s32 slot);
extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s32 blend, s32 loop, f32 speed);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
// match: func_0012F9C0 returns s32 in retail, affecting caller register allocation
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(ActorCtrl *ctrl);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *cb0, void *cb1, void *cb2, void *cb3, void *cb4);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
extern s32 entity_lerp_actor_yaw(
        ActorCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
/* retail calls it without a prototype */
extern void entity_set_step_state();
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern s32 effect_push_and_step_motion(ActorCtrl *ctrl, s32 anim_base, s32 part_mask);
extern void func_00154DD8(ActorCtrl *ctrl, ModelInstance *actor);
extern void func_001554F8(ActorCtrl *ctrl, ModelInstance *actor);
extern s32 enemy_w30_a_dispatch_by_band(ActorCtrl *ctrl, void *handler, s32 mode);

extern u8 D_00330330[];
extern f32 D_0035C0E4;

void enemy_act_c_init(ActorCtrl *ctrl);
void enemy_act_c_wait_step(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_act_c_idle_turn(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_act_c_hover_wait(ActorCtrl *ctrl);
void enemy_act_c_lunge(ActorCtrl *ctrl, ModelInstance *actor);
void enemy_act_c_on_hit(ActorCtrl *ctrl);
void enemy_act_c_on_state_change(ActorCtrl *ctrl);
void enemy_act_c_update_linked(ActorCtrl *ctrl, void *actor);
void enemy_act_c_aim_head(ActorCtrl *ctrl, ModelInstance *actor);
s32 enemy_act_c_check_linked_los(ActorCtrl *ctrl);
s32 enemy_act_c_has_linked_track(ActorCtrl *ctrl);
void *enemy_act_c_get_linked_handler(ActorCtrl *ctrl);
#endif
