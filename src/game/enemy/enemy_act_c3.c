/* Enemy linked action callbacks: lunge, hit/state hooks, and linked helpers (0x00155820 - 0x00155B9F). */
#include "common.h"
#include "enemy/enemy_act_c.h"
#include "actor.h"
#include "game/math.h"
#include "game/entity.h"
#include "game/effect.h"
#include "game/enemy.h"

void enemy_act_c_lunge(ActorCtrl *ctrl, ModelInstance *actor) {
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = 0;
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub = 0;
    }

    if (entity_act_c_blend_channels(ctrl, 3, 8, ctrl->step_timer, 0x10, 0, 0.15f) != 0) {
        if (ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub == 0) {
            if (func_0012FC38(ctrl, 0, 1, 0x14) != 0) {
                ACTOR_WORK(ctrl, ActorWorkLinked)->anim_sub = 1;
            }
        }

        if (entity_motion_op_ba30(actor, 8) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_act_c_idle_turn);
        } else if (actor->bones[0].frame_timer == 5) {
            Actor_PlaySfx(ctrl, 2);
        }
    } else {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
    }
}

void enemy_act_c_on_hit(ActorCtrl *ctrl) {
    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_idle_turn);
    }
}

void enemy_act_c_on_state_change(ActorCtrl *ctrl) {
    void *handler = entity_w31_d_get_step_handler(ctrl);

    if (handler == enemy_act_c_init) {
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_wait_step);
    } else if (handler == HomeReturn_WalkHome) {
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_idle_turn);
    }
}

void enemy_act_c_update_linked(ActorCtrl *ctrl, void *actor) {
    (void)actor;
    if (ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl != NULL &&
            (ctrl->motion.fields.flags & 0x80)) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl = NULL;
    }

    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void enemy_act_c_aim_head(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_w31_a_update_actor_matrices(actor);
    Bone_AimAtPoint(actor, 4, 3, ctrl->target_pos, &D_00330330, D_0035C0E4);
}

s32 enemy_act_c_check_linked_los(ActorCtrl *ctrl) {
    ActorCtrl *linked = ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl;
    void *handler;

    if (linked == NULL) {
        return 1;
    }

    handler = enemy_act_c_get_linked_handler(ctrl);
    if (handler == HomeReturn_WalkHome) {
        return 1;
    }

    if (handler == enemy_act_c_lunge) {
        return 0;
    }

    if (Vec_DistanceXZ(linked->actor->pos, ctrl->target_pos) < 300.0f) {
        return 0;
    }

    if (entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->actor->pos) != 0) {
        if (entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->target_pos) != 0) {
            return 1;
        }
    }

    return 0;
}

s32 enemy_act_c_has_linked_track(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl == NULL) {
        return 0;
    }

    return ACTOR_WORK(
            ((ActorCtrl *)ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl), ActorWorkLinked)
            ->track_target;
}

void *enemy_act_c_get_linked_handler(ActorCtrl *ctrl) {
    if (ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl == NULL) {
        return NULL;
    }

    return entity_w31_d_get_step_handler(ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl);
}
