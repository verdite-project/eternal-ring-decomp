/* Ring prompt parameter update and item code formatting. */
#include "ring/ring_ops.h"
#include "sdk/stdio.h"
#include "game/ring.h"
#include "game/ui.h"

void ring_update_prompt_param(s32 slot_idx, s32 item_id, f32 scale) {
    RingPromptSlot *slot;

    if (slot_idx < 0x3F) {
        slot = &se_voice_slots[slot_idx];
        if (slot->active != 0) {
            if (item_id != -1) {
                slot->item_id = item_id;
            }

            if (scale > 0.0f) {
                slot->scale = scale;
            }
        }
    }
}

void ring_format_item_code(s32 param0, s32 param1, s8 *suffix, s32 code_num) {
    s8 code_buf[0x80];

    sprintf((void *)code_buf, (const void *)D_0035C1D8, code_num, suffix);
    func_00177858(param0, param1, code_buf);
}
