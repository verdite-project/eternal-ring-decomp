/* Stage model setup from the spawn records, and the per-area model visibility. */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"

INCLUDE_ASM(func_00119670);

void Stage_CullModelsByArea(void) {
    u8 *list;
    ModelInstance *slot;
    s32 count;
    s32 n;
    s32 i;
    u8 area;
    u16 slot_count;

    if (game_work_state.cur_area == game_work_state.unk_270) {
        return;
    }

    area = game_work_state.cur_area;
    list = stage_control->area_visible[area];
    slot = stage_model_slots;
    slot_count = stage_control->slot_count;
    for (n = 0; n < 32 && list[n] != 0xFF; n++) {
    }

    if (n == 0) {
        return;
    }

    count = n;
    for (i = 0; i < slot_count; i++) {
        u8 id = slot->info->area;

        if (id == area) {
            slot->flags &= ~0x20;
        } else {
            for (n = 0; n < count && list[n] != id; n++) {
            }

            if (n == count) {
                slot->flags |= 0x20;
            } else {
                slot->flags &= ~0x20;
            }
        }

        slot++;
    }
}
