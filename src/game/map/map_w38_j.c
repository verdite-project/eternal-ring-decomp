/* Drake head/neck bone-aiming update (0x0014FA18 - 0x0014FBA0). */
#include "common.h"
#include "map/map_w38_j.h"
#include "sdk/libvu0.h"
#include "actor.h"
#include "game/entity.h"

extern void entity_act_c_step_ctrl_masked(ActorCtrl *ctrl, s32 channel_mask);
extern void entity_aim_bone_clamped_deg(ModelInstance *actor, s32 bone_idx, s32 parent_idx,
        f32 *target_pos, MapW38JAimLimits *limits, f32 rate);
extern void func_0012DF90(ModelInstance *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos,
        MapW38JAimLimits *limits, f32 rate, f32 pitch_offset);

void map_w38_j_drake_update(ActorCtrl *ctrl, ModelInstance *actor) {
    f32 aim_pos[4];
    f32 *rates;
    s32 i;
    s32 parent_idx;
    s32 bone_idx;

    if (ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_active != 0) {
        bone_idx = 4;
        parent_idx = 3;
        aim_pos[0] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[0];
        aim_pos[1] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[1] +
                     ACTOR_WORK(ctrl, ActorWorkAnchor)->turn_rate;
        aim_pos[2] = ACTOR_WORK(ctrl, ActorWorkAnchor)->aim_pos[2];
        aim_pos[3] = 0.0f;
        entity_w31_a_update_actor_matrices(actor);
        if (ACTOR_WORK(ctrl, ActorWorkAnchor)->sub_phase != 0) {
            rates = D_00330068;
        } else {
            rates = D_00330050;
        }

        for (i = 0; i < 4; i++, bone_idx++, parent_idx++) {
            entity_aim_bone_clamped_deg(
                    actor, bone_idx, parent_idx, aim_pos, &D_00330000[i], rates[i]);
            entity_w31_a_build_bone_matrix(&actor->bones[bone_idx], actor->bones[parent_idx].mat);
        }

        func_0012DF90(actor, bone_idx, parent_idx, aim_pos, &D_00330000[i], rates[i],
                -D_0035BF0C * ACTOR_WORK(ctrl, ActorWorkAnchor)->move_speed);
    } else {
        entity_act_c_step_ctrl_masked(ctrl, 2);
    }

    entity_act_c_step_ctrl_masked(ctrl, 1);
}
