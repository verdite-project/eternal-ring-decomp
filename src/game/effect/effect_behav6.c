/* Effect-driven orb callbacks, hover steering, and mode selection (part 6: 0x00152FB0 - 0x001533F0). */
#include "common.h"
#include "effect/effect_behav.h"
#include "actor.h"
#include "game/entity.h"
#include "game/effect.h"
#include "game/enemy.h"

void effect_orb_update(ActorCtrl *ctrl, ModelInstance *actor) {
    if (entity_w31_d_get_step_handler(ctrl) != effect_orb_idle_wait) {
        ACTOR_WORK(ctrl, ActorWorkLinkedFx)->offset_x *= D_0035C038;
        ACTOR_WORK(ctrl, ActorWorkLinkedFx)->offset_y *= D_0035C038;
    }

    entity_act_c_step_ctrl(ctrl, actor);
    if (entity_w31_d_get_step_handler(ctrl) != ctrl->on_damage) {
        entity_w31_a_update_actor_matrices(actor);
        Bone_AimAtPoint(actor, 5, 4, ctrl->target_pos, &D_003302B0, D_0035BFDC);
    }

    entity_clamp_arena_pos(actor);
    effect_orb_update_child_rings(ctrl);
}

s32 effect_orb_check_child_hit(ActorCtrl *ctrl, Spell *hit, SpellHitInfo *hit_info) {
    ActorCtrl *node = ctrl->child;

    (void)hit_info;
    while (node != NULL) {
        if (entity_w41_b_has_entity_id(node, 0x30) != 0 && hit->owner == node) {
            return 2;
        }

        node = node->sibling;
    }

    return 1;
}

void effect_orb_on_hit(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        enemy_w48_f_set_linked_progress(ctrl, 0.0f);
        ctrl->step_state++;
    }

    if (ctrl->step_timer >= 0x1F) {
        effect_orb_choose_mode(ctrl);
    }
}

void effect_orb_on_damage(ActorCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        entity_free_voice(ctrl, 0);
        enemy_w48_f_set_linked_progress(ctrl, 0.0f);
        enemy_w44_i_deactivate_spawns(ctrl);
        actor->bones[21].hidden = 1;
        ctrl->step_state++;
    /* fallthrough */
    case 1:
        if (entity_motion_op_b890(ctrl, 7, ctrl->step_timer, 0x78, 0, 0.05f) != 0) {
            actor->anim_flags &= 0xFE;
            ctrl->velocity[1] = 0.0f;
            ctrl->step_state++;
        }

        break;
    case 2:
        ctrl->velocity[1] += 0.7f;
        entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]);
        break;
    }
}

void effect_orb_steer_hover(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 target_vec[4];
    f32 target_vel[4];

    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    Actor_WorldToLocalPos(target_vec, actor, ctrl->target_pos);
    target_vel[0] = Actor_CalcStrafeSign(ctrl, 1) * D_0035C018;
    target_vel[2] = -D_0035C020;
    if (target_vec[2] > D_0035C014 ||
            entity_w46_h_clamp_and_check_pos(NULL, ctrl, actor->pos) != 0) {
        target_vel[2] = -target_vel[2];
    }

    entity_act_h_add_clamped_f32(
            &ACTOR_WORK(ctrl, ActorWorkLinkedFx)->offset_x, target_vel[0], D_0035C024);
    entity_act_h_add_clamped_f32(
            &ACTOR_WORK(ctrl, ActorWorkLinkedFx)->offset_y, target_vel[2], D_0035C02C);
    entity_w44_e_set_strafe_velocity(ctrl, ACTOR_WORK(ctrl, ActorWorkLinkedFx)->offset_x,
            ACTOR_WORK(ctrl, ActorWorkLinkedFx)->offset_y);
    target_vel[1] = (target_vec[1] < 0.0f) ? -D_0035C01C : D_0035C01C;
    entity_act_h_add_clamped_f32(&ctrl->velocity[1], target_vel[1], D_0035C028);
    actor->pos[0] += ctrl->velocity[0];
    actor->pos[1] += ctrl->velocity[1];
    actor->pos[2] += ctrl->velocity[2];
    entity_act_h_ease_f32_clamped(
            &actor->pos[1], ctrl->target_pos[1], orb_height_ease, orb_height_step);
}

void effect_orb_choose_mode(ActorCtrl *ctrl) {
    if (ctrl->health < 1000 && enemy_w44_i_count_active_spawns(ctrl) == 0) {
        entity_w31_d_queue_step_handler(ctrl, Orb_ChargeTarget);
    } else {
        entity_w41_b_change_band_step_handler(ctrl, effect_orb_idle_wait, effect_orb_idle_wait,
                effect_orb_idle_wait, effect_orb_idle_wait, effect_orb_idle_wait);
    }
}
