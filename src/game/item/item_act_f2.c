/* Quick-item bar close helper. */
#include "common.h"
#include "item/item_act_f.h"
#include "game/item.h"

void item_act_f_close_quick_item_bar(void) {
    D_003496C0.timer = 0;
    D_003496C0.item_id = D_001FFAF1[0];
}
