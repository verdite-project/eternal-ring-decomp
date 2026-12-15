/* The stage main loop's load, start and model draw pass. */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "game/script.h"
#include "game/ui.h"
#include "sdk/libgraph.h"

/* The translucent setting equals the opaque setting on actors, but retail still tests the flag. */
#define SET_STAGE_PACKET_PRIM(model, spawn, opaque, translucent)                            \
    {                                                                                       \
        ModelInstance *target = (model);                                                    \
        if (((spawn)->flags.word & 0x40) >> 6) {                                            \
            core_w29_a_set_packet_prim_bits(target, target->omd_packet_end, (translucent)); \
        } else {                                                                            \
            core_w29_a_set_packet_prim_bits(target, target->omd_packet_end, (opaque));      \
        }                                                                                   \
    }

u8 *Stage_LoadFile(s32 stage_id, StageFile *file) {
    u8 reserved[128]; /* Retail leaves this much of the stage load frame unused. */
    s32 i;
    u8 *arena;
    StageControl *control;
    StageSettings *settings;
    u16 prop_count;
    u16 item_count;
    u16 actor_count;
    u16 slot_count;
    ActorInfo *spawn;
    ModelInstance *slot;
    u8 *data;
    u8 *next;
    ModelInstance *linked;
    ModelInstance *other;
    s32 j;
    StageFileCursor cursor;
    ModelOmdCursor model;
    s32 black;

    (void)reserved;
    settings = &file->control.settings;
    CdArchive_WaitAll();
    CdArchive_ReadEntry(stage_id + 0x76C, file, 0, 0);
    control = &file->control;
    cursor.control = control;
    data = cursor.bytes;
    spawn = control->model_spawns;
    black = GsState_FogChannelInline(0.0f);
    GsState_SetFogColor(black, black, black);
    CdArchive_RunLoadingScreen();
    cursor.file = file;
    arena = cursor.bytes + file->arena_offset;
    memory_arena->stage_header = control;
    memory_arena->tail_base = Stage_AllocateModelSlots(memory_arena->tail_base);
    data += sizeof(StageControl);
    slot_count = control->slot_count;
    prop_count = control->prop_count;
    item_count = control->item_count;
    actor_count = control->active_slots;
    slot = memory_arena->model_slots;
    for (i = 0; i < slot_count; i++, slot++, spawn++) {
        if (spawn->item_id == 0) {
            continue;
        }

        if (slot->model_id == 0) {
            next = Model_ParseOmd(data, slot, 0);
            slot->model_id = spawn->item_id;
            if (settings->unk_61 == 0) {
                SET_STAGE_PACKET_PRIM(slot, spawn, 0xC0000, 0x280000);
            } else {
                SET_STAGE_PACKET_PRIM(slot, spawn, 0x180000, 0x380000);
            }

            for (j = i + 1; j < slot_count; j++) {
                other = &memory_arena->model_slots[j];
                if (control->model_spawns[j].item_id == spawn->item_id) {
                    next = Model_ParseOmd(data, other, 0);
                    other->model_id = spawn->item_id;
                }
            }

            if (spawn->flags.bits & 0x30) {
                arena = Model_CopyDrawPacket(arena, slot);
                for (j = i + 1; j < slot_count; j++) {
                    other = &memory_arena->model_slots[j];
                    if (control->model_spawns[j].item_id == spawn->item_id) {
                        other->alt_packet_end = slot->alt_packet_end;
                    }
                }
            }

            next = Model_ParseHmd(next, slot);
            for (j = i + 1; j < slot_count; j++) {
                other = &memory_arena->model_slots[j];
                if (control->model_spawns[j].item_id == spawn->item_id) {
                    other->hmd_data = slot->hmd_data;
                }
            }

            data = next;
            if (settings->shadows_enabled != 0) {
                next = Model_ParseTp2(data, &memory_arena->linked_slots[i], 0);
                slot->model_id = spawn->item_id;
                for (j = i + 1; j < slot_count; j++) {
                    other = &memory_arena->linked_slots[j];
                    if (control->model_spawns[j].item_id == spawn->item_id) {
                        next = Model_ParseTp2(data, other, 0);
                    }
                }

                data = next;
            }
        }

        Stage_InitModelFromSpawn(slot, spawn);
        for (j = 0; j < slot->part_count; j++) {
            ModelXform_BuildPartMatrix(slot, &slot->bones[j], slot->bones[j].mat);
            Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
        }

        if (settings->shadows_enabled != 0) {
            linked = slot->linked_model;
            /* Retail assumes an integer return before the part count test. */
            CALL_UNPROTOTYPED(
                    s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                    linked, slot->pos, slot->rot, slot->scale);
            for (j = 0; j < linked->part_count; j++) {
                ModelXform_BuildPartMatrix(linked, &linked->bones[j], linked->bones[j].mat);
                Matrix_Multiply(linked->bones[j].mat, linked->world_mat, linked->bones[j].mat);
            }
        }
    }

    slot = memory_arena->prop_slots;
    spawn = control->prop_spawns;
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

            if (settings->unk_61 == 0) {
                SET_STAGE_PACKET_PRIM(slot, spawn, 0x80000, 0x280000);
            }

            next = Model_ParseHmd(next, slot);
            for (j = i + 1; j < prop_count; j++) {
                other = &memory_arena->prop_slots[j];
                if (control->prop_spawns[j].item_id == spawn->item_id) {
                    other->hmd_data = slot->hmd_data;
                }
            }

            data = next;
        }

        Stage_InitModelFromSpawn(slot, spawn);
        for (j = 0; j < slot->part_count; j++) {
            ModelXform_BuildPartMatrix(slot, &slot->bones[j], slot->bones[j].mat);
            Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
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
            if (settings->unk_61 == 0) {
                SET_STAGE_PACKET_PRIM(slot, spawn, 0x80000, 0x280000);
            }
        }

        Stage_InitModelFromSpawn(slot, spawn);
        for (j = 0; j < slot->part_count; j++) {
            ModelXform_BuildPartMatrix(slot, &slot->bones[j], slot->bones[j].mat);
            Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
        }
    }

    spawn = control->actor_spawns;
    slot = memory_arena->actor_slots;
    for (i = 0; i < actor_count; i++, slot++, spawn++) {
        if (spawn->item_id == 0) {
            continue;
        }

        if (slot->model_id == 0) {
            model.byte = data;
            if (model.header->unk_08 != 0xFFFFFFFFU) {
                next = Model_ParseOp2(data, slot);
                slot->model_id = spawn->item_id;
                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        next = Model_ParseOp2(data, other);
                        other->model_id = spawn->item_id;
                    }
                }

                data = next;
                next = Model_ParseOmdKeepPartDefs(data, slot, 1);
                if (settings->unk_61 == 0) {
                    SET_STAGE_PACKET_PRIM(slot, spawn, 0x280000, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x380000);
                }

                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        next = Model_ParseOmdKeepPartDefs(data, other, 1);
                    }
                }

                data = next;
                next = ModelAnim_BindPack(data, slot, 1);
                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        next = ModelAnim_BindPack(data, other, 0);
                        other->model_id = spawn->item_id;
                    }
                }
            } else {
                next = Model_ParseOmd(data, slot, 1);
                slot->model_id = spawn->item_id;
                slot->render_flags |= 0x8000;
                if (settings->unk_61 == 0) {
                    SET_STAGE_PACKET_PRIM(slot, spawn, 0x280000, 0x280000);
                } else {
                    core_w29_a_set_packet_prim_bits(slot, slot->omd_packet_end, 0x380000);
                }

                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        next = Model_ParseOmd(data, other, 1);
                        other->model_id = spawn->item_id;
                        other->render_flags |= 0x8000;
                    }
                }

                data = next;
                if (spawn->flags.bits & 0x30) {
                    arena = Model_CopyDrawPacket(arena, slot);
                    for (j = i + 1; j < actor_count; j++) {
                        other = &memory_arena->actor_slots[j];
                        if (control->actor_spawns[j].item_id == spawn->item_id) {
                            other->alt_packet_end = slot->alt_packet_end;
                        }
                    }
                }

                if (control->settings.shadows_enabled != 0) {
                    next = Model_ParseTp2(data, slot, 1);
                    for (j = i + 1; j < actor_count; j++) {
                        other = &memory_arena->actor_slots[j];
                        if (control->actor_spawns[j].item_id == spawn->item_id) {
                            next = Model_ParseTp2(data, other, 1);
                        }
                    }

                    data = next;
                }

                next = ModelAnim_BindPack(data, slot, 1);
                for (j = i + 1; j < actor_count; j++) {
                    other = &memory_arena->actor_slots[j];
                    if (control->actor_spawns[j].item_id == spawn->item_id) {
                        next = ModelAnim_BindPack(data, other, 0);
                        other->model_id = spawn->item_id;
                    }
                }
            }

            data = next;
        }

        Stage_InitModelFromSpawn(slot, spawn);
        for (j = 0; j < slot->part_count; j++) {
            /* Retail assumes an integer return before the part count test. */
            CALL_UNPROTOTYPED(s32, ModelXform_BuildPartMatrix, (void *, Bone *, sceVu0FMATRIX))(
                    slot, &slot->bones[j], slot->bones[j].mat);
        }

        if (slot->render_flags & 0x1) {
            for (j = 0; j < slot->part_count; j++) {
                Bone_TransformChildren(&slot->bones[j]);
            }
        }

        for (j = 0; j < slot->part_count; j++) {
            Matrix_Multiply(slot->bones[j].mat, slot->world_mat, slot->bones[j].mat);
        }

        slot->data = &actor_data_table[spawn->data_index];
        if (slot->data->shadow_scale < 0.1f) {
            slot->flags |= 0x80;
        }

        slot->engage_range = spawn->far_threshold;
        Vector_Copy(&slot->limits, &spawn->limits);
        slot->radius = spawn->base_radius * slot->scale[0];
        slot->height = spawn->base_height * slot->scale[1];
    }

    cursor.bytes = data;
    memory_arena->script_code = cursor.script;
    data += file->tex_table_offset;
    memory_arena->tex_table = data;
    data = Texture_UploadTable(data, 1);
    memory_arena->alt_tex_table = data;
    data = Texture_UploadTable(data, 0);
    if (control->settings.profile_display != 0) {
        /* Retail assumes an integer return when reloading the arena pointer. */
        CALL_UNPROTOTYPED(s32, tex_ops_a_store_vram_pair, (s32))(0);
        memory_arena->vram_buf_b = data;
        data = Texture_UploadChunk(data, 0);
    }

    if (settings->unk_A1 != 0) {
        data = Model_ParseTp2(data, &D_002059F0, 0);
    }

    if (stage_id == 0x5A) {
        memory_arena->icon_tex_buf = data;
    }

    for (i = 0; i < 8; i++) {
        control->sound_data[i] += (uptr)file;
    }

    return arena;
}

