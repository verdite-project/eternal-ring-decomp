/* Map zone B head aiming, enter-a dispatch, init_b, and idle_b state (0x001463F0 - 0x00146597). */
#include "common.h"
#include "map/map_zone_b.h"
#include "actor.h"
#include "game/collision.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/map.h"

void map_zone_b_aim_head_bones(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 9, 2, ctrl->target_pos, D_0032FF20, D_0035BC94);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 0xB, 0xA, ctrl->target_pos, D_0032FF30, D_0035BCD4);
    entity_w31_a_update_actor_matrices(actor);
}

ActorStepFn map_zone_b_dispatch_enter_a(ActorCtrl *ctrl) {
    return entity_w41_b_change_band_step_handler(ctrl, guardian_entity_enter_a,
            map_w30_f_patrol_step, map_w30_f_patrol_step, map_w30_f_patrol_step,
            map_w30_f_patrol_step);
}

void map_zone_b_init_b(ActorCtrl *ctrl) {
    ctrl->on_update = Swooper_Update;
    ctrl->on_hit_b = ctrl->on_hit_a = map_w31_c_recover_push;
    ctrl->unk_F8 = map_w31_c_on_wake;
    entity_w31_d_queue_step_handler(ctrl, map_zone_b_action_idle_b);
}

void map_zone_b_action_idle_b(ActorCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->wait_timer = entity_rand_range(0x1E, 0x96);
        ctrl->step_state += 1;
    }

    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x1E, 1, 0.08f);
    if (entity_w41_b_set_band_step_handler(ctrl, map_zone_b_action_swoop_b,
                map_zone_b_action_swoop_b, Swooper_Lunge, map_zone_b_action_attack_b, NULL) != 0) {
        return;
    }

    if (--ctrl->wait_timer < 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w46_f_patrol_swoop);
    }
}
