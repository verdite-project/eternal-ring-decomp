/* Boss entity collision and AI behavior helpers (0x0013C9A8 - 0x0013CE27). */
#include "common.h"
#include "actor.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/script.h"

typedef void (*CollisionW29DStateFn)(ActorCtrl *ctrl);

void PatrolBoss_Patrol(ActorCtrl *ctrl) {
    s32 elapsed;

    if (ctrl->step_state == 0) {
        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer = 0;
        ctrl->step_state += 1;
    }

    if (entity_w41_b_set_band_step_handler(ctrl, collision_w42_i_boss_strike,
                script_behav_boss_alert, script_behav_boss_alert, script_behav_boss_alert,
                NULL) != 0) {
        return;
    }

    entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0x78, 0.1f, 1);
    elapsed = ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer + 1;
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer = elapsed;
    if (elapsed >= 0x259) {
        entity_w31_d_queue_step_handler(ctrl, script_behav_boss_idle);
    }
}

void collision_w29_d_boss_attack(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        Actor_PlaySfx(ctrl, 3);
        ctrl->step_state += 1;
    }

    if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 0x14, 0.15f, 0) != 0) {
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active = 1;
        entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_attack_recover);
    }

    PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
}

void collision_w29_d_boss_attack_recover(ActorCtrl *ctrl) {
    s32 elapsed;

    PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer = 0;
        ctrl->step_state += 1;
    }

    elapsed = ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer + 1;
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer = elapsed;
    if (elapsed >= 0xB) {
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active = 0;
        entity_w31_d_queue_step_handler(ctrl, script_behav_boss_alert);
    }
}

void PatrolBoss_UpdateMovement(ActorCtrl *ctrl, ModelInstance *actor) {
    s8 mode;

    mode = ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_mode;
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer += 1;
    switch (mode) {
    case PATROL_BOSS_ADVANCE:
        PatrolBoss_Advance(ctrl, actor);
        break;
    case PATROL_BOSS_WAIT:
        PatrolBoss_WaitForModeChange(ctrl, actor);
        break;
    case PATROL_BOSS_CHARGE:
        func_0013D088(ctrl, actor);
        break;
    }

    collision_w41_g_ease_bone_aim(ctrl, actor);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

s32 Boss_PatrolOnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage) {
    (void)damage;
    if (entity_w31_d_get_step_handler(ctrl) == script_behav_boss_idle) {
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_Patrol);
    }

    return WEAPON_HIT_DAMAGE;
}

void collision_w29_d_on_alert(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info) {
    CollisionW29DStateFn state_fn;

    (void)spell;
    (void)hit_info;
    state_fn = entity_w31_d_get_step_handler(ctrl);
    if (state_fn == collision_w29_d_boss_attack_recover) {
        entity_w31_d_queue_step_handler(ctrl, state_fn);
    } else if ((state_fn == script_behav_boss_alert) && (entity_ctrl_get_target_band(ctrl) >= 2)) {
        entity_w31_d_queue_step_handler(ctrl, collision_w29_d_boss_attack);
    }
}

s32 collision_w29_d_check_guard(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info) {
    f32 delta[4];
    ModelInstance *owner;

    (void)spell;
    if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active == 0) {
        return 1;
    }

    Vector_Subtract(delta, hit_info->spell_pos, hit_info->pos);
    owner = ctrl->actor;
    if (((owner->world_mat[2][0] * delta[0]) + (owner->world_mat[2][1] * delta[1]) +
                (owner->world_mat[2][2] * delta[2])) < 0.0f) {
        return 1;
    }

    return 2;
}

void collision_w29_d_on_hit(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 saved_pos[4];
    f32 *actor_pos;

    actor_pos = actor->pos;
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active = 0;
    Vector_Copy(saved_pos, actor_pos);
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_Patrol);
    }

    Vector_Copy(actor_pos, saved_pos);
}

void collision_w29_d_on_damage(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active = 0;
    if (entity_w31_d_get_step_handler(ctrl) == script_behav_boss_idle) {
        entity_play_sfx_1c4(ctrl);
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_Patrol);
    }
}
