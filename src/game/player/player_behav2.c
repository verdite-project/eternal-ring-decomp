/* Player/unit flyer behavior: perch wait state. */
#include "common.h"
#include "player/player_behav.h"
#include "actor.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(
        void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(
        void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void func_00140C18(PlayerBehavCtrl *ctrl, ModelInstance *target);

void player_flyer_perch_wait(PlayerBehavCtrl *ctrl, ModelInstance *target) {
    ctrl->sub_phase = 0;
    ctrl->hover_height = target->pos[1];
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x78, 1, 0.05f);
    target->rot[0] = -HALF_PI;
    if (ctrl->step_timer >= 0x3D) {
        entity_w41_b_set_band_step_handler(
                ctrl, func_00140C18, func_00140C18, func_00140C18, func_00140C18, NULL);
    }
}
