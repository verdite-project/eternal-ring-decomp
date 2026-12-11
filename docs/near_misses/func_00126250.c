/*
 * func_00126250 (0x126250): near 26 of 58.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "include_asm.h"

void func_00126250(void) {
    s32 i;

    stage_actor_model_slots[0].flags |= 2;
    for (i = 2; i < 15; i++) {
        stage_actor_model_slots[i].flags |= 2;
    }

    stage_actor_model_slots[9].flags |= 0x83;
    stage_actor_model_slots[10].flags |= 0x82;
    stage_actor_model_slots[11].flags |= 0x82;
    stage_actor_model_slots[12].flags |= 0x82;
    stage_actor_model_slots[13].flags |= 0x82;
    stage_actor_model_slots[14].flags |= 0x82;
    stage_actor_model_slots[0].flags |= 0x80;
    stage_actor_model_slots[2].flags |= 0x80;
    stage_actor_model_slots[3].flags |= 0x80;
    stage_actor_model_slots[4].flags |= 0x80;
    stage_actor_model_slots[5].flags |= 0x80;
    stage_actor_model_slots[6].flags |= 0x80;
    stage_actor_model_slots[7].flags |= 0x80;
    stage_actor_model_slots[8].flags |= 0x80;
}

INCLUDE_ASM(func_00126338);
