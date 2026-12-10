#ifndef ER_GAME_SCRIPT_H
#define ER_GAME_SCRIPT_H

#include "common.h"
#include "actor.h"

extern f32 D_0035BAC0;

s32 script_get_target_entity(s32 kind, s32 index);
s32 func_001BCE20(s32 param0, s32 param1);
u32 *func_001BDFA0(u32 *code, s32 param);
void script_behav_hit_return_a(ActorCtrl *ctrl);
void script_behav_burst_run(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_hit_return_b(ActorCtrl *ctrl);
void Guard_ShieldTurn(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_set_handlers_a(ActorCtrl *ctrl);
void script_behav_set_handlers_b(ActorCtrl *ctrl);
void script_behav_set_anchor_range(ActorCtrl *ctrl, f32 *anchor_pos, f32 range_limit);
s32 script_behav_is_within_anchor(ActorCtrl *ctrl);
ActorCtrl *script_behav_find_front_peer(ActorCtrl *ctrl, ActorCtrl *node, f32 *best_dist);
void script_behav_init_action_timer(ActorCtrl *ctrl);
void script_behav_init_guard(ActorCtrl *ctrl);
void script_behav_guard_idle_enter(ActorCtrl *ctrl);
void script_behav_guard_patrol(ActorCtrl *ctrl);
void script_behav_guard_alert(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_attack(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_attack_end(ActorCtrl *ctrl);
void script_behav_guard_turn_wait(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_update(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_on_hit(ActorCtrl *ctrl);
void script_behav_guard_on_damage(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_guard_reset_anim(ActorCtrl *ctrl);
void script_behav_set_shield_flag(ActorCtrl *ctrl, s32 enabled);
s32 script_behav_is_shield_up(ActorCtrl *ctrl);
Spell *script_behav_drop_shield(ActorCtrl *ctrl, f32 y_offset);
void script_behav_drop_shield_zero(ActorCtrl *ctrl);
void script_behav_boss_idle(ActorCtrl *ctrl);
void script_behav_boss_alert(ActorCtrl *ctrl);
#endif
