/* Wyvern boss collision callback and idle action handler. */
#include "enemy/enemy_ops.h"
#include "actor.h"
#include "game/enemy.h"

extern s32 func_0012B540(void *actor, s32 channel, s32 anim_id, s32 flags);

void enemy_wyvern_on_collide(ActorCtrl *ctrl, EnemyHitInfo *hit) {
    if (hit->owner != ctrl) {
        ACTOR_WORK(ctrl, ActorWorkWalk)->stance_flag = 1;
    }
}

void enemy_wyvern_action_idle(ActorCtrl *ctrl) {
    func_0012B540(ctrl->actor, 2, 0, 0);
    enemy_wyvern_aim_wing(ctrl, 0x17, 0.0f, 4.0f);
    enemy_wyvern_aim_wing(ctrl, 0x18, 0.0f, 4.0f);
}
