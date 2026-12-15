/* Block copy and model part lookup helpers. */
#include "common.h"
#include "actor.h"
#include "item/item_w44_c.h"
#include "game/item.h"

void item_w44_c_copy_block64(void *src, void *dst) {
    ItemW44CBlock64 *from;
    ItemW44CBlock64 *to;

    from = src;
    to = dst;
    *to = *from;
}

s32 Model_FindActivePart(ModelInstance *model) {
    s32 i;

    for (i = 0; i < model->part_count; i++) {
        if (model->bones[i].hidden == 1) {
            return (u16)i;
        }
    }

    return 0x270F;
}
