/*
 * func_00116450 (0x116450): first full draft, 529 off on an opcode-aligned diff
 * (1,010 instructions, as retail). Not part of the build (docs/NEAR_MISSES.md says how
 * to try it). Needs func_00116450.headers.diff applied.
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/math.h"
#include "game/ui.h"

void func_00103160(void);
u8 *func_00119318(u8 *arena);
void func_00119670(ModelInstance *slot, ActorInfo *spawn);
extern ActorData *D_0035B8D4;
extern f32 D_00358CCC;

u8 *func_00116450(s32 stage_id, StageFile *file) {
    volatile u8 reserved[0x80]; /* never used; retail's frame has room for it */
    StageFog *fog;
    StageControl *control;
    ModelInstance *slot;
    ModelInstance *linked;
    ModelInstance *other;
    ActorInfo *spawn;
    s32 *sound;
    u8 *arena;
    u8 *data;
    u8 *next;
    u8 *parsed;
    s32 i;
    s32 j;
    s32 k;
    u16 slot_count;
    s32 prop_count;
    s32 item_count;
    s32 actor_count;

    (void)reserved;
    fog = &file->control.fog;
    CdArchive_WaitAll();
    CdArchive_ReadEntry(stage_id + 0x76C, file, 0, 0);
    control = &file->control;
    spawn = control->model_spawns;
    GsState_SetFogColor(0, 0, 0);
    i = 0;
    func_00103160();
    arena = (u8 *)file + file->arena_offset;
    memory_arena->stage_header = control;
    memory_arena->tail_base = func_00119318(memory_arena->tail_base);
    slot_count = file->control.slot_count;
    prop_count = control->prop_count;
    data = control->model_data;
    item_count = control->item_count;
    actor_count = control->active_slots;
    slot = memory_arena->model_slots;
    for (; i < slot_count; i++, slot++, spawn++) {
        if (spawn->item_id == 0) {
            continue;
        }
        if (slot->model_id == 0) {
            next = Model_ParseOmd(data, slot, 0);
            slot->model_id = spawn->item_id;
            if (fog->pad_5C[5] == 0) {
                if (*(u32 *)&spawn->default_flags2 & 0x40) {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0xC0000);
                }
            } else if (*(u32 *)&spawn->default_flags2 & 0x40) {
                core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x380000);
            } else {
                core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x180000);
            }
            for (j = i + 1; j < slot_count; j++) {
                other = &memory_arena->model_slots[j];
                if (control->model_spawns[j].item_id == spawn->item_id) {
                    next = Model_ParseOmd(data, other, 0);
                    other->model_id = spawn->item_id;
                }
            }
            if (*(u64 *)&spawn->default_flags2 & 0x30) {
                arena = func_001139C8(arena, slot);
                for (j = i + 1; j < slot_count; j++) {
                    if (control->model_spawns[j].item_id == spawn->item_id) {
                        memory_arena->model_slots[j].alt_packet_end = slot->alt_packet_end;
                    }
                }
            }
            data = func_00103EC8(next, slot);
            for (j = i + 1; j < slot_count; j++) {
                if (control->model_spawns[j].item_id == spawn->item_id) {
                    memory_arena->model_slots[j].hmd_data = slot->hmd_data;
                }
            }
            if (((s8 *)fog)[0xA6] != 0) {
                next = Model_ParseTp2(data, &memory_arena->linked_slots[i], 0);
                slot->model_id = spawn->item_id;
                for (j = i + 1; j < slot_count; j++) {
                    if (control->model_spawns[j].item_id == spawn->item_id) {
                        next = Model_ParseTp2(data, &memory_arena->linked_slots[j], 0);
                    }
                }
                data = next;
            }
        }
        func_00119670(slot, spawn);
        for (k = 0; k < slot->part_count; k++) {
            ModelXform_BuildPartMatrix(slot, &slot->bones[k], slot->bones[k].mat);
            Matrix_Multiply(slot->bones[k].mat, slot->world_mat, slot->bones[k].mat);
        }
        if (((s8 *)fog)[0xA6] != 0) {
            linked = slot->linked_model;
            ModelXform_BuildWorldMatrixScaled(linked, slot->pos, slot->rot, slot->scale);
            for (k = 0; k < linked->part_count; k++) {
                ModelXform_BuildPartMatrix(linked, &linked->bones[k], linked->bones[k].mat);
                Matrix_Multiply(linked->bones[k].mat, linked->world_mat, linked->bones[k].mat);
            }
        }
    }

    slot = memory_arena->prop_slots;
    spawn = control->prop_spawns;
    sound = control->sound_data;
    for (i = 0; i < prop_count; i++, slot++, spawn++) {
        if (spawn->item_id == 0) {
            continue;
        }
        if (slot->model_id == 0) {
            next = Model_ParseOmd(data, slot, 0);
            slot->model_id = spawn->item_id;
            for (j = i + 1; j < prop_count; j++) {
                other = &memory_arena->prop_slots[j];
                if (control->prop_spawns[j].item_id == spawn->item_id) {
                    next = Model_ParseOmd(data, other, 0);
                    other->model_id = spawn->item_id;
                }
            }
            if (fog->pad_5C[5] == 0) {
                if (*(u32 *)&spawn->default_flags2 & 0x40) {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x80000);
                }
            }
            data = func_00103EC8(next, slot);
            for (j = i + 1; j < prop_count; j++) {
                if (control->prop_spawns[j].item_id == spawn->item_id) {
                    memory_arena->prop_slots[j].hmd_data = slot->hmd_data;
                }
            }
        }
        func_00119670(slot, spawn);
        for (k = 0; k < slot->part_count; k++) {
            ModelXform_BuildPartMatrix(slot, &slot->bones[k], slot->bones[k].mat);
            Matrix_Multiply(slot->bones[k].mat, slot->world_mat, slot->bones[k].mat);
        }
    }

    slot = memory_arena->item_slots;
    spawn = control->item_spawns;
    for (i = 0; i < item_count; i++, slot++, spawn++) {
        if (spawn->item_id == 0) {
            continue;
        }
        if (slot->model_id == 0) {
            next = Model_ParseOmd(data, slot, 0);
            slot->model_id = spawn->item_id;
            for (j = i + 1; j < item_count; j++) {
                other = &memory_arena->item_slots[j];
                if (control->item_spawns[j].item_id == spawn->item_id) {
                    next = Model_ParseOmd(data, other, 0);
                    other->model_id = spawn->item_id;
                }
            }
            data = next;
            if (fog->pad_5C[5] == 0) {
                if (*(u32 *)&spawn->default_flags2 & 0x40) {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x80000);
                }
            }
        }
        func_00119670(slot, spawn);
        for (k = 0; k < slot->part_count; k++) {
            ModelXform_BuildPartMatrix(slot, &slot->bones[k], slot->bones[k].mat);
            Matrix_Multiply(slot->bones[k].mat, slot->world_mat, slot->bones[k].mat);
        }
    }

    spawn = control->actor_spawns;
    slot = memory_arena->actor_slots;
    for (i = 0; i < actor_count; i++, slot++, spawn++) {
        if (spawn->item_id == 0) {
            continue;
        }
        if (slot->model_id == 0) {
            if (*(s32 *)(data + 8) != -1) {
                parsed = Model_ParseOp2(data, slot);
                slot->model_id = spawn->item_id;
                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        parsed = Model_ParseOp2(data, other);
                        other->model_id = spawn->item_id;
                    }
                }
                next = Model_ParseOmdKeepPartDefs(parsed, slot, 1);
                if (fog->pad_5C[5] == 0) {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x380000);
                }
                for (j = i + 1; j < actor_count; j++) {
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        next = Model_ParseOmdKeepPartDefs(parsed, &memory_arena->actor_slots[j], 1);
                    }
                }
                data = ModelAnim_BindPack(next, slot, 1);
                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        data = ModelAnim_BindPack(next, other, 0);
                        other->model_id = spawn->item_id;
                    }
                }
            } else {
                next = Model_ParseOmd(data, slot, 1);
                slot->model_id = spawn->item_id;
                slot->render_flags |= 0x8000;
                if (fog->pad_5C[5] == 0) {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x380000);
                }
                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        next = Model_ParseOmd(data, other, 1);
                        other->render_flags |= 0x8000;
                        other->model_id = spawn->item_id;
                    }
                }
                parsed = next;
                if (*(u64 *)&spawn->default_flags2 & 0x30) {
                    arena = func_001139C8(arena, slot);
                    for (j = i + 1; j < actor_count; j++) {
                        if (control->actor_spawns[j].item_id == spawn->item_id) {
                            memory_arena->actor_slots[j].alt_packet_end = slot->alt_packet_end;
                        }
                    }
                }
                if (control->unk_126 != 0) {
                    next = Model_ParseTp2(next, slot, 1);
                    for (j = i + 1; j < actor_count; j++) {
                        if (control->actor_spawns[j].item_id == spawn->item_id) {
                            next = Model_ParseTp2(parsed, &memory_arena->actor_slots[j], 1);
                        }
                    }
                    parsed = next;
                }
                data = ModelAnim_BindPack(next, slot, 1);
                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        data = ModelAnim_BindPack(parsed, other, 0);
                        other->model_id = spawn->item_id;
                    }
                }
            }
        }
        func_00119670(slot, spawn);
        for (k = 0; k < slot->part_count; k++) {
            ModelXform_BuildPartMatrix(slot, &slot->bones[k], slot->bones[k].mat);
        }
        if (slot->render_flags & 1) {
            for (k = 0; k < slot->part_count; k++) {
                Bone_TransformChildren(&slot->bones[k]);
            }
        }
        for (k = 0; k < slot->part_count; k++) {
            Matrix_Multiply(slot->bones[k].mat, slot->world_mat, slot->bones[k].mat);
        }
        slot->data = &D_0035B8D4[spawn->data_index];
        if (slot->data->unk_1E8 < D_00358CCC) {
            slot->flags |= 0x80;
        }
        slot->engage_range = spawn->engage_range;
        Vector_Copy(&slot->unk_120, spawn->home_pos);
        slot->radius = spawn->radius_scale * slot->scale[0];
        slot->height = spawn->height_scale * slot->scale[1];
    }

    memory_arena->script_code = (u32 *)data;
    memory_arena->tex_table = data + file->tex_table_offset;
    memory_arena->alt_tex_table = Texture_UploadTable(memory_arena->tex_table, 1);
    data = Texture_UploadTable(memory_arena->alt_tex_table, 0);
    if (control->fog.profile_display != 0) {
        tex_ops_a_store_vram_pair(0);
        memory_arena->vram_buf_b = data;
        data = Texture_UploadChunk(data, 0);
    }
    if (control->unk_121 != 0) {
        data = Model_ParseTp2(data, &D_002059F0, 0);
    }
    if (stage_id == 0x5A) {
        memory_arena->pad_28[1] = (u32)data;
    }
    for (i = 0; i < 8; i++) {
        sound[i] += (s32)file;
    }
    return arena;
}
