/* TP2 model file loader and the TP2 part list parsers. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include "sdk/stdio.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"

u8 *Model_LoadTp2File(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf("Cannot Read TP2 File\n");

        return buf;
    }

    return Model_ParseTp2(buf, model, skip_alloc);
}

u8 *Model_ParseTp2(u8 *data, ModelInstance *model, s32 skip_alloc) {
    ModelOmdCursor cursor;
    ModelPartDef *part;
    ModelStripHeader *strip;
    s32 i;
    s32 j;

    cursor.byte = data;
    cursor.parts++;
    model->mesh_count = model->part_count = cursor.parts->part_count;
    cursor.parts++;
    if (skip_alloc == 0) {
        memory_arena->tail_base = Model_AllocPartNodes(memory_arena->tail_base, model);
    }

    model->part_defs = cursor.part;
    cursor.part += model->part_count;
    for (i = 0; i < model->mesh_count; i++) {
        part = &model->part_defs[i];
        if (skip_alloc == 0) {
            VEC4_COPY(model->bones[i].local_pos, &part->pos);
            VEC4_COPY(model->bones[i].rot, &part->rot);
            VEC4_COPY(model->bones[i].scale, &part->scale);
        }

        part->strips = cursor.strip;
        for (j = 0; j < model->part_defs[i].strip_count; j++) {
            strip = cursor.strip;
            cursor.strip++;
            cursor.byte += strip->tri_count * 0x20;
        }

        part->verts = cursor.vec;
        cursor.vec += part->vert_count;
        part->norms = cursor.quad;
        cursor.quad += part->norm_count;
    }

    return cursor.byte;
}

u8 *Model_ParseTp2ToArena(u8 *data, ModelInstance *model, u8 **arena) {
    ModelOmdCursor cursor;
    ModelPartDef *part;
    ModelStripHeader *strip;
    s32 i;
    s32 j;

    cursor.byte = data;
    cursor.parts++;
    model->mesh_count = model->part_count = cursor.parts->part_count;
    cursor.parts++;
    *arena = Model_AllocPartNodes(*arena, model);
    model->part_defs = cursor.part;
    cursor.part += model->part_count;
    for (i = 0; i < model->mesh_count; i++) {
        part = &model->part_defs[i];
        VEC4_COPY(model->bones[i].local_pos, &part->pos);
        VEC4_COPY(model->bones[i].rot, &part->rot);
        VEC4_COPY(model->bones[i].scale, &part->scale);
        part->strips = cursor.strip;
        for (j = 0; j < model->part_defs[i].strip_count; j++) {
            strip = cursor.strip;
            cursor.strip++;
            cursor.byte += strip->tri_count * 0x20;
        }

        part->verts = cursor.vec;
        cursor.vec += part->vert_count;
        part->norms = cursor.quad;
        cursor.quad += part->norm_count;
    }

    return cursor.byte;
}
