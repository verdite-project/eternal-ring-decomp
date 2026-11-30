/* Stage slot 0xDA UV scrolling update. */
#include "common.h"
#include "gfx/gfx_ops.h"

void gfx_scroll_stage_slot_14700(void) {
    GfxModelSlot *slot;

    slot = &((GfxModelSlot *)stage_model_slots)[0xDA];
    func_001152D8(slot, slot->omd_packet_end, 0x80, 0.03f);
    func_00115408(slot, slot->omd_packet_end, 0x50, 0.8f);
}
