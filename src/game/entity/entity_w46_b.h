/* Player/unit idle effect, bone aim turn, alert scan, and combat step handlers. */
#ifndef ER_ENTITY_ENTITY_W46_B_H
#define ER_ENTITY_ENTITY_W46_B_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x1A2]; /* 0x000 */
    u16 init_hp; /* 0x1A2 */
} EntityW46BActorData;

extern u8 player_combat_flag[];

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
// match: retail caller passes speed before trailing s32 loop in $f12
extern s32 entity_act_c_step_blend_and_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
// match: retail caller passes speed before trailing s32 loop in $f12
extern s32 entity_act_c_try_play_anim(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, f32 speed, s32 loop);
extern void entity_act_e_dispatch_actor_action(ActorCtrl *ctrl);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern f32 entity_ctrl_yaw_diff_to_target(ActorCtrl *ctrl);
// match: retail caller passes f32 yaw args before s32 timer/duration
extern s32 entity_lerp_actor_yaw(
        ActorCtrl *ctrl, f32 start_yaw, f32 delta_yaw, s32 timer, s32 duration);
extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ModelInstance *actor, s32 anim_id);
// match: retail caller passes s32 return of entity_rand_range without s16 cast
extern void entity_set_step_state(ActorCtrl *ctrl, void *handler, s32 timer);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void entity_w37_e_combat_advance(ActorCtrl *ctrl, ModelInstance *actor);
extern void entity_w37_e_recover_push(ActorCtrl *ctrl, ModelInstance *actor);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 model_combat_can_attack(ActorCtrl *ctrl, ModelInstance *actor);
extern f32 model_combat_step_push(ActorCtrl *ctrl, f32 speed);
extern void player_combat_alert_turn(ActorCtrl *ctrl);
extern ActorCtrl *player_find_alert_node(ActorCtrl *node);
extern void player_idle_wait(ActorCtrl *ctrl);
extern s32 func_0012B540(ModelInstance *actor, s32 channel, s32 anim_id, s32 start_frame);
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, ActorCtrl *ctrl, f32 *pos);
extern void *func_0012C360(ActorCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
// match: 12 of 39 repo declarations use s32 return
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern void func_00134BB0(ActorCtrl *ctrl, ModelInstance *actor);
extern void entity_w48_i_player_alert_blend(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_idle_effect_step(ActorCtrl *ctrl, ModelInstance *actor);
f32 entity_w46_b_turn_bone_aim(ActorCtrl *ctrl, f32 turn_rate);
s32 entity_w46_b_is_parent_alert_type(ActorCtrl *ctrl);
void entity_w46_b_on_hit_reset_hp(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_combat_wander(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_combat_attack_step(ActorCtrl *ctrl, ModelInstance *actor);
void entity_w46_b_combat_face_target(ActorCtrl *ctrl, ModelInstance *actor);
#endif
