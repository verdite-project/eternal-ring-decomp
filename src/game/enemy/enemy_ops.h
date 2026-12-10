/* Wyvern boss AI/kinematics, wind zone controller, and enemy debug menu helpers. */
#ifndef ER_ENEMY_ENEMY_OPS_H
#define ER_ENEMY_ENEMY_OPS_H

#include "common.h"
#include "actor.h"
#include "game/enemy.h"

typedef void (*EnemyActionFn)(ActorCtrl *ctrl);

typedef struct {
    u8 pad00[8]; /* 0x00 */
    ActorCtrl *owner; /* 0x08 */
} EnemyHitInfo;

void enemy_wyvern_on_collide(ActorCtrl *ctrl, EnemyHitInfo *hit);
void enemy_wyvern_nop(void);
void enemy_wyvern_set_action(ActorCtrl *ctrl, EnemyActionFn action_fn);

extern f32 D_0035C134;
extern u8 D_00330360[];
extern u8 D_00330370[];
extern f32 D_0035C128;
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;
extern f32 D_0035C138;
#endif
