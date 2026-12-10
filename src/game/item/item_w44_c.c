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

s32 item_w44_c_find_active_part(ModelInstance *model) {
    u16 count = model->part_count;
    s32 i = 0;
    u8 *state_ptr;

    if (count != 0) {
        state_ptr = &model->bones->hidden;
        do {
            if (*state_ptr == 1) {
                return i & 0xFFFF;
            }

            i++;
            state_ptr += sizeof(Bone);
        } while (i < count);
    }

    return 0x270F;
}
