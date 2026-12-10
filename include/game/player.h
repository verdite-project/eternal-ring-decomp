#ifndef ER_GAME_PLAYER_H
#define ER_GAME_PLAYER_H

#include "common.h"
#include "actor.h"

void player_spell_rotate_dir_a(f32 *vec, f32 angle);
void player_spell_rotate_dir_b(f32 *vec, f32 angle);
void player_flyer_noop_a(void);
void player_flyer_noop_b(void);
void player_w33_d_emit_ring_burst(f32 *pos);
void player_w33_d_noop(void);
s32 player_w33_d_snap_pos_to_floor(f32 *pos);
void func_00193828(void);
void func_00197590(void);
void func_00134BB0(ActorCtrl *ctrl, ModelInstance *actor);
void player_behav_copy_parent_bone(ActorCtrl *ctrl, ModelInstance *target);
void func_00140C18(ActorCtrl *ctrl, ModelInstance *target);
void func_001417E8(ActorCtrl *ctrl);
void player_flyer_perch_wait(ActorCtrl *ctrl, ModelInstance *target);
void player_flyer_dispatch(ActorCtrl *ctrl);
void player_flyer_return_anchor(ActorCtrl *ctrl, ModelInstance *target);
void player_flyer_hover_attack(ActorCtrl *ctrl, ModelInstance *target);
void player_flyer_on_hit(ActorCtrl *ctrl);
void player_flyer_on_die(ActorCtrl *ctrl);
void player_stalker_idle(ActorCtrl *ctrl);
void player_stalker_hover_pause(ActorCtrl *ctrl);
void player_stalker_calc_leap_vel(ActorCtrl *ctrl);
void player_stalker_on_die_fx(ActorCtrl *ctrl);
void player_stalker_on_hit(ActorCtrl *ctrl, ModelInstance *target);
void player_stalker_on_event(ActorCtrl *ctrl, ModelInstance *target);
void player_stalker_on_die(ActorCtrl *ctrl, void *target);
void player_motion_idle_blend(ActorCtrl *ctrl);
void player_idle_enter(ActorCtrl *ctrl);
void player_idle_wait(ActorCtrl *ctrl);
void func_00134488(ActorCtrl *ctrl, ModelInstance *actor);
void func_00134790(ActorCtrl *ctrl, ModelInstance *actor);
void player_combat_pause(ActorCtrl *ctrl);
void player_combat_check_reset(ActorCtrl *ctrl);
void player_combat_on_event(ActorCtrl *ctrl);
void player_idle_reset(ActorCtrl *ctrl);
void player_check_reset(ActorCtrl *ctrl);
void player_check_idle_state(ActorCtrl *ctrl);
void player_init_alert(ActorCtrl *ctrl);
void player_alert_noop(ActorCtrl *ctrl, ModelInstance *target);
void player_alert_parent(ActorCtrl *ctrl, ModelInstance *target);
void player_enable_hit_handler(ActorCtrl *ctrl);
s32 player_record_hit(ActorCtrl *ctrl, ModelInstance *actor);
void player_enter_debug_move(ActorCtrl *ctrl);
void player_init_combat(ActorCtrl *ctrl);
ActorCtrl *player_find_alert_node(ActorCtrl *node);
void player_combat_alert_turn(ActorCtrl *ctrl);
#endif
