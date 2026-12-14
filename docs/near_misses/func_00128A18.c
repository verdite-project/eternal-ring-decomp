/*
 * func_00128A18 (0x128A18): near 191 of 291.
 * Best attempt so far, kept for reference; not part of the build
 * (replaces the INCLUDE_ASM in map/stage_draw_hooks.c).
 */
void func_00128A18(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    s32 colors[4][4];
    s32 coords[4][4];
    f32 uv[4];
    ModelInstance *model;
    u64 tag;
    s32 wobble;
    s32 i;
    s32 j;

    sceGsSyncPath(0, 0);
    if (stage_world_flags[0x46] != 0) {
        GsState_SetAlpha(0, 2, 0, 1, 0, 1);
        GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        for (i = 0x16; i < 0x1A; i++) {
            model = &stage_model_slots[i];
            CALL_UNPROTOTYPED(s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(model, model->pos, model->rot, model->scale);
            for (j = 0; j < model->part_count; j++) {
                ModelXform_BuildPartMatrix(model, &model->bones[j], model->bones[j].mat);
                Matrix_Multiply(model->bones[j].mat, model->world_mat, model->bones[j].mat);
            }

            LightMatrix_BuildScaled(model, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            ModelPacket_BindBoneMatrices(model);
            game_loop_a_send_vif1_light_packet(model->omd_packet_end, &world_view_matrix, light_mat, color_mat);
        }

        sceGsSyncPath(0, 0);
    }

    if (stage_world_flags[0x49] == 1) {
        wobble = sin_cos_table[(game_frame_counter & 0x7F) * 32] * 8.0f;
        GsState_SetAlpha(1, 0, 2, 0, 0x40, 1);
        GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
        sceGsSyncPath(0, 0);
        uv[0] = 0.0f;
        uv[1] = uv[0];
        uv[2] = 0.625f;
        uv[3] = 0.875f;
        colors[0][0] = colors[0][1] = colors[0][2] = 0x80;
        colors[0][3] = 0x80;
        colors[1][0] = colors[1][1] = colors[1][2] = 0x80;
        colors[1][3] = 0x80;
        colors[2][0] = colors[2][1] = colors[2][2] = 0x80;
        colors[2][3] = 0x80;
        colors[3][0] = colors[3][1] = colors[3][2] = 0x80;
        colors[3][3] = 0x80;
        tag = 0x8007F40628028000;
        if (context1_buffer_half != 0) {
            tag = 0x8007F406280288C0;
        }

        coords[0][0] = (wobble + 0x6B8) << 4;
        coords[0][1] = 0x7900;
        coords[0][2] = 0xFFFFFF;
        coords[0][3] = 0;
        coords[1][0] = (wobble + 0x948) << 4;
        coords[1][1] = 0x7900;
        coords[1][2] = 0xFFFFFF;
        coords[1][3] = 0;
        coords[2][0] = (0x6B8 - wobble) << 4;
        coords[2][1] = 0x8700;
        coords[2][2] = 0xFFFFFF;
        coords[2][3] = 0;
        coords[3][0] = (0x948 - wobble) << 4;
        coords[3][1] = 0x8700;
        coords[3][2] = 0xFFFFFF;
        coords[3][3] = 0;
        func_00108B40(colors, coords, tag, uv, 0x302A4000);
        sceGsSyncPath(0, 0);
        wobble = sin_cos_table[(game_frame_counter & 0x3F) * 64] * 4.0f;
        coords[0][0] = (wobble + 0x6BC) << 4;
        coords[1][0] = (wobble + 0x944) << 4;
        coords[2][0] = (0x6BC - wobble) << 4;
        coords[3][0] = (0x944 - wobble) << 4;
        func_00108B40(colors, coords, tag, uv, 0x302A4000);
        sceGsSyncPath(0, 0);
        wobble = sin_cos_table[(game_frame_counter & 0x3F) * 64] * -6.0f;
        coords[0][0] = (wobble + 0x6BA) << 4;
        coords[1][0] = (wobble + 0x946) << 4;
        coords[2][0] = (0x6BA - wobble) << 4;
        coords[3][0] = (0x946 - wobble) << 4;
        func_00108B40(colors, coords, tag, uv, 0x302A4000);
        sceGsSyncPath(0, 0);
    }
}

