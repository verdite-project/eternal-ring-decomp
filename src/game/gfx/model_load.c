#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/collision.h"
#include "sdk/stdio.h"

u8 *Model_LoadTp2File(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc) {
    if (System_GuardCheckStubA(filename, buf) != 0) {
        printf("%s\n", filename);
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
            cursor.byte += strip->tri_count * sizeof(ModelStripVertex);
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
            cursor.byte += strip->tri_count * sizeof(ModelStripVertex);
        }

        part->verts = cursor.vec;
        cursor.vec += part->vert_count;
        part->norms = cursor.quad;
        cursor.quad += part->norm_count;
    }

    return cursor.byte;
}

u8 *Model_AllocPartNodes(u8 *arena_ptr, ModelInstance *model) {
    /* The allocator copies the initial colour even when it does not use it. */
    sceVu0FVECTOR default_color = { 128.0f, 128.0f, 128.0f, 255.0f };
    u32 unaligned;
    void *base;

    (void)default_color;
    unaligned = (uptr)arena_ptr & 0xF;
    if (unaligned != 0) {
        arena_ptr += 0x10 - unaligned;
    }

    base = arena_ptr;
    model->bones = base;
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
    if (System_GuardCheckStubA(filename, buf) != 0) {
        printf("%s\n", filename);
        printf("Cannot Read OMD File\n");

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
            /* Retail assumes an integer result before testing the part count. */
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[i], model->bones[i].mat);
        }
    }

    /* Keep the end pointer in the same cursor as the input. */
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
            /* Retail assumes an integer result before testing the part count. */
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    model, &model->bones[i], model->bones[i].mat);
        }
    }

    /* Keep the end pointer in the same cursor as the input. */
    cursor.byte = data + header->total_size;

    return cursor.byte;
}

u8 *Model_BindSubOmd(u8 *data, ModelInstance *model) {
    void *raw = data;
    ModelOmdHeader *header = raw;
    u8 *cursor = data + sizeof(ModelOmdHeader);

    raw = cursor;
    model->sub_omd_slots = raw;
    model->part_count = header->part_count;
    model->mesh_count = model->part_count;
    cursor += model->part_count * sizeof(ModelOmdSlot);
    raw = cursor;
    model->part_defs = raw;
    model->render_flags |= 0x8000;
    cursor += model->part_count * sizeof(ModelPartDef);
    model->sub_packet_end = cursor;

    return data + header->total_size;
}

u8 *Model_LoadOmdHeaderOnlyFile(char *filename, u8 *buf, ModelInstance *model, s32 unused) {
    if (System_GuardCheckStubA(filename, buf) != 0) {
        printf("%s\n", filename);
        printf("Cannot Read OMD File\n");

        return buf;
    }

    return Model_BindOmdHeaderOnly(buf, model, unused);
}

u8 *Model_BindOmdHeaderOnly(u8 *data, ModelInstance *model, s32 unused) {
    void *raw = data;
    ModelOmdHeader *header = raw;
    u8 *cursor = data + sizeof(ModelOmdHeader);

    (void)unused;
    raw = cursor;
    model->omd_slots = raw;
    model->part_count = header->part_count;
    model->mesh_count = model->part_count;
    cursor += model->part_count * sizeof(ModelOmdSlot);
    raw = cursor;
    model->part_defs = raw;
    model->render_flags |= 0x8000;
    cursor += model->part_count * sizeof(ModelPartDef);
    model->omd_packet_end = cursor;

    return data + header->total_size;
}

u8 *Model_LoadOp2File(char *filename, u8 *buf, ModelInstance *model) {
    if (System_GuardCheckStubA(filename, buf) != 0) {
        printf("%s\n", filename);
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
            cursor.byte += strip->tri_count * sizeof(ModelStripVertex);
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

u8 *Model_LoadVmdFile(char *filename, u8 *buf, ModelInstance *model) {
    if (System_GuardCheckStubA(filename, buf) != 0) {
        printf("%s\n", filename);
        printf("Cannot Read VMD File\n");
        model->vmd_data = NULL;

        return buf;
    }

    return Model_ParseVmd(buf, model);
}

u8 *Model_ParseVmd(u8 *data, ModelInstance *model) {
    void *raw = data;
    ModelVmdHeader *header = raw;
    u32 count = header->point_count;
    u8 *entries = data + sizeof(ModelVmdHeader);

    model->vmd_data = entries;
    model->vmd_count = count;

    return entries + count * sizeof(sceVu0FVECTOR);
}

u8 *Model_LoadHmdFile(char *filename, u8 *buf, ModelInstance *model) {
    if (System_GuardCheckStubA(filename, buf) != 0) {
        printf("%s\n", filename);
        printf("Cannot Read HMD File\n");
        model->hmd_data = NULL;

        return buf;
    }

    return Model_ParseHmd(buf, model);
}

u8 *Model_ParseHmd(u8 *data, ModelInstance *model) {
    ModelHmdHeader *hmd;
    ModelHmdCursor end;
    ModelHmdCursor entries;
    ModelHmdGroup *group;
    u32 i;
    s32 j;

    end.bytes = data;
    hmd = end.header;
    model->hmd_data = hmd;
    end.header++;
    hmd->groups = end.group;
    group = end.group;
    for (i = 0; i < hmd->group_count; i++) {
        entries.entry = group->entries;
        end.group++;
        for (j = 0; j < group->entry_count; j++) {
            uptr vertex_index = (uptr)entries.entry->target;

            entries.entry->target = COLLISION_VERTS[vertex_index];
            entries.entry++;
        }

        end.entry += group->entry_count;
        group = entries.group;
    }

    hmd = model->hmd_data;
    hmd->verts = end.vert;
    end.vert += hmd->vert_count;

    return end.bytes;
}

void Model_SyncTextureBank(ModelInstance *model) {
    /* Retail reserves this space even in the leaf function. */
    u8 unused[0x20];
    SprGifArea *area;
    s32 texture_delta;
    s32 palette_delta;
    s32 i;
    s32 part;
    s32 strips_left;
    AnimTrack *tracks;
    ModelPartDef *def;
    ModelStripHeader *strip;
    ModelStripCursor cursor;
    ModelStripCursor next;

    (void)unused;
    area = SPR_GIF_AREA;
    if (tex_slot_upper_bank != 0) {
        if (model->tex_bank_shifted == 0) {
            texture_delta = 0x100;
            model->tex_bank_shifted = 1;
            palette_delta = 0x20;
        } else {
            texture_delta = 0;
            palette_delta = 0;
        }
    } else if (model->tex_bank_shifted != 0) {
        texture_delta = -0x100;
        palette_delta = -0x20;
        model->tex_bank_shifted = 0;
    } else {
        texture_delta = 0;
        palette_delta = 0;
    }

    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            tracks = model->anim_bank->tracks[model->anim_bank->active_slot];
            if (tracks[i].part_index == 0xFFFF) {
                continue;
            }

            part = tracks[i].part_index;
        } else {
            part = i;
        }

        def = &model->part_defs[part];
        area->current_part = def;
        strips_left = def->strip_count;
        cursor.head = def->strips;
        do {
            strip = cursor.head;
            next.head = cursor.head + 1;
            strip->tex0.bits.tbp0 += texture_delta;
            strip->tex0.bits.cbp += palette_delta;
            strips_left--;
            cursor.vert = next.vert + strip->tri_count;
        } while (strips_left != 0);
    }
}
