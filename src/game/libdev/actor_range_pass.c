#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/libdev.h"

void Actor_UpdateRangeCallbacks(void) {
    ActorCtrl *slot;
    s32 i;
    s32 n;
    ActorCallbackFn callback;
    f32 unused[4]; /* retail's frame has a 16-byte local nothing uses */

    (void)unused;
    slot = active_actor_slots;
    n = stage_control->active_slots;
    for (i = 0; i < n; i++, slot++) {
        if (actor_update_range_flag(slot) != 0) {
            callback = slot->unk_E0;
            if (callback != NULL) {
                callback(slot);
            }
        } else {
            callback = slot->on_in_range;
            if (callback != NULL) {
                callback(slot);
            }
        }
    }
}
