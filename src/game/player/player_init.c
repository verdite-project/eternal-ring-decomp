#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"
#include "entity/entity_w31_d.h"

void func_00133FC0(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkLinked)->sub_action = NULL;
    ctrl->on_hit_a = player_check_reset;
    ctrl->on_hit_b = player_check_reset;
    ctrl->unk_F8 = player_check_idle_state;
    ctrl->flags |= 2;
    ctrl->on_update = player_idle_reset;
    ctrl->actor->bones[1].skip_anim = 1;
    entity_set_part_flag(ctrl->actor, 0, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 22, 32, 2);
    func_0012B540(ctrl->actor, 1, 10, 1);
    entity_w31_d_queue_step_handler(ctrl, player_motion_idle_blend);
}
