/* Entity patrol AI initialization. */
#include "common.h"
#include "entity/entity_ai.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 entity_w41_b_has_entity_id(ActorCtrl *ctrl, s32 entity_id);
extern s32 entity_act_d_has_parent_id(ActorCtrl *ctrl, s32 entity_id);
extern void enemy_act_c_init(ActorCtrl *ctrl);
extern void enemy_act_c_on_hit(ActorCtrl *ctrl);
extern void enemy_act_c_on_state_change(ActorCtrl *ctrl);
extern void enemy_act_c_update_linked(ActorCtrl *ctrl, ModelInstance *actor);

void entity_patrol_init(ActorCtrl *ctrl) {
    ModelInstance *actor;

    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->sub_action = NULL;
    if (entity_act_d_has_parent_id(ctrl, ctrl->entity_id) != 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl = ctrl->parent;
    } else if (entity_w41_b_has_entity_id(ctrl->child, ctrl->entity_id) != 0) {
        ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl = ctrl->child;
    } else {
        ACTOR_WORK(ctrl, ActorWorkLinked)->linked_ctrl = NULL;
    }

    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 3, 0xE, 2);
    actor = ctrl->actor;
    ctrl->on_update = enemy_act_c_update_linked;
    ctrl->on_hit_b = ctrl->on_hit_a = enemy_act_c_on_hit;
    ctrl->unk_F8 = enemy_act_c_on_state_change;
    if (actor->clip_dist == 0.0f) {
        actor->clip_dist = 2000.0f;
    }

    entity_w31_d_queue_step_handler(ctrl, enemy_act_c_init);
}
