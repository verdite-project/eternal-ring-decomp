/* Wyvern boss collision callback and idle action handler. */
#include "enemy/enemy_ops.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"

void enemy_wyvern_on_collide(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit) {
    (void)hit;
    if (spell->owner != ctrl) {
        ACTOR_WORK(ctrl, ActorWorkWyvern)->hit_flag = 1;
    }
}

void enemy_wyvern_action_idle(ActorCtrl *ctrl) {
    Actor_PlayAnim(ctrl->actor, 2, 0, 0);
    enemy_wyvern_aim_wing(ctrl, 0x17, 0.0f, 4.0f);
    enemy_wyvern_aim_wing(ctrl, 0x18, 0.0f, 4.0f);
}
