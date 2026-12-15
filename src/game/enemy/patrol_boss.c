#include "common.h"
#include "actor.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/effect.h"
#include "game/map_object.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "include_asm.h"

f32 patrol_boss_charge_start_speed = 4.8f;
f32 patrol_boss_charge_accel = 0.12f;
f32 patrol_boss_charge_max_speed = 5.0f;
f32 patrol_boss_advance_start_speed = 1.0f;
f32 patrol_boss_advance_accel = 0.02f;
f32 patrol_boss_advance_max_speed = 3.5f;
f32 patrol_boss_max_turn_deg = 60.0f;
f32 patrol_boss_tracking_rate = 20.0f;

void PatrolBoss_Init(ActorCtrl *ctrl) {
    ModelInstance *actor;

    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active = 0;
    ctrl->on_hit_b = ctrl->on_hit_a = PatrolBoss_ReactToHit;
    ctrl->unk_F8 = PatrolBoss_InterruptIdle;
    ctrl->on_update = PatrolBoss_UpdateMovement;
    ctrl->on_damage = PatrolBoss_Die;
    if (entity_act_d_has_parent_id(ctrl, 0x16) != 0) {
        ctrl->actor->info->spawn_mode = ctrl->parent->actor->info->spawn_mode;
        ctrl->target_range.max_angle = PI;
        ctrl->on_weapon_hit = MapObject_BlockWeaponDamage;
        ctrl->on_check_guard = effect_get_burst_count;
        ctrl->unk_6A = ctrl->parent->unk_6A;
        ctrl->on_alert = NULL;
        ctrl->sight_range = 0.0f;
    } else {
        ctrl->on_weapon_hit = Boss_PatrolOnWeaponHit;
        ctrl->on_alert = PatrolBoss_HandleAlert;
        ctrl->sight_range = 1000000.0f;
        ctrl->on_check_guard = PatrolBoss_CheckGuard;
    }

    PatrolBoss_SetPartChannels(ctrl);
    ctrl->actor->bones[4].skip_anim = 1;
    actor = ctrl->actor;
    actor->scale[2] = actor->scale[1] = actor->scale[0] = 1.5f;
    Actor_PlayAnim(actor, 1, 0, 0);
    Actor_PlayAnim(ctrl->actor, 0, 0, 0);
    entity_w31_d_queue_step_handler(ctrl, PatrolBoss_SelectIdleAction);
}

void PatrolBoss_SelectIdleAction(ActorCtrl *ctrl) {
    if (entity_w41_b_set_band_step_handler(ctrl, PatrolBoss_Strike, PatrolBoss_Strike,
                PatrolBoss_SelectAlertAction, PatrolBoss_SelectAlertAction, NULL) == 0) {
        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_ADVANCE);
        entity_act_c_blend_or_play(ctrl, 0, 0, ctrl->step_timer, 0x14, 0.1f, 0);
    }
}

void PatrolBoss_SelectAlertAction(ActorCtrl *ctrl) {
    PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
    if (entity_w41_b_set_band_step_handler(
                ctrl, PatrolBoss_Strike, PatrolBoss_Strike, NULL, NULL, PatrolBoss_Patrol) == 0) {
        entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0x5A, 0.1f, 1);
    }
}

void PatrolBoss_Strike(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        Actor_PlaySfx(ctrl, 3);
        ctrl->step_state += 1;
    /* fallthrough */
    case 1:
        if (entity_act_c_blend_or_play(ctrl, 0, 0xD, ctrl->step_timer, 0x5A, 0.1f, 0) != 0) {
            actor->anim_flags &= 0xFE;
            ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer = 0;
            ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->out_of_range_frames = 0;
            ctrl->step_state += 1;
        }

        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
        break;
    case 2:
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer += 1;
        switch (entity_ctrl_get_target_band(ctrl)) {
        case 0:
        case 1:
        case 2:
            ctrl->step_state += 1;
            break;
        case 3:
            if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer >= 0x79) {
                entity_w31_d_queue_step_handler(ctrl, PatrolBoss_SelectAlertAction);
            }

            break;
        case 4:
            ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->out_of_range_frames += 1;
            if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->out_of_range_frames >= 2) {
                entity_w31_d_queue_step_handler(ctrl, PatrolBoss_Patrol);
            }

            break;
        }

        break;
    case 3:
        actor->anim_flags |= 1;
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->strike_hit = 0;
        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_WAIT);
        ctrl->wait_timer = 0;
        ctrl->step_state += 1;
    /* fallthrough */
    case 4:
        if (entity_act_c_is_anim_finished(actor, 0, 0xD) != 0) {
            ctrl->wait_timer += 1;
            if (ctrl->wait_timer >= 0x1F) {
                entity_w31_d_queue_step_handler(ctrl, PatrolBoss_SelectAlertAction);
            }
        } else {
            if ((ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->strike_hit == 0) &&
                    (func_0012FC38(ctrl, 0, 1, 0x11) != 0)) {
                ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->strike_hit = 1;
            }

            if (actor->bones[3].frame_timer == 0x14) {
                Actor_PlaySfx(ctrl, 4);
            }
        }

        break;
    }
}

