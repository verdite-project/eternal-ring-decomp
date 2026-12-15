/* Entity debug camera and menu entry callbacks (0x00132890 - 0x00132934). */
#include "common.h"
#include "entity/entity_act_e.h"
#include "actor.h"
#include "game/entity.h"

s32 ActorDebug_OnWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage) {
    (void)damage;
    if (!Actor_ResyncPeers(ctrl)) {
        return WEAPON_HIT_IGNORE;
    }

    entity_w31_d_queue_step_handler(ctrl, ActorDebug_PlaceAtCamera);

    return WEAPON_HIT_DAMAGE;
}

s32 entity_act_e_debug_enter_menu(ActorCtrl *ctrl, Spell *hit, SpellHitInfo *hit_info) {
    (void)hit_info;
    if (((hit->flags >> 8) & 3) == 2) {
        return 0;
    }

    if (!Actor_ResyncPeers(ctrl)) {
        return 0;
    }

    entity_w31_d_queue_step_handler(ctrl, ActorDebug_RunMenu);

    return 1;
}
