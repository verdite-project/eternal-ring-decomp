/* Ring spell pillar initializer and state dispatcher (part 3: 0x001B4520 - 0x001B456C). */
#include "common.h"
#include "ui/ui_panel_d.h"
#include "actor.h"
#include "game/ui.h"

void ui_panel_d_init_pillar(Spell *spell) {
    spell->timer = 1;
    spell->state = 0;
    spell->active_flag = 0;
}

void ui_panel_d_update_pillar(Spell *spell) {
    D_0034C830[spell->state](spell);
}
