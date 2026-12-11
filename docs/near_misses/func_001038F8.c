/*
 * func_001038F8 (0x1038F8): near 68 of 70.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * Needs the header changes in func_001038F8.headers.diff.
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "include_asm.h"

static inline u8 *Model_ParseOmdInline(u8 *data, ModelInstance *model, s32 skip_alloc) {
    ModelOmdHeader *header;
    ModelOmdCursor cursor;
    s32 i;

    cursor.byte = data;
    header = cursor.header;
    model->part_count = header->part_count;
    model->mesh_count = model->part_count;
    if (skip_alloc == 0) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, model);
    }
    cursor.header++;
    model->omd_slots = cursor.slot;
    cursor.slot += model->part_count;
    model->part_defs = cursor.part;
    model->render_flags |= 0x8000;
    cursor.part += model->part_count;
    model->omd_packet_end = cursor.byte;
    if (skip_alloc == 0) {
        for (i = 0; i < model->part_count; i++) {
            Bone *bone = &model->bones[i];
            ModelPartDef *part = &model->part_defs[i];

            VEC4_COPY(bone->local_pos, &part->pos);
            VEC4_COPY(bone->rot, &part->rot);
            VEC4_COPY(bone->scale, &part->scale);
            ModelXform_BuildPartMatrix(model, bone, bone->mat);
        }
    }
    return data + header->total_size;
}

u8 *func_001038F8(u8 *data, ModelInstance *model, s32 skip_alloc) {
    return Model_ParseOmdInline(data, model, skip_alloc);
}
INCLUDE_ASM(func_00103A28);
