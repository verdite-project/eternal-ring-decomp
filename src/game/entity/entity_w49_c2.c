/* Entity controller array initialization, hierarchy linking, and initial step dispatch (0x001316A8 - 0x001318A0). */
#include "common.h"
#include "entity/entity_w49_c.h"
#include "actor.h"

void entity_w49_c_init_controllers(s32 count, EntityW49CCtrl *ctrls, ModelInstance *actors) {
    s32 i;
    EntityW49CCtrl *ctrl;
    ModelInstance *actor;
    ActorInfo *params;

    D_0035BF1C = 0;
    ctrl = ctrls;
    actor = actors;
    for (i = 0; i < count; i++, ctrl++, actor++) {
        params = actor->info;
        if (((EntityW49CActorData *)actor->data)->entity_id >= 0x41) {
            ((EntityW49CActorData *)actor->data)->entity_id = 0;
        }

        ctrl->index = i;
        func_00131930(ctrl, actor, ((EntityW49CActorData *)actor->data)->entity_id);
        ctrl->init_param = params->init_param;
        if (params->spawn_mode == 2) {
            if ((stage_entity_spawn_flags[current_stage_id][i / 8] >> (i % 8)) & 1) {
                ctrl->init_param = 0;
                ctrl->health = 0;
                ctrl->flags |= 0x80;
                actor->flags |= 4;
                ctrl->sub_index = 0;
            }
        }

        if (params->parent_index != 0 && params->parent_index < count) {
            ctrl->parent = &ctrls[params->parent_index];
        } else {
            ctrl->parent = NULL;
        }

        ctrl->child = NULL;
        ctrl->sibling = NULL;
    }

    ctrl = ctrls;
    for (i = 0; i < count; i++, ctrl++) {
        ctrl->child = entity_act_d_find_first_child(ctrl, ctrls, count);
        if (ctrl->parent != NULL) {
            func_001318D8(ctrl->parent, ctrl);
        }
    }

    ctrl = ctrls;
    for (i = 0; i < count; i++, ctrl++) {
        if (!(ctrl->flags & 0x80)) {
            entity_w31_d_call_step_handler(ctrl, D_00330080[ctrl->entity_id]);
        }
    }
}
