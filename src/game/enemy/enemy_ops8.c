/* Enemy debug menu state setter. */
#include "enemy/enemy_ops.h"

void enemy_debug_menu_set_state(EnemyDebugMenu *menu, EnemyDebugMenuFn page) {
    menu->page = page;
    menu->initialized = 0;
    menu->counter = 0;
}
