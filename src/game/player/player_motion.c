#include "common.h"
#include "game_work.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/sound.h"
#include "sdk/libgraph.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"

void Player_FallToFloor(void) {
    f32 step;
    s32 over;

    player_render_work.falling = 1;
    if (player_render_work.eye_height_offset < player_render_work.floor_height) {
        step = (f32)(player_render_work.fall_frames * player_render_work.fall_frames);
        step *= 0.125f;
        if (step < 5.0f) {
            step = 5.0f;
        }

        if (60.0f < step) {
            step = 60.0f;
        }

        player_render_work.eye_height_offset += step;
        step = player_render_work.floor_height - player_render_work.eye_height_offset;
        if (step < 0.0002f) {
            if (player_render_work.fall_frames > 16) {
                if (player_render_work.fall_frames > 21) {
                    sound_ops_a_play_se_simple(0x15, 0x3C007F);
                } else {
                    sound_ops_a_play_se_simple(0x13, 0x3C007F);
                }
            }

            if (player_render_work.fall_frames >= 22) {
                player_render_work.eye_height_offset =
                        player_render_work.floor_height +
                        (player_render_work.fall_frames < 41 ? (f32)player_render_work.fall_frames
                                                             : 40.0f);
                over = player_render_work.fall_frames - 16;
                if (over > 0) {
                    game_work_state.fall_damage += over * over / 16;
                }
            } else {
                player_render_work.eye_height_offset = player_render_work.floor_height;
            }

            player_render_work.falling = 0;
            player_render_work.fall_frames = 0;
        }
    }

    player_render_work.fall_frames++;
}

void Player_ClimbToFloor(void) {
    f32 step;

    player_render_work.climbing = 1;
    if (player_render_work.eye_height_offset > player_render_work.floor_height) {
        step = (f32)(player_render_work.climb_frames * player_render_work.climb_frames);
        step *= 0.125f;
        step += 1.0f;
        if (step < 6.0f) {
            step = 6.0f;
        }

        if (32.0f < step) {
            step = 32.0f;
        }

        player_render_work.eye_height_offset -= step;
        step = player_render_work.eye_height_offset - player_render_work.floor_height;
        if (step < 0.0002f) {
            player_render_work.eye_height_offset = player_render_work.floor_height;
        }
    }

    player_render_work.climb_frames++;
}

void Player_StepWeaponModel(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX view_mat;
    sceVu0FMATRIX color_mat;
    ModelInstance *weapon;
    ParticleExtra *extra;
    u16 part_count;
    s32 pass;
    s32 i;
    s32 byte;
    s32 frame;
    WeaponTrailFrame *trail;
    WeaponTrailAddress cursor;

    weapon = &equipped_weapon_model;
    part_count = weapon->part_count;
    pass = (game_work_state.accessory_flags & ACCESSORY_ANIMATED_SWORD) ? 3 : 0;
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
            Matrix_Multiply(weapon->bones[i].mat, weapon->world_mat, weapon->bones[i].mat);
        }

        LightMatrix_BuildScaled(weapon, light_mat, color_mat);
        /* Retail called the matrix binder without a prototype here. */
        CALL_UNPROTOTYPED(s32, ModelPacket_BindBoneMatrices, (ModelInstance *))(weapon);
        frame = weapon->anim_bank->frame_timer;
        Model_FindMarkerPosition(weapon, player_render_work.model_data->bone_index,
                weapon_trail_frames[frame].points[0], 0);
        Model_FindMarkerPosition(weapon, player_render_work.model_data->bone_index,
                weapon_trail_frames[frame].points[1], 1);
        if (pass == 0) {
            sceVu0CopyMatrix(view_mat, world_view_matrix);
            view_mat[3][2] += 2000000.0f;
            sceGsSyncPath(0, 0);
            game_loop_a_send_vif1_light_packet(
                    weapon->omd_packet_end, &view_mat, light_mat, color_mat);
            if ((game_work_state.accessory_flags & ACCESSORY_BURN_EDGE) &&
                    player_render_work.model_data->hit_start < frame &&
                    frame < player_render_work.model_data->hit_end) {
                extra = &effect_particle_extra;
                /* Direct indexing adds the trail base before the frame displacement. */
                cursor.addr = frame * sizeof(WeaponTrailFrame) + (uptr)weapon_trail_frames;
                trail = cursor.ptr;
                extra->unk_00 = trail->points[0][0];
                extra->unk_04 = trail->points[0][1];
                extra->unk_08 = trail->points[0][2];
                extra->unk_0C = trail->points[1][0];
                extra->unk_10 = trail->points[1][1];
                extra->color[0] = trail->points[1][2];
                effect_w29_b_spawn_spell(
                        9, game_camera.pos, game_camera.rot, &game_work_state.player_attack, 0x100);
            }
        }

        if (ModelAnim_IsClipFinished(weapon)) {
            player_render_work.swings_left--;
            for (byte = 0; byte < 32; byte++) {
                player_render_work.swing_hit_bits[byte] = 0;
            }
        }

        if (player_render_work.model_data->hit_start < frame &&
                frame < player_render_work.model_data->hit_end) {
            Collision_CheckWeaponHits(weapon, 3);
        }
    } while (--pass != -1);
}

void Player_StepDeathCamera(void) {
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
        if (stage_params[current_stage_id].filter_collision_by_side != 0) {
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

        player_render_work.fog_scroll_delta[0] += 0.002f;
        speed = player_render_work.fog_scroll_delta[0];
    } else {
        if (player_render_work.fog_scroll_delta[0] < -0.04f) {
            player_render_work.fog_scroll_delta[0] = -0.04f;
        }

        player_render_work.fog_scroll_delta[0] -= 0.002f;
        speed = player_render_work.fog_scroll_delta[0];
    }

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
