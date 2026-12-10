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

extern f32 D_0035BB8C;
extern f32 D_0035BB90;
extern f32 D_0035BC0C;
extern f32 D_0035BC10;
#endif
