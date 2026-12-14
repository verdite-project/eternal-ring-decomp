#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "sdk/libgraph.h"

void func_00129900(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    sceVu0FVECTOR pos;
    sceVu0FVECTOR rot;
    sceVu0FVECTOR scale;
    ModelInstance *model;
    Bone *bone;
    s32 i;
    s32 count;

    sceGsSyncPath(0, 0);
    model = &stage_model_slots[1];
    ModelXform_BuildInstanceMatrix(model);
    for (i = 0; i < model->part_count; i++) {
        ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
        Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
    }

    LightMatrix_BuildScaled(model, light_mat, color_mat);
    sceGsSyncPath(0, 0);
    ModelPacket_BindAltBoneMatrices(model);
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
    game_loop_a_send_vif1_light_packet(
            model->alt_packet_end, &world_view_matrix, light_mat, color_mat);
    sceGsSyncPath(0, 0);
    if (stage_world_flags[0x11CA] == 1) {
        GsState_SetAlpha(2, 0, 0, 1, 0, 1);
        model = stage_actor_model_slots;
        Vector_Copy(scale, model->scale);
        Vector_Copy(pos, game_camera.pos);
        Vector_Copy(rot, game_camera.rot);
        pos[1] = 0.0f;
        scale[1] = 0.0f;
        rot[0] = 0.0f;
        ModelAnim_StepActiveClip(model);
        stage_hook_vars[0]++;
        if (stage_hook_vars[0] >= 0x33) {
            stage_hook_floats[0] += 0.001f;
            stage_hook_floats[1] += 3.6f;
        }

        pos[0] = game_camera.pos[0] - stage_hook_floats[1];
        scale[0] = scale[2] = stage_hook_floats[0] + 1.0f;
        ModelXform_BuildWorldMatrixScaled(model, pos, rot, scale);
        count = model->part_count;
        for (i = 0, bone = model->bones; i < count; i++, bone++) {
            ModelXform_BuildPartMatrix(model, bone, bone->mat);
        }

        for (i = 0, bone = model->bones; i < count; i++, bone++) {
            Bone_TransformChildren(bone);
        }

        for (i = 0, bone = model->bones; i < count; i++, bone++) {
            Matrix_Multiply(bone->mat, model->world_mat, bone->mat);
        }

        light_mat[3][3] = 1.0f;
        light_mat[3][2] = 1.0f;
        light_mat[3][1] = 1.0f;
        light_mat[3][0] = 1.0f;
        light_mat[2][3] = 1.0f;
        light_mat[2][2] = 1.0f;
        light_mat[2][1] = 1.0f;
        light_mat[2][0] = 1.0f;
        light_mat[1][3] = 1.0f;
        light_mat[1][2] = 1.0f;
        light_mat[1][1] = 1.0f;
        light_mat[1][0] = 1.0f;
        light_mat[0][3] = 1.0f;
        light_mat[0][2] = 1.0f;
        light_mat[0][1] = 1.0f;
        light_mat[0][0] = 1.0f;
        color_mat[3][3] = 1.0f;
        color_mat[3][2] = 1.0f;
        color_mat[3][1] = 1.0f;
        color_mat[3][0] = 1.0f;
        color_mat[2][3] = 1.0f;
        color_mat[2][2] = 1.0f;
        color_mat[2][1] = 1.0f;
        color_mat[2][0] = 1.0f;
        color_mat[1][3] = 1.0f;
        color_mat[1][2] = 1.0f;
        color_mat[1][1] = 1.0f;
        color_mat[1][0] = 1.0f;
        color_mat[0][3] = 1.0f;
        color_mat[0][2] = 1.0f;
        color_mat[0][1] = 1.0f;
        color_mat[0][0] = 1.0f;
        ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
        sceGsSyncPath(0, 0);
    }
}

void func_00129C70(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    ModelInstance *model;
    s32 i;

    if (stage_hook_vars[0] == 1) {
        stage_hook_vars[1]++;
        if (stage_hook_vars[1] >= 0x3F8 && stage_hook_vars[1] < 0x418) {
            if (stage_hook_vars[1] == 0x3F8) {
                game_work_state.fade_mode = 4;
                game_work_state.fade_level = 0;
            }

            game_work_state.fade_level += 8;
        } else if (stage_hook_vars[1] >= 0x422 && stage_hook_vars[1] < 0x522) {
            if (stage_hook_vars[1] == 0x422) {
                game_work_state.fade_speed = 1;
                game_work_state.fade_mode = 5;
                game_work_state.fade_level = 0;
                item_act_c_upload_slot_icon();
            }
        }

        if (stage_hook_vars[1] == 0x522) {
            game_work_state.fade_mode = 0;
            game_work_state.fade_level = 0;
        }

        if (stage_hook_vars[1] >= 0x522 && stage_hook_vars[1] < 0x542) {
            stage_control->fog.fog_near += 8.8f;
            stage_control->fog.fog_far -= 2400.0f;
        }

        if (stage_hook_vars[1] == 0x542) {
            Vector_Copy(stage_control->fog.fog_vec, stage_loaded_fog_vec);
        }
    }

    if (D_002103B0.upload_active == 1) {
        model = &stage_actor_model_slots[9];
        model->scale[0] = model->scale[1] = model->scale[2] = 0.3f;
        ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
        for (i = 0; i < model->part_count; i++) {
            ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
            Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
        }

        LightMatrix_BuildScaled(model, light_mat, color_mat);
        sceGsSyncPath(0, 0);
        ModelPacket_BindBoneMatrices(model);
        GsState_SetAlpha(0, 1, 0, 1, 0x40, 1);
        GsState_SetTest(1, 2, 0, 1, 0, 0, 1, 3, 1);
        game_loop_a_send_vif1_light_packet(
                model->omd_packet_end, &world_view_matrix, light_mat, color_mat);
        sceGsSyncPath(0, 0);
    }
}
