/* Shop and magic menu entry builders. */
#include "ring/ring_ops.h"
#include "sdk/string.h"
#include "game/ring.h"
#include "game/item.h"

void ring_build_shop_list(s32 shop_idx) {
    s32 i;
    s32 entry_count;
    RingShopSlot *slot;
    s16 item_id;

    slot = shop_inventory_slots[shop_idx];
    entry_count = 0;
    for (i = 0x3F; i >= 0; i--) {
        if (slot->active != 0) {
            if (slot->kind == 0) {
                item_id = slot->item_id;
                strcpy((void *)ring_menu_buffer->name_list.names[entry_count],
                        item_info_table[item_id].name);
                ring_menu_buffer->name_list.icon_ids[entry_count] =
                        *((u8 *)item_icon_flags + item_id);
                ring_menu_buffer->name_list.chosen_counts[entry_count] = 0;
                ring_menu_buffer->name_list.item_kinds[entry_count] = slot->price;
                ring_menu_buffer->name_list.entry_types[entry_count] = slot->kind;
                ring_menu_buffer->name_list.slot_indices[entry_count] = item_id;
                ring_menu_buffer->name_list.categories[entry_count] = D_00348140[item_id * 4];
            } else if (slot->kind == 1) {
                item_id = slot->item_id;
                strcpy((void *)ring_menu_buffer->name_list.names[entry_count],
                        ring_info_table[item_id].name);
                ring_menu_buffer->name_list.icon_ids[entry_count] =
                        *((u8 *)ring_icon_flags + item_id);
                ring_menu_buffer->name_list.chosen_counts[entry_count] = 0;
                ring_menu_buffer->name_list.item_kinds[entry_count] = slot->price;
                ring_menu_buffer->name_list.entry_types[entry_count] = slot->kind;
                ring_menu_buffer->name_list.slot_indices[entry_count] = item_id;
                ring_menu_buffer->name_list.categories[entry_count] = 6;
            }

            entry_count += 1;
        }

        slot += 1;
    }

    ring_menu_entry_count = entry_count;
}

void ring_build_magic_menu_entries(void) {
    s32 i;
    s32 entry_count;
    s8 *magic_levels;

    for (i = 0; i < 0x80; i++) {
        RingMenuListEntry *list = ring_menu_list_entries;

        list[i].slot_id = 0;
        list[i].quantity = 0;
        list[i].category = 0;
    }

    for (i = 0; i < 0x40; i++) {
        ring_menu_buffer->name_list.chosen_counts[i] = 0;
    }

    entry_count = 0;
    magic_levels = magic_level_table;
    for (i = 0; i < 0x40; i++) {
        if (magic_levels[i] != 0) {
            strcpy((void *)ring_menu_buffer->name_list.names[entry_count],
                    magic_info_table[i].name);
            ring_menu_buffer->name_list.icon_ids[entry_count] = magic_levels[i];
            ring_menu_buffer->name_list.item_kinds[entry_count] = magic_info_table[i].unk_01;
            ring_menu_buffer->name_list.magic_ids[entry_count] = magic_info_table[i].unk_00;
            ring_menu_buffer->name_list.chosen_counts[entry_count] = 0;
            ring_menu_buffer->name_list.slot_indices[entry_count] = i;
            entry_count += 1;
        }
    }

    ring_menu_entry_count = entry_count;
}
