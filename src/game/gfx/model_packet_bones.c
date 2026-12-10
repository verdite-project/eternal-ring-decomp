#include "common.h"
#include "actor.h"
#include "game/gfx.h"
#include "game/math.h"

void ModelPacket_BindBoneMatrices(ModelInstance *model) {
    s32 i;
    s32 part;
    s32 count;
    u32 base;

    base = model->mesh_count * 0x60 + 0x10;
    base = (u32)model->omd_packet_end - base;
    count = model->part_count;
    if (model->render_flags & 1) {
        for (i = 0; i < count; i++) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
            if (model->bones[i].hidden) {
                ModelPacketMatrixSlot slot;

                slot.addr = model->omd_slots[part].offset + base;
                *slot.matrix = zero_matrix;
            } else {
                ModelPacketMatrixSlot slot;

                slot.addr = model->omd_slots[part].offset + base;
                *slot.matrix = model->bones[i].mat;
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            if (model->bones[i].hidden) {
                ModelPacketMatrixSlot slot;

                slot.addr = model->omd_slots[i].offset + base;
                *slot.matrix = zero_matrix;
            } else {
                ModelPacketMatrixSlot slot;

                slot.addr = model->omd_slots[i].offset + base;
                *slot.matrix = model->bones[i].mat;
            }
        }
    }
}

void ModelPacket_BindLinkedBoneMatrices(ModelInstance *model) {
    s32 i;
    s32 part;
    u32 base;
    ModelInstance *linked;
    ModelPacketMatrixSlot slot;

    linked = model->linked_model;
    base = linked->mesh_count * 0x60 + 0x10;
    base = (u32)linked->omd_packet_end - base;
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
            if (part == 0xFFFF) {
                continue;
            }
        } else {
            part = i;
        }

        slot.addr = linked->omd_slots[part].offset + base;
        *slot.matrix = model->bones[i].mat;
    }
}

void ModelPacket_BindSubBoneMatrices(ModelInstance *model) {
    s32 i;
    s32 part;
    u32 base;

    base = model->mesh_count * 0x60 + 0x10;
    base = (u32)model->sub_packet_end - base;
    for (i = 0; i < model->part_count; i++) {
        if (model->render_flags & 1) {
            if (model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index == 0xFFFF) {
                continue;
            }

            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
        } else {
            part = i;
        }

        if (model->bones[i].hidden) {
            ModelPacketMatrixSlot slot;

            slot.addr = model->sub_omd_slots[part].offset + base;
            *slot.matrix = zero_matrix;
        } else {
            ModelPacketMatrixSlot slot;

            slot.addr = model->sub_omd_slots[part].offset + base;
            *slot.matrix = model->bones[i].mat;
        }
    }
}

void ModelPacket_BindAltBoneMatrices(ModelInstance *model) {
    s32 i;
    s32 count;
    s32 part;
    u32 base;
    ModelPacketMatrixSlot slot;

    base = model->mesh_count * 0x60 + 0x10;
    base = (u32)model->alt_packet_end - base;
    count = model->part_count;
    for (i = 0; i < count; i++) {
        if (model->render_flags & 1) {
            part = model->anim_bank->tracks[model->anim_bank->active_slot][i].part_index;
            if (part == 0xFFFF) {
                continue;
            }
        } else {
            part = i;
        }

        slot.addr = model->omd_slots[part].offset + base;
        *slot.matrix = model->bones[i].mat;
    }
}
