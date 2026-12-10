/* Script-driven guard and boss entity behavior state machines. */
#ifndef ER_SCRIPT_SCRIPT_BEHAV_H
#define ER_SCRIPT_SCRIPT_BEHAV_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x30];
    f32 param_30;
} ScriptBehavEffect;

typedef void (*ScriptBehavUpdateFn)(ActorCtrl *ctrl, ModelInstance *actor);
typedef void (*ScriptBehavHitFn)(ActorCtrl *ctrl);
typedef void (*ScriptBehavDamageFn)(ActorCtrl *ctrl, ModelInstance *actor);

void script_behav_hit_return_a(ActorCtrl *ctrl);
void script_behav_burst_run(ActorCtrl *ctrl, ModelInstance *actor);
void script_behav_hit_return_b(ActorCtrl *ctrl);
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
ScriptBehavEffect *script_behav_drop_shield(ActorCtrl *ctrl, f32 y_offset);
void script_behav_drop_shield_zero(ActorCtrl *ctrl);
void script_behav_boss_idle(ActorCtrl *ctrl);
void script_behav_boss_alert(ActorCtrl *ctrl);

extern f32 D_0035BABC;
extern f32 D_0035BAB0;
extern f32 D_0035BAB4;
extern f32 D_0035BAB8;

void func_0013BD90(ActorCtrl *ctrl, ModelInstance *actor);
#endif
