/* Player/unit flyer and stalker behavior state machines and callbacks. */
#ifndef ER_PLAYER_PLAYER_BEHAV_H
#define ER_PLAYER_PLAYER_BEHAV_H

#include "common.h"
#include "actor.h"

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    ActorCtrl *owner; /* 0x08 */
} PlayerBehavHitInfo;

s32 player_behav_check_owner_hit(ActorCtrl *ctrl, PlayerBehavHitInfo *hit);
void player_behav_copy_parent_bone(ActorCtrl *ctrl, ModelInstance *target);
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

extern f32 D_0035BB8C;
extern f32 D_0035BB90;
extern f32 D_0035BC0C;
extern f32 D_0035BC10;

void func_00140C18(ActorCtrl *ctrl, ModelInstance *target);
void func_001417E8(ActorCtrl *ctrl);
#endif
