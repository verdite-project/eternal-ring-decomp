/* Map lurker melee attack state handler. */
#include "common.h"
#include "map/map_behav.h"
#include "actor.h"

extern s32 entity_act_c_blend_or_play(
        ActorCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_act_c_is_anim_finished(ModelInstance *actor, s32 channel, s32 anim_id);
extern s32 func_0012F9C0(ActorCtrl *ctrl, s32 channel);
extern s32 func_0012FC38(ActorCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_turn_toward_target(ActorCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(ActorCtrl *ctrl, void *handler);
extern void func_0014A238(ActorCtrl *ctrl, ModelInstance *actor);

void map_lurker_action_attack(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 speed;

    if (ctrl->step_state == 0) {
        ctrl->wait_timer = 0;
        ctrl->step_state += 1;
        ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 0;
    }

    speed = 0.15f;
    entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->step_timer, 0x10, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 0x10, speed, 0) != 0) {
        if ((ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag == 0) &&
                (func_0012FC38(ctrl, 0, 1, 0x14) != 0)) {
            ACTOR_WORK(ctrl, ActorWorkAim)->hit_flag = 1;
        }

        if (entity_act_c_is_anim_finished(actor, 0, 8) != 0) {
            entity_w31_d_queue_step_handler(ctrl, func_0014A238);

            return;
        }

        if (actor->bones[0].frame_timer == 1) {
            func_0012F9C0(ctrl, 3);

            return;
        }

        return;
    }

    entity_w31_d_turn_toward_target(ctrl, 10.0f);
}
