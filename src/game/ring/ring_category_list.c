#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/ring.h"
#include "game/ui.h"

void RingMenu_BuildCategoryList(s32 category, s32 skip_equipped) {
    s32 i;
    s32 count;
    s32 slot;
    s32 equipped;

    for (i = 0; i < 128; i++) {
        RingMenuListEntry *list = ring_menu_list_entries;

        list[i].slot_id = 0;
        list[i].quantity = 0;
        list[i].category = 0;
    }

    count = 0;
    for (i = 0; i < 128; i++) {
        if (ring_owned_counts[i] != 0 && spell_entry_table[i].unk_06 == category) {
            equipped = 0;
            if (skip_equipped == 1) {
                for (slot = 0; slot < 10; slot++) {
                    if (game_work_state.equipped_rings[slot] == i) {
                        equipped++;
                    }
                }
            }

            if (equipped != ring_owned_counts[i]) {
                ring_menu_list_entries[count].slot_id = i;
                ring_menu_list_entries[count].quantity = ring_owned_counts[i] - equipped;
                ring_menu_list_entries[count].category = RingMenu_GetCategory(i);
                count++;
            }
        }
    }

    ring_menu_entry_count = count;
}
