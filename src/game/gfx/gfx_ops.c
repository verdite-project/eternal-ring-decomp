/* Stage model visibility group enables. */
#include "common.h"
#include "gfx/gfx_ops.h"
#include "actor.h"
#include "game/gfx.h"

void gfx_enable_stage_model_groups(void) {
    s32 i;

    for (i = 0x1; i < 0x17; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0x18; i < 0x26; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0x27; i < 0x49; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0x4A; i < 0x6D; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0x6E; i < 0x94; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0x95; i < 0x9F; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0xA0; i < 0xAA; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0xAB; i < 0xC1; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0xC2; i < 0xDD; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0xDE; i < 0xF9; i++) {
        stage_model_slots[i].flags |= 1;
    }

    for (i = 0xFA; i < 0x101; i++) {
        stage_model_slots[i].flags |= 1;
    }
}

void gfx_enable_stage_model_range(void) {
    ModelInstance *slot;
    s32 count;

    count = 0x20;
    slot = &stage_model_slots[7];
    do {
        count -= 1;
        slot->flags |= 1;
        slot += 1;
    } while (count >= 0);
}
