#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "sdk/libgraph.h"

INCLUDE_ASM(func_00128A18);

void entity_act_b_nop_a(void) {}

/* The clear RGBAQ word of whole-number channels, each converted through float. */
#define CLEAR_RGBAQ_INT(c) \
    ((u64)(f32)(c)[0] | (u64)(f32)(c)[1] << 8 | (u64)(f32)(c)[2] << 16 | 0x80000000 | 0x100000000)

/* retail calls it with no prototype in scope (implicit int) */
extern s32 func_00104D48(ModelInstance *model, s32 mode);

/* Retail calls ModelXform_BuildWorldMatrixScaled and the second GsState_SetAlpha here with no
   prototype in scope (implicit int). Each model reads stage_model_slots into its own variable. */
void func_00128EB8(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    s32 rgb[4];
    Vec4 color1;
    Vec4 color2;
    Vec4 color3;
    Vec4 color4;
    Vec4 color5;
    ModelInstance *model;
    ModelInstance *slots1;
    ModelInstance *slots2;
    ModelInstance *slots3;
    ModelInstance *slots4;
    ModelInstance *slots5;
    s32 frame;
    s32 i;
    s32 j;

    if (stage_world_flags[0x5CA] != 1) {
        sceGsSyncPath(0, 0);
        GsState_SetAlpha(0, 2, 2, 1, 0x50, 1);
        GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        gs_vram_shift_down(0x1F40, 0x100, 0x100, 0x13, 8);
        if (stage_world_flags[0x5CB] == 1) {
            slots1 = stage_model_slots;
            model = &slots1[4];
            frame = (u8)game_frame_counter;
            color1.vec[0] = color1.vec[1] = color1.vec[2] = color1.vec[3] = 128.0f;
            if (frame > 0x80) {
                frame = 0x100 - frame;
            }

            if (frame > 0x78) {
                frame = 0x78;
            }

            color1.vec[1] = color1.vec[2] = 128.0f - (f32)frame;
            color1.vec[0] = 255.0f - (f32)frame * 2.0f;
            if (color1.vec[0] < 0.0f) {
                color1.vec[0] = 0.0f;
            }

            ModelPacket_SetColor(model, model->omd_packet_end, &color1);
            CALL_UNPROTOTYPED(
                    s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                    model, slots1[4].pos, slots1[4].rot, slots1[4].scale);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }

            LightMatrix_BuildScaled(model, light_mat, color_mat);
            ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            slots2 = stage_model_slots;
            model = &slots2[5];
            frame = (u8)game_frame_counter;
            color2.vec[0] = color2.vec[1] = color2.vec[2] = color2.vec[3] = 128.0f;
            if (frame > 0x80) {
                frame = 0x100 - frame;
            }

            if (frame < 8) {
                frame = 8;
            }

            color2.vec[1] = color2.vec[2] = (f32)frame;
            color2.vec[0] = (f32)frame * 2.0f;
            if (color2.vec[0] > 255.0f) {
                color2.vec[0] = 255.0f;
            }

            ModelPacket_SetColor(model, model->omd_packet_end, &color2);
            CALL_UNPROTOTYPED(
                    s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                    model, slots2[5].pos, slots2[5].rot, slots2[5].scale);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }

            LightMatrix_BuildScaled(model, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            slots3 = stage_model_slots;
            model = &slots3[6];
            frame = game_frame_counter & 0x7F;
            color3.vec[0] = color3.vec[1] = color3.vec[2] = color3.vec[3] = 128.0f;
            if (frame > 0x40) {
                frame = 0x80 - frame;
            }

            color3.vec[0] = (f32)frame * 4.0f;
            color3.vec[1] = color3.vec[2] = (f32)frame * 2.0f;
            if (color3.vec[0] > 255.0f) {
                color3.vec[0] = 255.0f;
            }

            ModelPacket_SetColor(model, model->omd_packet_end, &color3);
            CALL_UNPROTOTYPED(
                    s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                    model, slots3[6].pos, slots3[6].rot, slots3[6].scale);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }

            LightMatrix_BuildScaled(model, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
        }

        sceGsSyncPath(0, 0);
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(
                0, 2, 2, 1, 0x40, 1);
        GsState_SetTest(1, 2, 0xFF, 1, 0, 0, 1, 3, 1);
        slots4 = stage_model_slots;
        model = &slots4[3];
        color4.vec[0] = color4.vec[1] = color4.vec[2] = color4.vec[3] = 128.0f;
        ModelPacket_SetColor(model, model->omd_packet_end, &color4);
        CALL_UNPROTOTYPED(
                s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                model, slots4[3].pos, slots4[3].rot, slots4[3].scale);
        for (i = 0; i < model->part_count; i++) {
            ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
            Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
        }

        LightMatrix_BuildScaled(model, light_mat, color_mat);
        ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
        sceGsSyncPath(0, 0);
        slots5 = stage_model_slots;
        model = &slots5[1];
        frame = game_frame_counter & 0x7F;
        color5.vec[0] = color5.vec[1] = color5.vec[2] = color5.vec[3] = 128.0f;
        if (frame > 0x40) {
            frame = 0x80 - frame;
        }

        color5.vec[0] = (f32)frame * 4.0f;
        if (color5.vec[0] > 255.0f) {
            color5.vec[0] = 255.0f;
        }

        ModelPacket_SetColor(model, model->omd_packet_end, &color5);
        CALL_UNPROTOTYPED(
                s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                model, slots5[1].pos, slots5[1].rot, slots5[1].scale);
        for (i = 0; i < model->part_count; i++) {
            ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
            Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
        }

        LightMatrix_BuildScaled(model, light_mat, color_mat);
        ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
        rgb[0] = (u32)(sin_cos_table[(game_frame_counter & 0x1FF) * 8] * 16.0f + 16.0f);
        rgb[1] = (u32)(sin_cos_table[(game_frame_counter & 0xFF) * 16] * 16.0f + 16.0f);
        rgb[2] = (u32)(sin_cos_table[(game_frame_counter & 0x7F) * 32] * 16.0f + 16.0f);
        Vector_CopyQuadword(&stage_control->fog.red, rgb);
        game_dbuff_clear_rgbaq[0] = CLEAR_RGBAQ_INT(rgb);
        game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = CLEAR_RGBAQ_INT(rgb);
        game_dbuff_context2_clear_rgbaq[0] = CLEAR_RGBAQ_INT(rgb);
        game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = CLEAR_RGBAQ_INT(rgb);
        sceGsSyncPath(0, 0);
    }

    if (stage_world_flags[0x5C9] != 1) {
        model = &stage_actor_model_slots[2];
        model->bones[0x15].hidden = 0;
        for (j = 0; j < model->part_count; j++) {
            if (j != 0x15) {
                model->bones[j].hidden = 1;
            }
        }

        GsState_SetAlpha(1, 0, 2, 0, 0x40, 1);
        GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        func_00104D48(model, 1);
        for (j = 0; j < model->part_count; j++) {
            if (j != 0x15) {
                model->bones[j].hidden = 0;
            }
        }

        model->bones[0x15].hidden = 1;
    }

    if (stage_world_flags[0x5C8] != 1) {
        model = &stage_prop_model_slots[1];
        GsState_SetAlpha(0, 2, 0, 1, 0x80, 1);
        GsState_SetTest(1, 2, 0xFF, 1, 0, 0, 1, 3, 1);
        for (j = 0; j < 2; j++) {
            CALL_UNPROTOTYPED(
                    s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
                    model, model->pos, model->rot, model->scale);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }

            LightMatrix_BuildScaled(model, light_mat, color_mat);
            ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            model++;
            sceGsSyncPath(0, 0);
        }
    }
}

void entity_act_b_nop_b(void) {}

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
