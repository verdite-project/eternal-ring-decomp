/* Entity caster summon helper and sub-timer reset. */
#include "common.h"
#include "entity/entity_ai.h"

extern EntityAiSummon *func_0012C360(
        EntityAiCtrl *ctrl, s32 effect_id, s32 flag, f32 *pos, f32 *rot);
extern s32 func_00154800(EntityAiCtrl *ctrl, EntityAiSummon *summon);

void entity_caster_ensure_summon(EntityAiCtrl *ctrl) {
    EntityAiActor *actor;

    if (func_00154800(ctrl, ctrl->linked_entity) == 0) {
        actor = ctrl->actor;
        ctrl->linked_entity =
                func_0012C360(ctrl, 0xAE, 2, actor->model->bones[11].mat[3], actor->rot);
    }
}

void entity_ai_reset_sub_timers(EntityAiCtrl *ctrl) {
    ctrl->action_timer = 0;
    ctrl->phase_timer = 0;
}
