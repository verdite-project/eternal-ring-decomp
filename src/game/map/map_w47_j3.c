/* Hover entity knockback speed ramp step (0x00144B28 - 0x00144BB3). */
#include "common.h"
#include "map/map_w47_j.h"
#include "actor.h"

extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 hover_entity_apply_velocity(void *ctrl, void *actor);

f32 map_w47_j_hover_knockback_step(ActorCtrl *ctrl, ModelInstance *actor) {
    if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.3f) != 0) {
        if (actor->bones[0].frame_timer == 2) {
            ACTOR_WORK(ctrl, ActorWorkAim)->move_speed += D_0035BC54;
            if (ACTOR_WORK(ctrl, ActorWorkAim)->move_speed > D_0035BC58) {
                ACTOR_WORK(ctrl, ActorWorkAim)->move_speed = D_0035BC58;
            }
        }
    }

    return hover_entity_apply_velocity(ctrl, ctrl->actor);
}
