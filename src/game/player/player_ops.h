/* Player/unit AI action states, alert scanning, and debug movement helpers. */
#ifndef ER_PLAYER_PLAYER_OPS_H
#define ER_PLAYER_PLAYER_OPS_H

#include "common.h"
#include "core/game.h"
#include "math/vec_math.h"
#include "model/model_ops.h"
#include "actor.h"

typedef union {
    u64 raw;
    struct {
        u32 flags_lo;
        s16 wait_timer;
        u16 flags_hi;
    } parts;
} PlayerActionFlags;

typedef struct {
    u8 pad00[0x1A2]; /* 0x000 */
    u16 init_hp; /* 0x1A2 */
} PlayerActorData;

void player_motion_idle_blend(ActorCtrl *ctrl);
void player_idle_enter(ActorCtrl *ctrl);
void player_idle_wait(ActorCtrl *ctrl);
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
void player_combat_pause(ActorCtrl *ctrl);
void player_combat_check_reset(ActorCtrl *ctrl);
void player_combat_on_event(ActorCtrl *ctrl);
void func_00134488(ActorCtrl *ctrl, ModelInstance *actor);
void func_00134790(ActorCtrl *ctrl, ModelInstance *actor);
#endif