void PatrolBoss_Patrol(ActorCtrl *ctrl) {
    s32 elapsed;

    if (ctrl->step_state == 0) {
        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer = 0;
        ctrl->step_state += 1;
    }

    if (entity_w41_b_set_band_step_handler(ctrl, PatrolBoss_Strike, PatrolBoss_SelectAlertAction,
                PatrolBoss_SelectAlertAction, PatrolBoss_SelectAlertAction, NULL) != 0) {
        return;
    }

    entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 0x78, 0.1f, 1);
    elapsed = ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer + 1;
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->action_timer = elapsed;
    if (elapsed >= 0x259) {
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_SelectIdleAction);
    }
}

void PatrolBoss_StartAttack(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        Actor_PlaySfx(ctrl, 3);
        ctrl->step_state += 1;
    }

    if (entity_act_c_blend_or_play(ctrl, 0, 0xE, ctrl->step_timer, 0x14, 0.15f, 0) != 0) {
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active = 1;
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_RecoverFromAttack);
    }

    PatrolBoss_RequestMode(ctrl, PATROL_BOSS_CHARGE);
}

void PatrolBoss_RecoverFromAttack(ActorCtrl *ctrl) {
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
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_SelectAlertAction);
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

    PatrolBoss_UpdateHeadAim(ctrl, actor);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

s32 Boss_PatrolOnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage) {
    (void)damage;
    if (entity_w31_d_get_step_handler(ctrl) == PatrolBoss_SelectIdleAction) {
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_Patrol);
    }

    return WEAPON_HIT_DAMAGE;
}

void PatrolBoss_HandleAlert(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info) {
    ActorStepFn state_fn;

    (void)spell;
    (void)hit_info;
    state_fn = entity_w31_d_get_step_handler(ctrl);
    if (state_fn == PatrolBoss_RecoverFromAttack) {
        entity_w31_d_queue_step_handler(ctrl, state_fn);
    } else if ((state_fn == PatrolBoss_SelectAlertAction) &&
               (entity_ctrl_get_target_band(ctrl) >= 2)) {
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_StartAttack);
    }
}

s32 PatrolBoss_CheckGuard(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info) {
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

void PatrolBoss_ReactToHit(ActorCtrl *ctrl, ModelInstance *actor) {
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

void PatrolBoss_InterruptIdle(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->attack_active = 0;
    if (entity_w31_d_get_step_handler(ctrl) == PatrolBoss_SelectIdleAction) {
        entity_play_sfx_1c4(ctrl);
        entity_w31_d_queue_step_handler(ctrl, PatrolBoss_Patrol);
    }
}

void PatrolBoss_Die(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        PatrolBoss_RequestMode(ctrl, PATROL_BOSS_ADVANCE);
        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_mode == PATROL_BOSS_ADVANCE) {
            ctrl->wait_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 1:
        ctrl->wait_timer++;
        if (ctrl->wait_timer >= 41 && entity_act_c_try_play_anim(ctrl, 0, 2, 0.1f, 0) != 0) {
            entity_play_sfx_1c6(ctrl);
            ctrl->wait_timer = 0;
            ctrl->step_state++;
        }

        break;
    case 2:
        if (entity_motion_op_ba30(actor, 2) != 0) {
            ctrl->wait_timer++;
            if (ctrl->wait_timer >= 61) {
                entity_act_e_deactivate(ctrl);
            }
        }

        break;
    }

    if (ctrl->step_state != 2 && entity_act_c_try_play_anim(ctrl, 0, 2, 0.1f, 0) != 0) {
        actor->anim_flags &= 0xFE;
    }
}

void PatrolBoss_Advance(ActorCtrl *ctrl, ModelInstance *actor) {
    /* unused: PatrolBoss_UpdateMovement passes the model instance to every mode step */
    (void)actor;
    switch (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_phase) {
    case 0:
        PatrolBoss_PlayAdvanceAnimation(ctrl);
        entity_w44_e_set_forward_velocity(ctrl, patrol_boss_advance_start_speed);
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer = 0;
        ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_phase++;
        break;
    case 1:
        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer == 46) {
            Actor_PlaySfx(ctrl, 2);
        }

        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer < 47) {
            entity_w31_d_move_forward_xz_velocity(
                    ctrl, patrol_boss_advance_accel, patrol_boss_advance_max_speed);
        }

        if (PatrolBoss_IsMovementAnimationFinished(ctrl) != 0) {
            ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_phase++;
        }

        break;
    case 2:
        if (ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->requested_mode != PATROL_BOSS_ADVANCE) {
            PatrolBoss_SetMode(ctrl, ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->requested_mode);
        }

        break;
    }
}

