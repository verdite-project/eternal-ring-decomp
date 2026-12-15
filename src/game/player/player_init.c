#include "common.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"

void func_00133FC0(ActorCtrl *ctrl) {
    /* The pointer preserves the order of the reset and callback stores. */
    f32 **target_pos = &ACTOR_WORK(ctrl, ActorWorkLinked)->link.target_pos;

    *target_pos = NULL;
    ctrl->on_hit_a = player_check_reset;
    ctrl->on_hit_b = player_check_reset;
    ctrl->unk_F8 = player_check_idle_state;
    ctrl->motion.fields.flags |= 2;
    ctrl->on_update = player_idle_reset;
    ctrl->actor->bones[1].skip_anim = 1;
    entity_set_part_flag(ctrl->actor, 0, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 22, 32, 2);
    Actor_PlayAnim(ctrl->actor, 1, 10, 1);
    entity_w31_d_queue_step_handler(ctrl, player_motion_idle_blend);
}
