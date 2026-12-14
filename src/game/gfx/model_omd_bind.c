/* OMD hierarchy slot binding helpers, OP2 file loader and OP2 parser. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include "sdk/stdio.h"
#include "actor.h"
#include "game/gfx.h"

u8 *Model_BindSubOmd(u8 *data, ModelInstance *model) {
    ModelOmdHeader *header = (ModelOmdHeader *)data;
    u8 *cursor = data + sizeof(ModelOmdHeader);

    model->sub_omd_slots = (ModelOmdSlot *)cursor;
    model->part_count = header->part_count;
    model->mesh_count = model->part_count;
    cursor += model->part_count * sizeof(ModelOmdSlot);
    model->part_defs = (void *)(ModelPartDef *)cursor;
    model->render_flags |= 0x8000;
    cursor += model->part_count * sizeof(ModelPartDef);
    model->sub_packet_end = cursor;

    return data + header->total_size;
}

u8 *Model_LoadOmdHeaderOnlyFile(char *filename, u8 *buf, ModelInstance *model, s32 unused) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf(D_003540E0);

        return buf;
    }

    return Model_BindOmdHeaderOnly(buf, model, unused);
}

u8 *Model_BindOmdHeaderOnly(u8 *data, ModelInstance *model, s32 unused) {
    ModelOmdHeader *header = (ModelOmdHeader *)data;
    u8 *cursor = data + sizeof(ModelOmdHeader);

    (void)unused;
    model->omd_slots = (void *)(ModelOmdSlot *)cursor;
    model->part_count = header->part_count;
    model->mesh_count = model->part_count;
    cursor += model->part_count * sizeof(ModelOmdSlot);
    model->part_defs = (void *)(ModelPartDef *)cursor;
    model->render_flags |= 0x8000;
    cursor += model->part_count * sizeof(ModelPartDef);
    model->omd_packet_end = cursor;

    return data + header->total_size;
}

u8 *Model_LoadOp2File(char *filename, u8 *buf, ModelInstance *model) {
    if (System_GuardCheckStubA((s32)filename, (char *)buf) != 0) {
        printf(D_0035B918, filename);
        printf("Cannot Read OP2 File\n");
    }

    return Model_ParseOp2(buf, model);
}

u8 *Model_ParseOp2(u8 *data, ModelInstance *model) {
    ModelOmdCursor cursor;
    ModelPartDef *part;
    ModelStripHeader *strip;
    s32 i;
    s32 j;

    cursor.byte = data;
    cursor.parts++;
    model->part_count = model->mesh_count = cursor.parts->part_count;
    cursor.parts++;
    model->part_defs = cursor.part;
    cursor.part += model->part_count;
    for (i = 0; i < model->part_count; i++) {
        part = &model->part_defs[i];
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

    model->op2_extra = cursor.link;
    model->render_flags |= 0x4000;
    cursor.link += model->part_count;

    return cursor.byte;
}
