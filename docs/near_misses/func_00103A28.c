/*
 * func_00103A28 (0x103A28): near, 28 off on an opcode-aligned diff (70 against 73 instructions).
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"

u8 *func_00103A28(u8 *data, ModelInstance *model, s32 skip_alloc) {
    ModelOmdHeader *header;
    ModelOmdCursor cursor;
    s32 i;

    cursor.byte = data;
    header = cursor.header;
    model->mesh_count = model->part_count = header->part_count;
    if (skip_alloc == 0) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, model);
    }
    cursor.header++;
    model->omd_slots = cursor.slot;
    cursor.slot += model->part_count;
    model->render_flags |= 0x8000;
    cursor.part += model->part_count;
    model->omd_packet_end = cursor.byte;
    if (skip_alloc == 0) {
        for (i = 0; i < model->part_count; i++) {
            VEC4_COPY(model->bones[i].local_pos, &model->part_defs[i].pos);
            VEC4_COPY(model->bones[i].rot, &model->part_defs[i].rot);
            VEC4_COPY(model->bones[i].scale, &model->part_defs[i].scale);
            ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
        }
    }
    return data + header->total_size;
}
