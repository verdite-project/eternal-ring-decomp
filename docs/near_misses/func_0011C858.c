/*
 * func_0011C858 (0x11C858): near 68.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
/* Scratch declarations: see func_0011C858.md and func_0011C858.headers.diff. */
extern u8 *D_0035B8CC;
extern ModelInstance D_00204360;
void func_00120EF0(ModelInstance *model, s32 mode);

void func_0011C858(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX view_mat;
    sceVu0FMATRIX color_mat;
    ModelInstance *weapon;
    u16 part_count;
    s32 pass;
    s32 i;
    s32 n;
    u32 frame;
    f32 *trail;
    PlayerRenderWork *work;

    weapon = &D_00204360;
    part_count = weapon->part_count;
    pass = (game_work_state.mode_flags & 1) ? 3 : 0;
    do {
        ModelAnim_StepActiveClip(weapon);
        ModelXform_BuildInstanceMatrix(weapon);
        for (i = 0; i < part_count; i++) {
            ModelXform_BuildPartMatrix(weapon, &weapon->bones[i], weapon->bones[i].mat);
        }
        for (i = 0; i < part_count; i++) {
            Bone_TransformChildren(&weapon->bones[i]);
        }
        for (i = 0; i < part_count; i++) {
            Matrix_Multiply(&weapon->bones[i], weapon->world_mat, &weapon->bones[i]);
        }
        LightMatrix_BuildScaled(weapon, light_mat, color_mat);
        CALL_UNPROTOTYPED(s32, ModelPacket_BindBoneMatrices, (ModelInstance *))(weapon);
        frame = weapon->anim_bank->frame_timer;
        func_00113ED8(weapon, player_render_work.model_data[3], (f32 *)(D_0035B8CC + frame * 32), 0);
        func_00113ED8(weapon, player_render_work.model_data[3], (f32 *)(D_0035B8CC + frame * 32 + 0x10), 1);
        if (pass == 0) {
            sceVu0CopyMatrix(view_mat, world_view_matrix);
            view_mat[3][2] += 2000000.0f;
            sceGsSyncPath(0, 0);
            game_loop_a_send_vif1_light_packet(weapon->omd_packet_end, (sceVu0FMATRIX *)view_mat, light_mat, color_mat);
            if ((game_work_state.mode_flags & 4) && *(s16 *)(player_render_work.model_data + 4) < (s32)frame &&
                (s32)frame < *(s16 *)(player_render_work.model_data + 6)) {
                trail = (f32 *)(frame * 32 + (u32)D_0035B8CC);
                effect_particle_extra.unk_00 = trail[0];
                effect_particle_extra.unk_04 = trail[1];
                effect_particle_extra.unk_08 = trail[2];
                effect_particle_extra.unk_0C = trail[4];
                effect_particle_extra.unk_10 = trail[5];
                effect_particle_extra.color[0] = trail[6];
                effect_w29_b_spawn_spell(9, game_camera.pos, game_camera.rot, (s32)&game_work_state.player_attack, 0x100);
            }
        }
        if (tex_ops_c_is_anim_finished(weapon)) {
            player_render_work.unk_C1--;
            work = &player_render_work;
            for (i = 31; i >= 0; i--) {
                work->swing_hit_bits[i] = 0;
            }
        }
        if (*(s16 *)(player_render_work.model_data + 4) < (s32)frame &&
            (s32)frame < *(s16 *)(player_render_work.model_data + 6)) {
            func_00120EF0(weapon, 3);
        }
    } while (--pass != -1);
}
