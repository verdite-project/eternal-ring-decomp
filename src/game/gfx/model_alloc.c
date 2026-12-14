/* Model part node arena allocation, transform reset, the OMD file loader and the OMD parsers. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include "sdk/stdio.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"

u8 *Model_AllocPartNodes(u8 *arena_ptr, ModelInstance *model) {
    sceVu0FVECTOR default_color = { 128.0f, 128.0f, 128.0f, 255.0f };
    u32 unaligned;

    (void)default_color;
    unaligned = (u32)arena_ptr & 0xF;
    if (unaligned != 0) {
        arena_ptr += 0x10 - unaligned;
    }

    model->bones = (Bone *)arena_ptr;
    arena_ptr += model->part_count * sizeof(Bone);

    return arena_ptr;
}

void Model_ResetTransform(ModelInstance *model) {
    model->pos[0] = 0.0f;
    model->pos[1] = 0.0f;
    model->pos[2] = 0.0f;
    model->pos[3] = 1.0f;
    model->rot[0] = 0.0f;
    model->rot[1] = 0.0f;
    model->rot[2] = 0.0f;
    model->rot[3] = 1.0f;
}

u8 *Model_LoadOmdFile(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf(D_003540E0);

        return buf;
    }

    return Model_ParseOmd(buf, model, skip_alloc);
}

u8 *Model_ParseOmd(u8 *data, ModelInstance *model, s32 skip_alloc) {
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
    model->part_defs = cursor.part;
    model->render_flags |= 0x8000;
    cursor.part += model->part_count;
    model->omd_packet_end = cursor.byte;
    if (skip_alloc == 0) {
        for (i = 0; i < model->part_count; i++) {
            VEC4_COPY(model->bones[i].local_pos, &model->part_defs[i].pos);
            VEC4_COPY(model->bones[i].rot, &model->part_defs[i].rot);
            VEC4_COPY(model->bones[i].scale, &model->part_defs[i].scale);
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[i], model->bones[i].mat);
        }
    }

    /* the end through the cursor keeps data, cursor and header in three registers */
    cursor.byte = data + header->total_size;

    return cursor.byte;
}

u8 *Model_ParseOmdKeepPartDefs(u8 *data, ModelInstance *model, s32 skip_alloc) {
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
    model->render_flags |= 0x8000;
    model->omd_slots = cursor.slot;
    cursor.slot += model->part_count;
    cursor.part += model->part_count;
    model->omd_packet_end = cursor.byte;
    if (skip_alloc == 0) {
        for (i = 0; i < model->part_count; i++) {
            VEC4_COPY(model->bones[i].local_pos, &model->part_defs[i].pos);
            VEC4_COPY(model->bones[i].rot, &model->part_defs[i].rot);
            VEC4_COPY(model->bones[i].scale, &model->part_defs[i].scale);
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[i], model->bones[i].mat);
        }
    }

    /* the end through the cursor keeps data, cursor and header in three registers */
    cursor.byte = data + header->total_size;

    return cursor.byte;
}