void Stage_BeginPlay(s32 stage_id) {
    ModelInstance *slot;
    ModelInstance *linked;
    StagePlacement *entry;
    u16 count;
    s32 n;
    s32 i;
    f32 eye;

    (void)stage_id;
    memory_arena->tail_base = Stage_LoadLightAndFog(memory_arena->tail_base);
    stage_control = memory_arena->stage_header;
    stage_model_slots = memory_arena->model_slots;
    stage_prop_model_slots = memory_arena->prop_slots;
    stage_actor_model_slots = memory_arena->actor_slots;
    stage_item_model_slots = memory_arena->item_slots;
    stage_linked_model_slots = memory_arena->linked_slots;
    stage_actor_linked_slots = memory_arena->actor_linked_slots;
    Script_InitVms(memory_arena->script_code);
    Vector_Copy(game_camera.pos, save_camera_anchor.vec0);
    Vector_Copy(game_camera.rot, save_camera_anchor.vec1);
    eye = game_camera.pos[1] + player_render_work.height;
    player_render_work.eye_height_offset = eye;
    player_render_work.floor_height = eye;
    count = stage_control->slot_count;
    slot = stage_model_slots;
    if (count != 0) {
        n = count;
        linked = stage_linked_model_slots;
        do {
            slot->linked_model = linked;
            n--;
            linked++;
            slot++;
        } while (n != 0);
    }

    count = stage_control->prop_count;
    slot = stage_prop_model_slots;
    if (count != 0) {
        n = count;
        do {
            if (slot->info->placement_index != 0) {
                entry = &stage_prop_placements[slot->info->placement_index];
                if (entry->active != 0) {
                    Vector_Copy(slot->pos, entry->pos);
                    Vector_Copy(slot->rot, entry->rot);
                } else {
                    entry->active = 1;
                }
            }

            n--;
            slot++;
        } while (n != 0);
    }

    count = stage_control->active_slots;
    slot = stage_actor_model_slots;
    if (count != 0) {
        i = 0;
        n = count;
        do {
            slot->linked_model = &stage_actor_linked_slots[i];
            if (slot->info->placement_index != 0) {
                entry = &stage_actor_placements[slot->info->placement_index];
                if (entry->active != 0) {
                    Vector_Copy(slot->pos, entry->pos);
                    Vector_Copy(slot->rot, entry->rot);
                } else {
                    entry->active = 1;
                }
            }

            i++;
            n--;
            slot++;
        } while (n != 0);
    }
}

