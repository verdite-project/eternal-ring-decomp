#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "game/item.h"
#include "game/ring.h"

/* Adds count (negative to take) to the stock of item_id: items below 200, rings below 300,
   ring stock below 500 (also marking the ring seen) and magic levels above, each held between
   0 and 99. An item or ring that runs out is deselected. For rings the cap of 99 is written
   at the unadjusted id, as retail does. */
void Inventory_AddItem(s32 item_id, s32 count) {
    s32 slot;
    u8 reserved[0x10]; /* unused; retail reserves the frame */

    (void)reserved;
    if (item_id < 200) {
        item_icon_flags[item_id] += count;
        if (item_icon_flags[item_id] <= 0) {
            if (game_work_state.active_item == item_id) {
                game_work_state.active_item = 0;
            }
        }

        if (item_icon_flags[item_id] >= 99) {
            item_icon_flags[item_id] = 99;
        }
    } else if (item_id < 300) {
        slot = item_id - 200;
        ring_icon_flags[slot] += count;
        if (ring_icon_flags[slot] <= 0) {
            if (player_render_work.accessory_id == slot) {
                player_render_work.accessory_id = 0;
            }
        }

        if (ring_icon_flags[slot] >= 99) {
            ring_icon_flags[item_id] = 99;
        }
    } else if (item_id < 500) {
        slot = item_id - 300;
        ring_owned_counts[slot] += count;
        game_work_state.ring_seen_bits[slot / 32] |= 1 << slot;
        if (ring_owned_counts[slot] <= 0) {
            ring_owned_counts[slot] = 0;
        }

        if (ring_owned_counts[slot] >= 99) {
            ring_owned_counts[item_id] = 99;
        }
    } else {
        slot = item_id - 500;
        magic_level_table[slot] += count;
        if (magic_level_table[slot] <= 0) {
            magic_level_table[slot] = 0;
        }

        if (magic_level_table[slot] >= 99) {
            magic_level_table[slot] = 99;
        }
    }
}
