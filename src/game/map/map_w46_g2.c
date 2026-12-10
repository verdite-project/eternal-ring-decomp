/* Guardian entity initialization handler (0x00145120 - 0x00145207). */
#include "common.h"
#include "map/map_w46_g.h"
#include "actor.h"
#include "game/map.h"
#include "game/entity.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void guardian_entity_step(void *ctrl);
extern s32 map_w35_j_can_react_a(void *ctrl);
extern s32 map_w35_j_can_react_b(void *ctrl);
extern void map_w35_j_check_target_in_sight(void *ctrl, void *hit);
extern void map_zone_b_on_die(void *ctrl, void *target);
extern void map_zone_b_on_hit(void *ctrl);

void map_w46_g_guardian_init(ActorCtrl *ctrl) {
    ModelInstance *actor;

    ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase = 0;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 2, 8, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1C, 0x20, 2);
    actor = ctrl->actor;
    ctrl->sight_range = D_0035BCD8 * D_0035BCD8;
    ctrl->on_update = func_00145D08;
    ctrl->on_hit_b = ctrl->on_hit_a = map_zone_b_on_hit;
    ctrl->on_damage = map_zone_b_on_die;
    ctrl->on_default_mode = map_w35_j_can_react_a;
    ctrl->on_check_guard = map_w35_j_can_react_b;
    ctrl->on_alert = map_w35_j_check_target_in_sight;
    if (actor->clip_dist == 0.0f) {
        actor->clip_dist = 1500.0f;
    }

    ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[0][1] = 0x3A;
    ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[1][1] = 0x3A;
    ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[2][1] = 0x3A;
    ACTOR_AUX(ctrl, ActorAuxSfx)->sfx_params[5][1] = 0x3A;
    entity_w31_d_queue_step_handler(ctrl, guardian_entity_step);
}
