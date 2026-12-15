/* Actor range reset and callback dispatch (0x001BADD0 - 0x001BAE58). */
#include "common.h"
#include "ui/ui_w29_g.h"
#include "actor.h"
#include "game/entity.h"
#include "game/libdev.h"
#include "game/ui.h"

void ui_w29_g_reset_actor_and_update_range(ActorCtrl *slot, ModelInstance *actor) {
    actor->flags &= 0xFFFB;
    actor->flags2 = actor->info->flags.fields.default_flags2;
    actor->death_frames = 0;
    slot->motion.fields.flags &= 0x7F;
    entity_act_e_dispatch_actor_action(slot);
    if (actor_update_range_flag(slot) != 0) {
        if (slot->unk_E0 != NULL) {
            ((void (*)(ActorCtrl *))slot->unk_E0)(slot);
        }
    } else {
        if (slot->on_in_range != NULL) {
            ((void (*)(ActorCtrl *))slot->on_in_range)(slot);
        }
    }
}
