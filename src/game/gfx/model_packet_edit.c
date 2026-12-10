#include "common.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/string.h"

void ModelPacket_SetColor(ModelInstance *model, u8 *packet, Vec4 *color) {
    ModelPacketCursor p;
    ModelVertex *vert;
    s32 i;
    s32 strips;
    s32 n;

    p.byte = packet;
    for (i = 0; i < model->mesh_count; i++) {
        p.byte += 0x30;
        strips = model->omd_slots[i].strip_count;
        do {
            n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
            p.head++;
            vert = p.vert;
            n--;
            while (n != -1) {
                Vector_Copy(vert->color, color);
                vert++;
                n--;
            }

            strips--;
            p.vert = vert;
            p.byte += 0x10;
        } while (strips != 0);
    }
}

void ModelPacket_SetMeshColor(ModelInstance *model, u8 *packet, s32 mesh, Vec4 *color) {
    ModelPacketCursor p;
    ModelVertex *vert;
    s32 i;
    s32 strips;
    s32 n;

    p.byte = packet;
    for (i = 0; i < model->mesh_count; i++) {
        p.byte += 0x30;
        if (i == mesh) {
            strips = model->omd_slots[i].strip_count;
            do {
                n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                p.head++;
                vert = p.vert;
                n--;
                while (n != -1) {
                    Vector_Copy(vert->color, color);
                    vert++;
                    n--;
                }

                strips--;
                p.vert = vert;
                p.byte += 0x10;
            } while (strips != 0);
        } else {
            strips = model->omd_slots[i].strip_count;
            do {
                strips--;
                n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
                p.head++;
                p.vert += n;
                p.byte += 0x10;
            } while (strips != 0);
        }
    }
}

void ModelPacket_MirrorAxes(ModelInstance *model, u8 *packet, Vec4 *axis) {
    sceVu0FVECTOR flip;
    sceVu0FVECTOR offset;
    ModelPacketCursor p;
    s32 i;
    s32 strips;
    s32 n;

    memset(flip, 0, sizeof(flip));
    flip[3] = 1.0f;
    Vector_Subtract(flip, flip, axis);
    Vector_Add(flip, flip, flip);
    p.byte = packet;
    for (i = 0; i < model->mesh_count; i++) {
        p.byte += 0x30;
        strips = model->omd_slots[i].strip_count;
        do {
            n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
            p.head++;
            n--;
            while (n != -1) {
                Vector_MultiplyComponents(offset, p.vert->pos, flip);
                Vector_Add(p.vert->pos, p.vert->pos, offset);
                p.vert++;
                n--;
            }

            strips--;
            p.byte += 0x10;
        } while (strips != 0);
    }
}

void func_00115AC8(ModelInstance *model, u8 *packet) {
    ModelPacketCursor p;
    ModelVertex *vert;
    s32 i;
    s32 strips;
    s32 n;
    f32 s;

    p.byte = packet;
    for (i = 0; i < model->mesh_count; i++) {
        p.byte += 0x30;
        strips = model->omd_slots[i].strip_count;
        do {
            n = ((s32)(p.head->dma_tag & 0xEFFFFFFF) - 5) / 4;
            p.head++;
            vert = p.vert;
            n--;
            while (n != -1) {
                s = vert->unk_20[0];
                vert->unk_20[0] = vert->unk_20[1];
                vert->unk_20[1] = s;
                vert++;
                n--;
            }

            strips--;
            p.vert = vert;
            p.byte += 0x10;
        } while (strips != 0);
    }
}

void func_00115B78(ModelInstance *model) {
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    s32 groups;
    s32 n;

    hmd = model->hmd_data;
    groups = hmd->group_count;
    p.group = hmd->groups;
    groups--;
    while (groups != -1) {
        entry = p.group->entries;
        n = p.group->entry_count;
        n--;
        while (n != -1) {
            if (entry->color[0] == 0xFF) {
                entry->color[0] = 0;
                entry->color[1] = 0xFF;
                entry->color[2] = 0;
            } else if (entry->color[1] == 0xFF) {
                entry->color[0] = 0xFF;
                entry->color[1] = 0;
                entry->color[2] = 0;
            }

            n--;
            entry++;
        }

        p.entry = entry;
        groups--;
    }
}

void func_00115C08(ModelInstance *model) {
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    s32 groups;
    s32 n;

    hmd = model->hmd_data;
    groups = hmd->group_count;
    p.group = hmd->groups;
    groups--;
    while (groups != -1) {
        entry = p.group->entries;
        n = p.group->entry_count;
        n--;
        while (n != -1) {
            entry->color[0] = 0xFF;
            entry->color[1] = 0;
            entry->color[2] = 0;
            n--;
            entry++;
        }

        p.entry = entry;
        groups--;
    }
}

void func_00115C78(ModelInstance *model) {
    ModelHmdHeader *hmd;
    ModelHmdCursor p;
    ModelHmdEntry *entry;
    s32 groups;
    s32 n;

    hmd = model->hmd_data;
    groups = hmd->group_count;
    p.group = hmd->groups;
    groups--;
    while (groups != -1) {
        entry = p.group->entries;
        n = p.group->entry_count;
        n--;
        while (n != -1) {
            entry->color[0] = 0;
            entry->color[1] = 0xFF;
            entry->color[2] = 0;
            n--;
            entry++;
        }

        p.entry = entry;
        groups--;
    }
}
