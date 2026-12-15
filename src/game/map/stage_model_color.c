#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"

void func_00125A38(void) {
    Vec4 color = D_003543B0;
    ModelInstance *model;
    s32 count;
    s32 i;

    count = stage_control->slot_count;
    model = &stage_model_slots[1];
    for (i = 1; i < count; i++) {
        model->flags2 |= 0x40;
        model->pos[1] += 1600.0f;
        model++;
    }

    model = &stage_model_slots[1];
    memory_arena->primary_base = Model_CopyDrawPacket(memory_arena->primary_base, model);
    ModelPacket_SetColor(model, model->omd_packet_end, &color);
}
