/* Map sentry attack state handler (0x00149AB8 - 0x00149C0F). */
#include "common.h"
#include "map/map_w47_j.h"
#include "actor.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern void func_0012F9C0(void *ctrl, s32 channel);
extern void *func_00158480(s32 kind, f32 *pos, f32 *rot, s32 param, f32 scale_a, f32 scale_b);
extern void map_sentry_action_idle(void *ctrl);

void map_w47_j_sentry_action_attack(MapW47JCtrl *ctrl, ModelInstance *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 8, 0, 0.1f) != 0) {
            ctrl->step_state += 1;
        } else if (actor->engage_range != 0.0f) {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
        }

        break;
    case 1:
        if (actor->bones[0].frame_timer == 0x2A) {
            func_0012F9C0(ctrl, 2);
            func_00158480(1, actor->pos, actor->rot, (s32)D_0035BDC4, D_0035BDC8, D_0035BDCC);
        }

        if (entity_motion_op_ba30(actor, 8) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }

        break;
    case 2:
        if (ctrl->step_timer >= 0x1F) {
            entity_w31_d_queue_step_handler(ctrl, map_sentry_action_idle);
        }

        break;
    }
}