void PatrolBoss_WaitForModeChange(ActorCtrl *ctrl, ModelInstance *actor) {
    s8 requested_mode;

    (void)actor;
    requested_mode = ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->requested_mode;
    if (requested_mode != PATROL_BOSS_WAIT) {
        PatrolBoss_SetMode(ctrl, requested_mode);
    }
}

INCLUDE_ASM(func_0013D088);

void PatrolBoss_UpdateHeadAim(ActorCtrl *ctrl, ModelInstance *actor) {
    /* The aim update reserves one unused vector in its stack frame. */
    f32 unused_vec[4];
    f32 raw_yaw;
    f32 aim_yaw;
    f32 clamped_yaw;

    (void)unused_vec;
    if (entity_w31_d_get_step_handler(ctrl) == PatrolBoss_SelectIdleAction) {
        return;
    }

    raw_yaw = entity_w31_a_calc_bone_aim_yaw_wrapped(actor, 4, ctrl->target_pos) + TWO_PI;
    aim_yaw = (raw_yaw - (f32)(s32)(raw_yaw / TWO_PI) * TWO_PI) - PI;
    clamped_yaw = (aim_yaw < -0.34906587f) ? -0.34906587f
                                           : ((0.34906587f < aim_yaw) ? 0.34906587f : aim_yaw);
    entity_act_h_ease_angle_toward(&actor->bones[4].rot[1], clamped_yaw, 30.0f);
}

void PatrolBoss_SetPartChannels(ActorCtrl *ctrl) {
    entity_set_part_flag(ctrl->actor, 2, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x25, 0x2A, 2);
}

void PatrolBoss_RequestMode(ActorCtrl *ctrl, s32 mode) {
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->requested_mode = mode;
}

void PatrolBoss_SetMode(ActorCtrl *ctrl, s32 mode) {
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_mode = mode;
    ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_timer =
            ACTOR_WORK(ctrl, ActorWorkPatrolBoss)->move_phase = 0;
}

u8 PatrolBoss_GetMovementAnimation(ActorCtrl *ctrl) {
    return ctrl->actor->channel_anims[1];
}

s32 PatrolBoss_IsMovementAnimationFinished(ActorCtrl *ctrl) {
    ModelInstance *actor = ctrl->actor;

    return entity_act_c_is_anim_finished(actor, 1, actor->channel_anims[1]);
}

s32 PatrolBoss_PlayChargeAnimation(ActorCtrl *ctrl) {
    s32 next_anim;

    switch (PatrolBoss_GetMovementAnimation(ctrl)) {
    case 9:
        next_anim = 0xA;
        break;
    case 8:
    case 10:
        next_anim = 9;
        break;
    default:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
        next_anim = 8;
        break;
    }

    Actor_PlayAnim(ctrl->actor, 1, next_anim, 0);

    return next_anim;
}

s32 PatrolBoss_PlayAdvanceAnimation(ActorCtrl *ctrl) {
    s32 next_anim;

    switch (PatrolBoss_GetMovementAnimation(ctrl)) {
    case 0:
    case 11:
    case 12:
        next_anim = 0;
        break;
    case 9:
        next_anim = 0xC;
        break;
    default:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
        next_anim = 0xB;
        break;
    }

    Actor_PlayAnim(ctrl->actor, 1, next_anim, 0);

    return next_anim;
}
