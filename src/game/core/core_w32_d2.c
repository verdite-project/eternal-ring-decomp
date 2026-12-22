/* Stage model arena loading helpers (0x00125790 - 0x00125817). */
#include "common.h"
#include "core/core_w32_d.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"

void core_w32_d_load_stage_model_pair(void) {
    u8 *alloc_ptr;

    alloc_ptr = Model_CopyDrawPacket(memory_arena->primary_base, &stage_model_slots[0x236]);
    memory_arena->primary_base = alloc_ptr;
    memory_arena->primary_base = Model_CopyDrawPacket(alloc_ptr, &stage_model_slots[0x2C9]);
}

void core_w32_d_load_stage_model_slot_12(void) {
    memory_arena->primary_base =
            Model_CopyDrawPacket(memory_arena->primary_base, &stage_model_slots[0xC]);
}
