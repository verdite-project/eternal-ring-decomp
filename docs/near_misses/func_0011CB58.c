/*
 * func_0011CB58 (0x11CB58): near 11.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
void func_0011CB58(void) {
    sceVu0FVECTOR eye_offset;
    sceVu0FVECTOR foot_offset;
    f32 speed;
    f32 pitch;

    memset(foot_offset, 0, sizeof(foot_offset));
    foot_offset[3] = 1.0f;
    game_work_state.cur_hp = 0;
    if (!(player_render_work.unk_C7 & 1)) {
        game_camera.pos[1] = player_render_work.eye_height_offset - player_render_work.height -
                             player_render_work.walk_bob_height;
        if (D_001F5910[current_stage_id].unk_00 != 0) {
            func_0011D9E0();
        } else {
            func_0011CF80();
        }
    }

    speed = (HALF_PI - game_camera.rot[0]) * 0.5f;
    if (speed > 0.0f) {
        if (0.04f < player_render_work.fog_scroll_delta[0]) {
            player_render_work.fog_scroll_delta[0] = 0.04f;
        }

        player_render_work.fog_scroll_delta[0] = player_render_work.fog_scroll_delta[0] + 0.002f;
    } else {
        if (player_render_work.fog_scroll_delta[0] < -0.04f) {
            player_render_work.fog_scroll_delta[0] = -0.04f;
        }

        player_render_work.fog_scroll_delta[0] = player_render_work.fog_scroll_delta[0] - 0.002f;
    }

    speed = player_render_work.fog_scroll_delta[0];
    game_camera.rot[0] += speed;
    player_render_work.height -= 0.1f;
    if (PI < game_camera.rot[0]) {
        game_camera.rot[0] -= TWO_PI;
    }

    if (game_camera.rot[0] < -PI) {
        game_camera.rot[0] += TWO_PI;
    }

    if (PI < game_camera.rot[1]) {
        game_camera.rot[1] -= TWO_PI;
    }

    if (game_camera.rot[1] < -PI) {
        game_camera.rot[1] += TWO_PI;
    }

    pitch = -game_camera.rot[0];
    sceVu0RotMatrixY(D_001FF180, identity_matrix, PI - game_camera.rot[1]);
    sceVu0RotMatrixX(D_001FF180, D_001FF180, pitch);
    sceVu0RotMatrixZ(D_001FF180, D_001FF180, game_camera.rot[2]);
    sceVu0InversMatrix(player_render_work.camera_matrix, D_001FF180);
    eye_offset[0] = -game_camera.pos[0];
    eye_offset[1] = -game_camera.pos[1];
    eye_offset[2] = -game_camera.pos[2];
    Vector_Copy(foot_offset, eye_offset);
    foot_offset[1] = -player_render_work.eye_height_offset;
    Vector_ApplyMatrix(eye_offset, D_001FF180, eye_offset);
    Vector_ApplyMatrix(foot_offset, D_001FF180, foot_offset);
    sceVu0TransMatrix(D_001FF240, D_001FF180, foot_offset);
    sceVu0TransMatrix(D_001FF180, D_001FF180, eye_offset);
    sceVu0MulMatrix(world_view_matrix, D_001FF100, D_001FF180);
    sceVu0MulMatrix(D_001FF240, D_001FF100, D_001FF240);
}
