#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "include_asm.h"

INCLUDE_ASM(func_00127198);

void func_001275B0(void) {
    gs_vram_shift_down(0x3240, 0x80, 0x80, 0x13, 1);
    stage_actor_model_slots[1].flags |= 0x100;
    stage_actor_model_slots[2].flags |= 0x100;
    if (stage_actor_model_slots[1].pos[0] < -510.0f) {
        stage_actor_model_slots[1].flags |= 2;
    } else if (!(stage_actor_model_slots[1].flags & 1)) {
        stage_actor_model_slots[1].flags &= ~2;
    }

    if (stage_actor_model_slots[2].pos[0] < -510.0f) {
        stage_actor_model_slots[2].flags |= 2;
    } else {
        stage_actor_model_slots[2].flags &= ~2;
    }
}
