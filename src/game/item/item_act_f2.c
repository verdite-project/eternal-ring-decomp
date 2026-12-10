/* Quick-item bar close helper. */
#include "common.h"
#include "item/item_act_f.h"
#include "game/item.h"
#include "game/ui.h"

void item_act_f_close_quick_item_bar(void) {
    ring_select_bar.timer = 0;
    ring_select_bar.slot = D_001FFAF1[0];
}
