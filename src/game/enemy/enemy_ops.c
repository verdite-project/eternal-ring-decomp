/* Wyvern boss hit range, hit response, and death transition helpers. */
#include "enemy/enemy_ops.h"
#include "game/math.h"
#include "actor.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"

s32 Wyvern_CheckWeaponRecoil(ActorCtrl *ctrl, ModelDamageInfo *damage) {
    if (Vec_Distance3D(ctrl->actor->bones[23].mat[3], damage->hit_pos) <= D_0035C134 ||
            Vec_Distance3D(ctrl->actor->bones[24].mat[3], damage->hit_pos) <= D_0035C134) {
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_recoil);
    }

    return WEAPON_HIT_DAMAGE;
}

s32 enemy_wyvern_on_hit(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit) {
    EnemyActionFn action_fn = ACTOR_WORK(ctrl, ActorWorkWyvern)->action;

    (void)spell;
    (void)hit;
    if (action_fn == enemy_wyvern_action_hover) {
        return 2;
    }

    if (action_fn == enemy_wyvern_action_idle || action_fn == enemy_wyvern_action_recoil) {
        enemy_wyvern_set_action(ctrl, enemy_w46_d_wyvern_action_takeoff);
    }

    return 1;
}

void enemy_wyvern_update_death(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkWyvern)->track_target = 0;
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_recoil);
    }

    if (effect_sfx_and_step_motion(ctrl, 3, 0xB) != 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_w30_a_wyvern_alert);
    }
}
