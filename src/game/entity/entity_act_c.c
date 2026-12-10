/* Entity animation clip duration, bone mask range, and step wrappers (0x0012B180 - 0x0012B23F). */
#include "common.h"
#include "entity/entity_act_c.h"
#include "actor.h"

s32 entity_act_c_get_anim_duration(ModelInstance *actor, s32 anim_id) {
    EntityActCAnimBank *anim_bank;

    if (anim_id < 0 || (anim_bank = ((EntityActCAnimBank *)actor->anim_bank),
                               anim_id >= anim_bank->clip_count)) {
        return 0;
    }

    return anim_bank->clips[anim_id]->duration;
}

void entity_act_c_set_bone_channel_mask_range(
        ModelInstance *actor, s32 start_bone, s32 end_bone, s32 mask) {
    s32 bone_idx;

    for (bone_idx = start_bone; bone_idx <= end_bone; bone_idx++) {
        actor->bones[bone_idx].channel_mask = mask;
    }
}

void entity_act_c_advance_ctrl_masked(
        EntityActCController *ctrl, s32 channel_mask, s32 step_delta) {
    ModelInstance *actor = ctrl->actor;

    func_0012B240(actor, actor->anim_flags & channel_mask, step_delta, ctrl->anim_speed);
}

void entity_act_c_advance_ctrl(EntityActCController *ctrl, s32 step_delta) {
    entity_act_c_advance_ctrl_masked(ctrl, 0xFF, step_delta);
}

void entity_act_c_step_ctrl_masked(EntityActCController *ctrl, s32 channel_mask) {
    ModelInstance *actor = ctrl->actor;

    func_0012B240(actor, actor->anim_flags & channel_mask, 1, ctrl->anim_speed);
}

void entity_act_c_step_ctrl(EntityActCController *ctrl, void *actor) {
    (void)actor;
    entity_act_c_step_ctrl_masked(ctrl, 0xFF);
}
