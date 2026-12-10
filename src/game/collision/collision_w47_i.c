/* Boss entity initialization (0x0013C510 - 0x0013C657). */
#include "common.h"
#include "collision/collision_w47_i.h"
#include "actor.h"
#include "game/effect.h"
#include "game/map_object.h"

extern s32 entity_act_d_has_parent_id(ActorCtrl *ctrl, s32 target_id);
extern void collision_w31_f_init_parts(ActorCtrl *ctrl);
extern s32 func_0012B540(ModelInstance *actor, s32 channel, s32 anim_id, s32 start_frame);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void collision_w29_d_update(ActorCtrl *ctrl, ModelInstance *actor);
extern void collision_w29_d_on_hit(ActorCtrl *ctrl, ModelInstance *actor);
extern void collision_w29_d_on_damage(ActorCtrl *ctrl);
extern s32 collision_w29_d_on_sight(ActorCtrl *ctrl);
extern void collision_w29_d_on_alert(ActorCtrl *ctrl);
extern s32 collision_w29_d_check_guard(ActorCtrl *ctrl, ModelInstance *actor, void *hit_span);
extern void script_behav_boss_idle(ActorCtrl *ctrl);

void collision_w47_i_boss_init(ActorCtrl *ctrl) {
    ModelInstance *actor;

    ACTOR_WORK(ctrl, ActorWorkAim)->attack_active = 0;
    ctrl->on_hit_b = ctrl->on_hit_a = collision_w29_d_on_hit;
    ctrl->unk_F8 = collision_w29_d_on_damage;
    ctrl->on_update = collision_w29_d_update;
    ctrl->on_damage = func_0013CE28;
    if (entity_act_d_has_parent_id(ctrl, 0x16) != 0) {
        ctrl->actor->info->spawn_mode = ctrl->parent->actor->info->spawn_mode;
        ctrl->target_range.max_angle = PI;
        ctrl->on_default_mode = mapobj_behav_get_default_mode;
        ctrl->on_check_guard = effect_get_burst_count;
        ctrl->unk_6A = ctrl->parent->unk_6A;
        ctrl->on_alert = NULL;
        ctrl->sight_range = 0.0f;
    } else {
        ctrl->on_default_mode = collision_w29_d_on_sight;
        ctrl->on_alert = collision_w29_d_on_alert;
        ctrl->sight_range = 1000000.0f;
        ctrl->on_check_guard = collision_w29_d_check_guard;
    }

    collision_w31_f_init_parts(ctrl);
    ctrl->actor->bones[4].skip_anim = 1;
    actor = ctrl->actor;
    actor->scale[2] = actor->scale[1] = actor->scale[0] = 1.5f;
    func_0012B540(actor, 1, 0, 0);
    func_0012B540(ctrl->actor, 0, 0, 0);
    entity_w31_d_queue_step_handler(ctrl, script_behav_boss_idle);
}
