/* Combat wander step handler (0x00134958 - 0x00134B60). */
#include "common.h"
#include "entity/entity_w46_b.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"

void entity_w46_b_combat_wander(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 anim_speed;
    f32 yaw_offset;
    f64 angle_diff;
    // match: volatile prevents CSE from caching root->parent in $v1 across the loop
    volatile ActorCtrl *root;

    ACTOR_WORK(ctrl, ActorWorkLinked)->phase = 0;
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = entity_rand_range(0x78, 0x12C);
        yaw_offset = ((f32)entity_rand_signed_range(0xA, 0x2D) * PI) / 180.0f;
        ctrl->step_state++;
        ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw = actor->rot[1] + yaw_offset;
    }

    anim_speed = 0.1f;
    entity_act_c_try_play_anim(ctrl, 1, 0, anim_speed, 1);
    ctrl->wait_timer--;
    if (ctrl->wait_timer < 0) {
        ctrl->wait_timer = 0;
        entity_act_c_try_play_anim(ctrl, 0, 0xC, 0.5f, 0);
        angle_diff = (f64)entity_act_h_ease_angle_toward(
                &actor->rot[1], ACTOR_WORK(ctrl, ActorWorkLinked)->turn_start_yaw, 10.0f);
        if (angle_diff < 0.0) {
            angle_diff = -angle_diff;
        }

        if (angle_diff <= (f64)DEG_TO_RAD(1.0f)) {
            entity_w31_d_queue_step_handler(ctrl, entity_w46_b_combat_wander);
        }
    } else {
        entity_act_c_try_play_anim(ctrl, 0, 0, anim_speed, 1);
    }

    if (entity_w41_b_set_band_step_handler(ctrl, ActorCombat_SwingAttack, ActorCombat_SwingAttack,
                entity_w37_e_combat_advance, entity_w37_e_combat_advance, NULL) != NULL) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->phase = 1;

        return;
    }

    root = ctrl;
    while (root->parent != NULL) {
        root = root->parent;
    }

    if (player_find_alert_node((ActorCtrl *)root) != NULL) {
        entity_set_step_state(ctrl, player_combat_alert_turn, entity_rand_range(0x14, 0x3C));
    }
}
