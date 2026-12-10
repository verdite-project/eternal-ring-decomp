/* Boss part entity initialization (0x00140868 - 0x00140917). */
#include "common.h"
#include "collision/collision_w46_c.h"
#include "game/collision.h"
#include "actor.h"
#include "game/entity.h"
#include "game/player.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 player_behav_check_owner_hit(void *ctrl, void *hit);

void collision_w46_c_init_boss_part(ActorCtrl *ctrl) {
    if (entity_act_d_has_parent_id(ctrl, 0x13) == 0) {
        entity_act_e_deactivate(ctrl);

        return;
    }

    ctrl->flags |= 4;
    ctrl->on_update = collision_act_c_part_update;
    ACTOR_AUX(ctrl, ActorAuxEvent)->event_fn = collision_act_b_boss_sync_parts;
    ctrl->on_hit_b = ctrl->on_hit_a = collision_act_c_part_on_hit;
    ctrl->on_damage = func_00140A20;
    ctrl->on_check_guard = player_behav_check_owner_hit;
    ctrl->health = 0x7530;
    player_behav_copy_parent_bone(ctrl, ctrl->actor);
    entity_w31_d_queue_step_handler(ctrl, collision_act_c_part_idle);
}
