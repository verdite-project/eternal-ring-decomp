/* Script-driven guard entity peer lookup, initialization, and patrol (part 3: 0x0013B5B0 - 0x0013B840). */
#include "common.h"
#include "script/script_behav.h"
#include "math/vu0.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/entity.h"
#include "game/math.h"

extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern f32 entity_ctrl_dist_xz_to_target(ActorCtrl *ctrl);
extern s32 entity_ctrl_get_target_band(ActorCtrl *ctrl);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_abs_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w31_d_pick_step_handler(
        ActorCtrl *ctrl, s32 weight, void *handler_a, void *handler_b);
extern void *entity_w41_b_set_band_step_handler(
        ActorCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

ActorCtrl *script_behav_find_front_peer(ActorCtrl *ctrl, ActorCtrl *node, f32 *best_dist) {
    ActorCtrl *best_node;
    f32 diff[4];
    f32 dist;
    f32 chosen_dist;

    if (node == NULL) {
        return NULL;
    }

    best_node = NULL;
    if (node->child != NULL) {
        best_node = script_behav_find_front_peer(ctrl, node->child, best_dist);
    }

    if (node->sibling != NULL) {
        best_node = script_behav_find_front_peer(ctrl, node->sibling, best_dist);
    }

    if (node->health > 0 && ctrl != node && node->entity_id == ctrl->entity_id) {
        Vector_Subtract(diff, node->actor->pos, ctrl->actor->pos);
        dist = sqrtf(diff[0] * diff[0] + diff[2] * diff[2]);
        if (dist < *best_dist) {
            if (0.0f < diff[0] * ctrl->actor->world_mat[2][0] +
                               diff[2] * ctrl->actor->world_mat[2][2]) {
                // match: retail stores uninitialized $f20 into *best_dist
                *best_dist = chosen_dist;
                best_node = node;
            }
        }
    }

    return best_node;
}

void script_behav_init_action_timer(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkAnchor)->action_timer == 0) {
        func_0012F9C0(ctrl, 2);
        ACTOR_WORK(ctrl, ActorWorkAnchor)->action_timer = entity_rand_range(0xB4, 0x12C);
    }
}

void script_behav_init_guard(ActorCtrl *ctrl) {
    ModelInstance *actor;

    ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed = 1.0f;
    actor = ctrl->actor;
    ctrl->on_update = script_behav_guard_update;
    ctrl->on_hit_a = script_behav_guard_on_hit;
    ctrl->on_hit_b = script_behav_guard_on_hit;
    ctrl->on_damage = script_behav_guard_on_damage;
    if (actor->clip_dist == 0.0f) {
        actor->clip_dist = 3000.0f;
    }

    ACTOR_AUX(ctrl, ActorAuxEvent)->move_slot = (s8)D_0035BABC;
    script_behav_set_shield_flag(ctrl, 0);
    entity_w31_d_queue_step_handler(ctrl, script_behav_guard_idle_enter);
}

void script_behav_guard_idle_enter(ActorCtrl *ctrl) {
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.1f);
    entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, script_behav_guard_alert,
            script_behav_guard_alert, func_0013BD90, NULL);
}

void script_behav_guard_patrol(ActorCtrl *ctrl) {
    f32 cur_dist;

    script_behav_guard_reset_anim(ctrl);
    if (entity_w31_d_abs_turn_toward_target(ctrl, 15.0f) <= 1.2217306f) {
        if (entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack,
                    script_behav_guard_alert, NULL, NULL, script_behav_guard_idle_enter) != 0) {
            return;
        }
    }

    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    if (ctrl->step_state == 0) {
        ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_14 = 0;
        ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_18 = 0;
        ACTOR_WORK(ctrl, ActorWorkAnchor)->countdown = entity_rand_range(1, 0x14);
        ACTOR_WORK(ctrl, ActorWorkAnchor)->prev_dist = entity_ctrl_dist_xz_to_target(ctrl);
        ctrl->step_state++;
    } else {
        cur_dist = entity_ctrl_dist_xz_to_target(ctrl);
        if (cur_dist == ACTOR_WORK(ctrl, ActorWorkAnchor)->prev_dist) {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10++;
        } else if (cur_dist < ACTOR_WORK(ctrl, ActorWorkAnchor)->prev_dist) {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_14++;
        } else {
            ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_18++;
        }

        ACTOR_WORK(ctrl, ActorWorkAnchor)->prev_dist = cur_dist;
        if (--ACTOR_WORK(ctrl, ActorWorkAnchor)->countdown <= 0) {
            if (entity_ctrl_get_target_band(ctrl) < 3) {
                if (ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_14 >
                        ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_18) {
                    entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
                } else {
                    entity_w31_d_pick_step_handler(ctrl, 0x46, script_behav_guard_alert, NULL);
                    entity_w31_d_pick_step_handler(ctrl, 0x1E, func_0013BD90, NULL);
                }
            } else if (ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_14 >
                       ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_18) {
                entity_w31_d_queue_step_handler(ctrl, func_0013BD90);
            } else if (ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_18 >
                       ACTOR_WORK(ctrl, ActorWorkAnchor)->unk_10) {
                if (entity_w31_d_pick_step_handler(ctrl, 0xA, func_0013BD90, NULL) == 0) {
                    entity_w31_d_pick_step_handler(ctrl, 2, script_behav_guard_turn_wait, NULL);
                }
            } else {
                entity_w31_d_pick_step_handler(ctrl, 0xA, func_0013BD90, NULL);
            }
        }
    }
}
