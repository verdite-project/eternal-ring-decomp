/* Drake head/neck bone-aiming update (0x0014FA18 - 0x0014FBA0). */
#include "common.h"
#include "map/map_w38_j.h"
#include "sdk/libvu0.h"

extern void entity_act_c_step_ctrl_masked(MapW38JCtrl *ctrl, s32 channel_mask);
extern void entity_aim_bone_clamped_deg(MapW38JActor *actor, s32 bone_idx, s32 parent_idx,
        f32 *target_pos, MapW38JAimLimits *limits, f32 rate);
extern void entity_w31_a_build_bone_matrix(MapW38JBone *bone, sceVu0FMATRIX parent_mat);
extern void entity_w31_a_update_actor_matrices(MapW38JActor *actor);
extern void func_0012DF90(MapW38JActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        MapW38JAimLimits *limits, f32 rate, f32 pitch_offset);

void map_w38_j_drake_update(MapW38JCtrl *ctrl, MapW38JActor *actor) {
    f32 aim_pos[4];
    f32 *rates;
    s32 i;
    s32 parent_idx;
    s32 bone_idx;

    if (ctrl->aim_active != 0) {
        bone_idx = 4;
        parent_idx = 3;
        aim_pos[0] = ctrl->aim_pos[0];
        aim_pos[1] = ctrl->aim_pos[1] + ctrl->aim_y_offset;
        aim_pos[2] = ctrl->aim_pos[2];
        aim_pos[3] = 0.0f;
        entity_w31_a_update_actor_matrices(actor);
        if (ctrl->track_active != 0) {
            rates = D_00330068;
        } else {
            rates = D_00330050;
        }

        for (i = 0; i < 4; i++, bone_idx++, parent_idx++) {
            entity_aim_bone_clamped_deg(
                    actor, bone_idx, parent_idx, aim_pos, &D_00330000[i], rates[i]);
            entity_w31_a_build_bone_matrix(
                    &actor->model->bones[bone_idx], actor->model->bones[parent_idx].mat);
        }

        func_0012DF90(actor, bone_idx, parent_idx, aim_pos, &D_00330000[i], rates[i],
                -D_0035BF0C * ctrl->breath_scale);
    } else {
        entity_act_c_step_ctrl_masked(ctrl, 2);
    }

    entity_act_c_step_ctrl_masked(ctrl, 1);
}
