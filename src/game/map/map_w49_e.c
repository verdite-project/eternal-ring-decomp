/* Map guardian spell cast action (0x0014B688 - 0x0014B7BC). */
#include "common.h"
#include "map/map_w49_e.h"
#include "actor.h"
#include "game/entity.h"

extern s32 entity_act_c_blend_channels(
        ActorCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void *entity_w44_e_spawn_aimed_bone_spell(
        ActorCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
extern void map_guardian_action_idle(ActorCtrl *ctrl);

void map_w49_e_guardian_cast(ActorCtrl *ctrl, ModelInstance *actor) {
    entity_w31_d_turn_toward_target(ctrl, 20.0f);
    switch (ctrl->step_state) {
    case 0:
        ACTOR_WORK(ctrl, ActorWorkHover)->start_yaw = 0.0f;
        ctrl->step_state += 1;
        break;
    case 1:
        if (entity_act_c_blend_channels(ctrl, 3, 0xB, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
            if (entity_w44_e_spawn_aimed_bone_spell(ctrl, 0xA2, 3, 0x12) == NULL) {
                ACTOR_WORK(ctrl, ActorWorkHover)->track_target += 1;
                ACTOR_WORK(ctrl, ActorWorkHover)->cast_cooldown = entity_rand_range(1, 0xA);
            } else {
                ACTOR_WORK(ctrl, ActorWorkHover)->track_target = 0;
                ACTOR_WORK(ctrl, ActorWorkHover)->cast_cooldown = entity_rand_range(0x96, 0xF0);
            }

            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        if (entity_act_c_is_anim_finished(actor, 0, 0xB) != 0) {
            entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
        }

        break;
    }
}
