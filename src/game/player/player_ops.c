/* Player/unit idle motion blend and wait state callbacks. */
#include "player/player_ops.h"
#include "sdk/stdlib.h"
#include "actor.h"

extern s32 entity_motion_op_b890(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_b930(
        ActorCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w46_b_turn_bone_aim(ActorCtrl *ctrl, f32 limit);
extern void entity_w46_b_idle_effect_step(ActorCtrl *ctrl, ModelInstance *actor);

void player_motion_idle_blend(ActorCtrl *ctrl) {
    entity_motion_op_b930(ctrl, 0, ctrl->step_timer, 0x1E, 1, 0.1f);
}

void player_idle_enter(ActorCtrl *ctrl) {
    player_idle_wait(ctrl);
}

void player_idle_wait(ActorCtrl *ctrl) {
    f32 yaw_diff;

    if (ctrl->step_state == 0) {
        s32 delay = (rand() % 0x3C) + 0x96;

        ctrl->step_state += 1;
        ctrl->wait_timer = delay;
    }

    entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 0x28, 1, 0.08f);
    yaw_diff = entity_w46_b_turn_bone_aim(ctrl, 30.0f);
    ctrl->wait_timer -= 1;
    if (ctrl->wait_timer <= 0) {
        ctrl->wait_timer = 0;
        if (yaw_diff <= 0.17453294f) {
            entity_w31_d_queue_step_handler(ctrl, entity_w46_b_idle_effect_step);
        }
    }
}
