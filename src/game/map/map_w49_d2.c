/* Map stalker controller initialization (0x0014A968 - 0x0014AA14). */
#include "common.h"
#include "map/map_w49_d.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_stalker_action_init(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_stalker_cleanup(ActorCtrl *ctrl);
extern void map_stalker_on_die(ActorCtrl *ctrl, s32 param);
extern void map_stalker_on_hit(ActorCtrl *ctrl);
extern void map_stalker_set_phase(ActorCtrl *ctrl, s8 phase);

void map_w49_d_stalker_init(ActorCtrl *ctrl) {
    map_stalker_set_phase(ctrl, 0);
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    ctrl->on_hit_b = ctrl->on_hit_a = map_stalker_on_hit;
    ctrl->on_damage = map_stalker_on_die;
    ctrl->on_update = map_stalker_cleanup;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 3, 0xC, 2);
    if (ctrl->actor->clip_dist == 0.0f) {
        ctrl->actor->clip_dist = 500.0f;
    }

    ACTOR_AUX(ctrl, ActorAuxEvent)->move_slot = 0x50;
    entity_w31_d_queue_step_handler(ctrl, map_stalker_action_init);
}
