/* Aerial flyer aggro checks (0x0014EDF8 - 0x0014EEF0). */
#include "common.h"
#include "map_object/mapobj_behav.h"
#include "actor.h"
#include "game/map.h"
#include "game/map_object.h"
#include "game/math.h"
#include "game/entity.h"

s32 Flyer_ReactToWeaponHit(ActorCtrl *ctrl, ModelDamageInfo *damage) {
    (void)damage;
    if (mapobj_flyer_is_idle_state(ctrl) != 0) {
        if (mapobj_flyer_get_variant_idx(ctrl) == 6) {
            mapobj_flyer_start_death(ctrl);
        } else {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_takeoff);
        }

        return WEAPON_HIT_NO_DAMAGE;
    }

    return mapobj_flyer_get_alert_level(ctrl);
}

s32 mapobj_flyer_check_slot_aggro(ActorCtrl *ctrl, Spell *spell, SpellHitInfo *hit_info) {
    (void)hit_info;
    if (mapobj_flyer_is_idle_state(ctrl) != 0) {
        if (mapobj_flyer_get_variant_idx(ctrl) == Spell_FindStrongestElement(spell)) {
            mapobj_flyer_start_death(ctrl);
        } else {
            entity_w31_d_queue_step_handler(ctrl, map_w41_h_flyer_takeoff);
        }

        return 2;
    }

    return mapobj_flyer_get_alert_level(ctrl);
}
