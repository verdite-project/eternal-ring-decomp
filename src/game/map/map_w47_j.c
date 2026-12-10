/* Colossus slam attack state handler (0x00143D88 - 0x00143EB3). */
#include "common.h"
#include "map/map_w47_j.h"
#include "actor.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(void *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern void *func_0012C360(void *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern void func_0012F9C0(void *ctrl, s32 channel);
extern void func_00143480(MapW47JCtrl *ctrl, ModelInstance *actor);

void map_w47_j_colossus_slam_attack(MapW47JCtrl *ctrl, ModelInstance *actor) {
    Bone *model;
    s32 state_id;

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_motion_op_b890(ctrl, 0xA, ctrl->step_timer, 0x1E, 0, 0.08f) != 0) {
            model = actor->bones;
            state_id = model[0].frame_timer;
            if (state_id == 0x28) {
                func_0012F9C0(ctrl, 3);
            } else if (state_id >= 0x29) {
                func_0012C360(ctrl, 0x8E, 1, model[10].mat[3], actor->rot);
                ctrl->wait_timer = 0;
                ctrl->step_state += 1;
            }
        }

        break;
    case 1:
        if (entity_motion_op_ba30(actor, 0xA) != 0) {
            ctrl->wait_timer += 1;
            if ((s16)ctrl->wait_timer >= 0x1F) {
                entity_w31_d_queue_step_handler(ctrl, func_00143480);
            }
        }

        break;
    }
}
