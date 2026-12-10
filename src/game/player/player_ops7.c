/* Player/unit combat mode initialization callback. */
#include "common.h"
#include "player/player_ops.h"
#include "model/model_ops.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void entity_w46_b_combat_wander(ActorCtrl *ctrl, ModelInstance *actor);

void player_init_combat(ActorCtrl *ctrl) {
    ModelInstance *actor;

    ACTOR_WORK(ctrl, ActorWorkLinked)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkLinked)->phase = 0;
    ctrl->on_update = player_combat_pause;
    ctrl->on_hit_a = player_combat_check_reset;
    ctrl->on_hit_b = player_combat_check_reset;
    ctrl->unk_F8 = player_combat_on_event;
    ctrl->on_default_mode = model_combat_on_damage;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xE, 0x1C, 2);
    actor = ctrl->actor;
    if (actor->clip_dist == 0.0f) {
        actor->clip_dist = 1500.0f;
    }

    entity_w31_d_queue_step_handler(ctrl, entity_w46_b_combat_wander);
}
