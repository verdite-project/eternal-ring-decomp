#include "common.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/input.h"

void EnemyDebugMenu_RunMainPage(EnemyDebugMenu *menu) {
    s32 cursor;
    u32 i;

    if (menu->initialized == 0) {
        menu->selected = 0;
        menu->initialized = 1;
    }

    cursor = menu->selected;
    debug_adjust_s32(
            pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &cursor, 1, 0, 8, 1);
    menu->selected = cursor;
    /* retail keeps the empty loop over the nine page lines (their printing is compiled out) */
    for (i = 0; i < 9; i++) {
    }

    debug_adjust_s32(
            pad_debug_buttons_held & pad_debug_buttons_pressed, 0x40, 0x10, &cursor, 1, 0, 8, 1);
    if (pad_debug_buttons_held & pad_debug_buttons_pressed & 0x2000) {
        enemy_debug_menu_set_state(menu, enemy_debug_menu_pages[cursor].page);
    }
}