void Stage_DrawOpaqueModels(s32 stage_id) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    ModelInstance *actors[256];
    StageSettings *settings;
    u16 prop_count;
    u16 actor_count;
    u16 item_count;
    u16 slot_count;
    u8 cull;
    s8 layer;
    ModelInstance *model;
    ItemDrop *drop;
    Bone *bone;
    s32 k;
    s32 i;
    s32 count;
    u16 parts;
    u16 flags;
    f32 dist;

    /* The main loop passes the stage number to both frame passes. */
    (void)stage_id;
    GsState_SetStageDefaults();
    settings = &stage_control->settings;
    cull = settings->cull_enabled;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;
    item_count = stage_control->item_count;
    dist = settings->cull_distance_steps * 300.0f;
    D_0035B838 = dist;
    D_0035B83C = dist * dist;
    Vector_Copy(&D_001FF330, stage_control->settings.fog_vec);
    stage_shadow_receiver_count = 0;
    layer = game_work_state.active_stage_layer;
    sceGsSyncPath(0, 0);
    model = stage_model_slots;
    for (k = 0; k < slot_count; k++, model++) {
        flags = model->flags;
        if (!(flags & 1)) {
            if (!(flags & 0x20) && !(model->flags2 & 0x40) &&
                    (model->info->stage_layer & 1) == layer &&
                    (cull == 0 || ModelCull_Test(model) == 0)) {
                /* Post-increment changes the order of the two stores. */
                stage_shadow_receiver_count++;
                stage_shadow_receivers[stage_shadow_receiver_count - 1] = model;
                ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
                parts = model->part_count;
                for (i = 0; i < parts; i++) {
                    ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                    Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
                }

                /* Retail assumes an integer return before testing the packet flags. */
                CALL_UNPROTOTYPED(s32, LightMatrix_BuildScaled,
                        (ModelInstance *, sceVu0FMATRIX, sceVu0FMATRIX))(
                        model, light_mat, color_mat);
                if (model->flags2 & 8) {
                    ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                            light_mat, color_mat, model->color, model->packet_vector, model);
                } else {
                    ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
                }
            }
        }
    }

    model = stage_prop_model_slots;
    for (k = 0; k < prop_count; k++, model++) {
        if (!(model->flags & 1) && !(model->flags2 & 0x40) &&
                (model->info->stage_layer & 1) == layer &&
                (cull == 0 || ModelCull_TestWide(model) == 0)) {
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            parts = model->part_count;
            for (i = 0; i < parts; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }

            /* Retail assumes an integer return before testing the packet flags. */
            CALL_UNPROTOTYPED(s32, LightMatrix_BuildScaled,
                    (ModelInstance *, sceVu0FMATRIX, sceVu0FMATRIX))(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                        light_mat, color_mat, model->color, model->packet_vector, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    model = stage_item_model_slots;
    for (k = 0; k < item_count; k++, model++) {
        if (!(model->flags & 1) && !(model->flags2 & 0x40) &&
                (model->info->stage_layer & 1) == layer &&
                (model->info->flags.fields.unk_05 == 0 ||
                        (game_work_state.accessory_flags & ACCESSORY_TRUE_SIGHT)) &&
                (cull == 0 || ModelCull_Test(model) == 0)) {
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }

            /* Retail assumes an integer return before testing the packet flags. */
            CALL_UNPROTOTYPED(s32, LightMatrix_BuildScaled,
                    (ModelInstance *, sceVu0FMATRIX, sceVu0FMATRIX))(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                        light_mat, color_mat, model->color, model->packet_vector, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    drop = item_drops;
    for (k = 0; k < 128; k++, drop++) {
        if (drop->active != 0) {
            model = drop->model;
            if (cull == 0 || ModelCull_Test(model) == 0) {
                ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
                for (i = 0; i < model->part_count; i++) {
                    ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                    Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
                }

                LightMatrix_BuildScaled(model, light_mat, color_mat);
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    if (settings->profile_display != 0) {
        sceGsSyncPath(0, 0);
        tex_ops_a_load_vram_half(2);
    }

    count = 0;
    model = stage_actor_model_slots;
    for (k = 0; k < actor_count; k++, model++) {
        if (model->flags & 1) {
            continue;
        }

        if (model->flags & 0x20) {
            continue;
        }

        if (model->flags2 & 0x40) {
            continue;
        }

        if (model->ctrl->motion.fields.flags & 4) {
            continue;
        }

        if ((model->info->stage_layer & 1) == layer && !(model->flags & 4)) {
            actors[count++] = model;
        }
    }

    actor_shadow_caster_count = 0;
    for (k = 0; k < count; k++) {
        model = actors[k];
        if (!(model->render_flags & 0x4000) && ModelCull_TestSmall(model) == 0) {
            /* Post-increment changes the order of the two stores. */
            actor_shadow_caster_count++;
            actor_shadow_casters[actor_shadow_caster_count - 1] = model->ctrl;
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            parts = model->part_count;
            for (bone = model->bones, i = 0; i < parts; i++, bone++) {
                ModelXform_BuildPartMatrix(model, bone, bone->mat);
            }

            for (bone = model->bones, i = 0; i < parts; i++, bone++) {
                Bone_TransformChildren(bone);
            }

            for (bone = model->bones, i = 0; i < parts; i++, bone++) {
                Matrix_Multiply(bone->mat, model->world_mat, bone->mat);
            }

            /* Retail assumes an integer return before testing the packet flags. */
            CALL_UNPROTOTYPED(s32, LightMatrix_Build,
                    (ModelInstance *, sceVu0FMATRIX, sceVu0FMATRIX))(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                        light_mat, color_mat, model->color, model->packet_vector, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    if (settings->profile_display != 0) {
        tex_ops_a_load_vram_half(3);
    }

    for (k = 0; k < count; k++) {
        model = actors[k];
        if ((model->render_flags & 0x4000) && ModelCull_TestSmall(model) == 0) {
            /* Post-increment changes the order of the two stores. */
            actor_shadow_caster_count++;
            actor_shadow_casters[actor_shadow_caster_count - 1] = model->ctrl;
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            parts = model->part_count;
            for (bone = model->bones, i = 0; i < parts; i++, bone++) {
                ModelXform_BuildPartMatrix(model, bone, bone->mat);
            }

            for (bone = model->bones, i = 0; i < parts; i++, bone++) {
                Bone_TransformChildren(bone);
            }

            for (bone = model->bones, i = 0; i < parts; i++, bone++) {
                Matrix_Multiply(bone->mat, model->world_mat, bone->mat);
            }

            if (tex_ops_b_check_depth_cull(model) != 0) {
                if (model->flags2 & 0x20) {
                    Model_DrawEnvironmentMappedStrips(model, 1, 0x80076A85E1322400);
                } else {
                    Model_DrawLitTexturedStrips(model, 1);
                }
            } else {
                LightMatrix_Build(model, light_mat, color_mat);
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    if (settings->unk_A1 != 0) {
        sceGsSyncPath(0, 0);
        Model_DrawSkyStrips(&D_002059F0, 1);
    }
}
