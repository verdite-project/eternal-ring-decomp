#include "common.h"
#include "game/item.h"
#include "game/ui.h"

void ListMenu_Open(s32 menu_id, s32 selected) {
    s32 i;
    s32 flag; /* the 1 is loaded before the loop counter only through a local */

    effect_config_menus[menu_id].timer = 0;
    effect_config_menus[menu_id].state = 1;
    effect_config_menus[menu_id].selected = selected;
    flag = 1;
    for (i = 7; i >= 0; i--) {
        effect_config_menus[menu_id].sfx_ids[i] = flag;
    }

    for (i = 0; i < 8; i++) {
        effect_config_menus[menu_id].cur_x[i] = effect_config_menus[menu_id].start_x;
        effect_config_menus[menu_id].cur_y[i] = effect_config_menus[menu_id].start_y;
    }

    item_act_a_set_cursor_target(effect_config_menus[menu_id].pos_x - 16,
            effect_config_menus[menu_id].pos_y + effect_config_menus[menu_id].selected * 16,
            effect_config_menus[menu_id].open_frames);
}
