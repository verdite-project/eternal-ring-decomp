#include "common.h"
#include "game_work.h"
#include "game/core.h"
#include "sdk/stdio.h"
#include "game/ring.h"
#include "game/ui.h"

void RingMenu_FormatEquippedLabels(void) {
    char unused[0x20];
    s32 i;
    u8 id;

    (void)unused;
    for (i = 0; i < 5; i++) {
        id = game_work_state.equipped_rings[i];
        if (id == 0) {
            sprintf(effect_config_menus[2].labels[i], "");
        } else {
            sprintf(effect_config_menus[2].labels[i], "\x01%s", spell_entry_table[id].name);
        }
    }

    for (i = 0; i < 5; i++) {
        id = game_work_state.equipped_rings[i + 5];
        if (id == 0) {
            sprintf(effect_config_menus[3].labels[i], "");
        } else {
            sprintf(effect_config_menus[3].labels[i], "\x01%s", spell_entry_table[id].name);
        }
    }
}

void ring_format_accessory_name(void) {
    char unused[0x20];
    u8 accessory_id;

    (void)unused;
    accessory_id = player_render_work.accessory_id;
    if (accessory_id == 0) {
        sprintf(D_00344A60, "");
    } else {
        sprintf(D_00344A60, "\x01%s", ring_info_table[accessory_id].name);
    }
}

void ring_clear_menu_selection(void) {
    s32 i;

    ring_menu_work.step = 0;
    for (i = 0x3F; i >= 0; i--) {
        ring_menu_work.equip_slots[i] = 0;
    }
}
