/* Map zone C guardian initialization (0x00150878 - 0x00150987). */
#include "common.h"
#include "map/map_w47_a.h"
#include "actor.h"
#include "game/entity.h"

extern void map_w35_i_set_eye_visible(ActorCtrl *ctrl, s32 visible);
extern void entity_set_part_flag(ModelInstance *actor, s32 index, s8 flag);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void map_zone_c_guardian_update(ActorCtrl *ctrl, ModelInstance *actor);
extern void map_zone_c_guardian_on_hit(ActorCtrl *ctrl);
extern void effect_guardian_spawn(ActorCtrl *ctrl);

void map_w47_a_guardian_init(ActorCtrl *ctrl) {
    map_w35_i_set_eye_visible(ctrl, 0);
    ACTOR_WORK(ctrl, ActorWorkAim)->active_flag = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->action_timer_24 = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase_timer = 0;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[0] = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[1] = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->goal_pos[2] = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = 0.0f;
    ACTOR_WORK(ctrl, ActorWorkAim)->track_target = -1;
    ACTOR_WORK(ctrl, ActorWorkAim)->phase = -1;
    ctrl->on_update = map_zone_c_guardian_update;
    ctrl->on_hit_a = map_zone_c_guardian_on_hit;
    ctrl->on_hit_b = map_zone_c_guardian_on_hit;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x1A, 0x21, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0, 1, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 8, 0xA, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xC, 0xE, 4);
    entity_set_part_flag(ctrl->actor, 5, 8);
    ctrl->actor->bones[7].skip_anim = 1;
    ctrl->actor->bones[11].skip_anim = 1;
    ctrl->actor->bones[3].skip_anim = 1;
    ctrl->flags |= 8;
    entity_w31_d_queue_step_handler(ctrl, effect_guardian_spawn);
}
