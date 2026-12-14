/*
 * func_00117630 (0x117630): draft, 148 off on an opcode-aligned diff (598 instructions,
 * as retail). Not part of the build (docs/NEAR_MISSES.md says how to try it).
 * The local declarations and the two byte reads through the fog pointer stand in for names
 * the headers do not have yet (see func_00117630.md).
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/map.h"

void func_00104D48(ModelInstance *model, s32 mode);
void func_00106A38(ModelInstance *model, s32 mode, u64 tex0);
void func_0010AAA0(ModelInstance *model, s32 mode);
s32 tex_ops_b_check_depth_cull(ModelInstance *model);
extern ModelInstance *D_00202F60[];
extern ActorCtrl *D_00203F60[];
extern s32 D_0035B8C4;
extern s32 D_0035B8C8;

void func_00117630(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    ModelInstance *actors[0x100];
    StageFog *fog;
    s32 prop_count;
    s32 actor_count;
    s32 item_count;
    u16 slot_count;
    u8 cull;
    s8 layer;
    ModelInstance *model;
    ModelInstance *next;
    ItemDrop *drop;
    Bone *bone;
    s32 n;
    s32 k;
    s32 i;
    s32 j;
    s32 count;
    u16 parts;
    u16 flags;
    f32 dist;

    func_00110588();
    fog = &stage_control->fog;
    cull = fog->pad_5C[4];
    slot_count = stage_control->slot_count;
    actor_count = stage_control->active_slots;
    prop_count = stage_control->prop_count;
    item_count = stage_control->item_count;
    dist = (f32)((u8 *)fog)[0xA2] * 300.0f;
    D_0035B838 = dist;
    D_0035B83C = dist * dist;
    Vector_Copy(&D_001FF330, stage_control->fog.fog_vec);
    D_0035B8C4 = 0;
    layer = game_work_state.alt_tex_table_active;
    sceGsSyncPath(0, 0);

    model = stage_model_slots;
    for (n = slot_count; n != 0; n--) {
        next = model + 1;
        flags = model->flags;
        if (!(flags & 1)) {
        if (!(flags & 0x20) && !(model->flags2 & 0x40) &&
                (*(u16 *)model->info->pad_34 & 1) == layer && (cull == 0 || ModelCull_Test(model) == 0)) {
            D_0035B8C4++;
            D_00202F60[D_0035B8C4 - 1] = model;
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            parts = model->part_count;
            for (i = 0; i < parts; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }
            LightMatrix_BuildScaled(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
        }
        model = next;
    }

    model = stage_prop_model_slots;
    for (n = prop_count; n != 0; n--) {
        next = model + 1;
        if (!(model->flags & 1) && !(model->flags2 & 0x40) && (*(u16 *)model->info->pad_34 & 1) == layer &&
                (cull == 0 || ModelCull_TestWide(model) == 0)) {
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            parts = model->part_count;
            for (i = 0; i < parts; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }
            LightMatrix_BuildScaled(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
        model = next;
    }

    model = stage_item_model_slots;
    for (n = item_count; n != 0; n--) {
        next = model + 1;
        if (!(model->flags & 1) && !(model->flags2 & 0x40) && (*(u16 *)model->info->pad_34 & 1) == layer &&
                (model->info->pad_3D == 0 || (game_work_state.mode_flags & 0x1000)) &&
                (cull == 0 || ModelCull_Test(model) == 0)) {
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }
            LightMatrix_BuildScaled(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
        model = next;
    }

    drop = item_drops;
    for (j = 0; j < 0x80; j++, drop++) {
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

    if (fog->profile_display != 0) {
        sceGsSyncPath(0, 0);
        tex_ops_a_load_vram_half(2);
    }

    count = 0;
    model = stage_actor_model_slots;
    for (n = actor_count; n != 0; n--, model++) {
        if (model->flags & 1) {
            continue;
        }
        if (model->flags & 0x20) {
            continue;
        }
        if (model->flags2 & 0x40) {
            continue;
        }
        if (model->ctrl->flags & 4) {
            continue;
        }
        if ((*(u16 *)model->info->pad_34 & 1) == layer && !(model->flags & 4)) {
            actors[count++] = model;
        }
    }

    D_0035B8C8 = 0;
    for (i = 0; i < count; i++) {
        model = actors[i];
        if (!(model->render_flags & 0x4000) && ModelCull_TestSmall(model) == 0) {
            D_0035B8C8++;
            D_00203F60[D_0035B8C8 - 1] = model->ctrl;
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            parts = model->part_count;
            for (bone = model->bones, n = parts; n != 0; n--, bone++) {
                ModelXform_BuildPartMatrix(model, bone, bone->mat);
            }
            for (bone = model->bones, n = parts; n != 0; n--, bone++) {
                Bone_TransformChildren(bone);
            }
            for (bone = model->bones, n = parts; n != 0; n--, bone++) {
                Matrix_Multiply(bone->mat, model->world_mat, bone->mat);
            }
            LightMatrix_Build(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    if (fog->profile_display != 0) {
        tex_ops_a_load_vram_half(3);
    }

    for (i = 0; i < count; i++) {
        model = actors[i];
        if ((model->render_flags & 0x4000) && ModelCull_TestSmall(model) == 0) {
            D_0035B8C8++;
            D_00203F60[D_0035B8C8 - 1] = model->ctrl;
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            parts = model->part_count;
            for (bone = model->bones, n = parts; n != 0; n--, bone++) {
                ModelXform_BuildPartMatrix(model, bone, bone->mat);
            }
            for (bone = model->bones, n = parts; n != 0; n--, bone++) {
                Bone_TransformChildren(bone);
            }
            for (bone = model->bones, n = parts; n != 0; n--, bone++) {
                Matrix_Multiply(bone->mat, model->world_mat, bone->mat);
            }
            if (tex_ops_b_check_depth_cull(model) != 0) {
                if (model->flags2 & 0x20) {
                    func_00106A38(model, 1, 0x80076A85E1322400);
                } else {
                    func_00104D48(model, 1);
                }
            } else {
                LightMatrix_Build(model, light_mat, color_mat);
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    if (((u8 *)fog)[0xA1] != 0) {
        sceGsSyncPath(0, 0);
        func_0010AAA0(&D_002059F0, 1);
    }
}
