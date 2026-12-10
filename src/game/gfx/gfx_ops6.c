/* Stage slot 0xDA UV scrolling update. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/core.h"

void gfx_scroll_stage_slot_14700(void) {
    ModelInstance *slot;

    slot = &stage_model_slots[0xDA];
    func_001152D8(slot, slot->omd_packet_end, 0x80, 0.03f);
    func_00115408(slot, slot->omd_packet_end, 0x50, 0.8f);
}
