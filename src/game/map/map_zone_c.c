/* Map zone C parent queries and beam initialization (0x00150240 - 0x0015034F). */
#include "common.h"
#include "map/map_zone_c.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_act_d_has_parent_id(ActorCtrl *ctrl, s32 target_id);
extern s32 effect_beam_on_trigger_a(ActorCtrl *ctrl);
extern s32 effect_beam_on_trigger_b(ActorCtrl *ctrl);
extern void effect_free_voice_cb(ActorCtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void func_00150350(ActorCtrl *ctrl);
extern void map_w47_a_guardian_aim_update(ActorCtrl *ctrl, ModelInstance *actor);

s8 map_zone_c_get_parent_track_target(ActorCtrl *ctrl) {
    if (entity_act_d_has_parent_id(ctrl, 0x11) == 0) {
        return 0;
    }

    return ACTOR_WORK(ctrl->parent, ActorWorkAim)->track_target;
}

s32 map_zone_c_is_parent_dead(ActorCtrl *ctrl) {
    if (entity_act_d_has_parent_id(ctrl, 0x11) == 0) {
        return 0;
    }

    return ctrl->parent->health < 1;
}

void map_zone_c_beam_init(ActorCtrl *ctrl) {
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = 0.0f;
    ctrl->on_update = map_w47_a_guardian_aim_update;
    ctrl->on_default_mode = effect_beam_on_trigger_a;
    ctrl->on_check_guard = effect_beam_on_trigger_b;
    ctrl->unk_E0 = effect_free_voice_cb;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 4, 9, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xA, 0xB, 4);
    entity_w31_d_queue_step_handler(ctrl, func_00150350);
}
