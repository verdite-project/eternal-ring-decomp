#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/map_object.h"

void WingedFlyer_Init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->pitch_speed = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->yaw_speed = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->move_speed = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkCallbacks)->unk_14 = 0;
    ctrl->actor->bones[5].skip_anim = 1;
    ctrl->actor->bones[3].skip_anim = 1;
    ctrl->actor->bones[4].skip_anim = 1;
    ctrl->actor->bones[2].skip_anim = 1;
    ctrl->on_hit_b = ctrl->on_hit_a = map_w30_c_enter_state_a;
    ctrl->on_update = map_w31_i_update_flyer;
    ctrl->on_alert = map_w30_c_nop_init;
    ctrl->sight_range = 1000000.0f;
    ctrl->unk_E0 = map_w30_c_cleanup_voice;
    ctrl->on_damage = map_w30_c_fall_and_deactivate;
    ctrl->motion.fields.flags |= 8;
    entity_w44_e_set_forward_velocity(ctrl, 0.0f);
    if (ctrl->actor->limits.height_limit == 0.0f) {
        ctrl->actor->limits.height_limit = 100.0f;
    }

    if (ctrl->actor->limits.clip_dist == 0.0f) {
        ctrl->actor->limits.clip_dist = 1500.0f;
    }

    entity_w31_d_queue_step_handler(ctrl, map_w31_b_nop_init);
    map_w31_i_set_cb_b(ctrl, map_w44_a_flyer_pitch_step);
    map_w31_i_set_cb_a(ctrl, map_w45_c_flyer_yaw_step);
    map_w31_i_set_cb_c(ctrl, map_w31_i_step_move_speed);
}
