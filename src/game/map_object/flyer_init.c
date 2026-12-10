#include "common.h"
#include "actor.h"
#include "entity/entity_w31_d.h"
#include "map/map_w30_c.h"
#include "map/map_w48_e.h"
#include "game/entity.h"
#include "game/map.h"
#include "game/map_object.h"

void Flyer_Init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->attack_active = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->aim_z_offset = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase = -1;
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = -1;
    mapobj_flyer_set_goal_pos(ctrl, ctrl->anchor_pos[0], ctrl->anchor_pos[1], ctrl->anchor_pos[2]);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xE, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1A, 0x1E, 2);
    ctrl->on_hit_b = ctrl->on_hit_a = mapobj_flyer_on_hit;
    ctrl->on_update = Flyer_Update;
    ctrl->on_default_mode = mapobj_flyer_check_aggro;
    ctrl->on_check_guard = mapobj_flyer_check_slot_aggro;
    ctrl->on_alert = map_w48_e_flyer_evade_check;
    ctrl->sight_range = 1000000.0f;
    ctrl->flags |= 8;
    if (ctrl->entity_id == 0x26) {
        entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_hover);
    } else {
        entity_w31_d_queue_step_handler(ctrl, map_w30_c_flyer_idle_setup);
    }
}
