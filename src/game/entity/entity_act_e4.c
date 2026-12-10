/* Entity debug camera and menu entry callbacks (0x00132890 - 0x00132934). */
#include "common.h"
#include "entity/entity_act_e.h"
#include "actor.h"
#include "game/entity.h"

s32 entity_act_e_debug_enter_cam(ActorCtrl *ctrl) {
    if (!Actor_ResyncPeers(ctrl)) {
        return 0;
    }

    entity_w31_d_queue_step_handler(ctrl, ActorDebug_PlaceAtCamera);

    return 1;
}

s32 entity_act_e_debug_enter_menu(ActorCtrl *ctrl, EntityActEHitInfo *hit) {
    if (((hit->flags >> 8) & 3) == 2) {
        return 0;
    }

    if (!Actor_ResyncPeers(ctrl)) {
        return 0;
    }

    entity_w31_d_queue_step_handler(ctrl, ActorDebug_RunMenu);

    return 1;
}
