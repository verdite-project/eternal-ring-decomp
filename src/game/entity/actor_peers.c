#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/entity.h"

s32 Actor_ResyncPeers(ActorCtrl *ctrl) {
    s32 i;
    ActorCtrl *slot = active_actor_slots;

    for (i = 0; i < stage_control->active_slots; i++, slot++) {
        if (slot->entity_id == ctrl->entity_id && slot != ctrl) {
            if (entity_w31_d_get_step_handler(slot) != entity_act_e_init_health) {
                entity_w31_d_call_step_handler(slot, entity_act_e_sync_entity_id);
            }
        }
    }

    return 1;
}
