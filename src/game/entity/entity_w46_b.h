/* Player/unit idle effect, bone aim turn, alert scan, and combat step handlers. */
#ifndef ER_ENTITY_ENTITY_W46_B_H
#define ER_ENTITY_ENTITY_W46_B_H

#include "common.h"
#include "actor.h"

extern u8 player_combat_flag[];

extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
// match: retail caller passes speed before trailing s32 loop in $f12
extern s32 entity_act_c_step_blend_and_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
// match: retail caller passes speed before trailing s32 loop in $f12
extern s32 entity_act_c_try_play_anim(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, f32 speed, s32 loop);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
// match: retail caller passes f32 yaw args before s32 timer/duration
extern s32 entity_lerp_actor_yaw(
        ActorCtrl *ctrl, f32 start_yaw, f32 delta_yaw, s32 timer, s32 duration);
// match: retail caller passes s32 return of entity_rand_range without s16 cast
extern void entity_set_step_state(ActorCtrl *ctrl, void *handler, s32 timer);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 func_0012B540(ModelInstance *actor, s32 channel, s32 anim_id, s32 start_frame);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
// match: 12 of 39 repo declarations use s32 return
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
#endif
