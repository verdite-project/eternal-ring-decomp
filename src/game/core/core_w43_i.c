/* Player render work initialization. */
#include "common.h"
#include "core/core_w43_i.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/math.h"

void core_w43_i_init_player_render(void) {
    f32 zero_val = 0.0f;

    player_render_work.radius = 100.0f;
    player_render_work.height = 150.0f;
    player_render_work.eye_height_offset = zero_val;
    player_render_work.floor_height = zero_val;
    player_render_work.unk_170 = 0;
    player_render_work.unk_C3 = 0;
    player_render_work.platform_actor = NULL;
    player_render_work.unk_166 = 0;
    Memory_ZeroWords(&player_render_work.cam_path, 0x10);
    core_w43_i_reset_camera_vectors();
    sceVu0CopyMatrix(player_render_work.camera_matrix, identity_matrix);
    Vector_Copy(player_actor_data.pos, game_camera.pos);
    Vector_Copy(player_actor_data.rot, game_camera.rot);
    player_actor_data.radius = player_render_work.radius;
    player_actor_data.height = player_render_work.height;
    player_actor_slot.actor = &player_actor_data;
    player_actor_slot.health = game_work_state.max_hp;
    game_loop_c_set_render_masks();
}

void Ring_UpdateAccessoryFlags(void) {
    s32 i;

    game_work_state.mode_flags = 0;
    for (i = 5; i < 10; i++) {
        switch (game_work_state.equipped_rings[i]) {
        case 0x12:
            game_work_state.mode_flags |= 1;
            break;
        case 0x13:
            game_work_state.mode_flags |= 2;
            break;
        case 0x14:
            game_work_state.mode_flags |= 4;
            break;
        case 0x26:
            game_work_state.mode_flags |= 8;
            break;
        case 0x27:
            game_work_state.mode_flags |= 0x10;
            break;
        case 0x28:
            game_work_state.mode_flags |= 0x20;
            break;
        case 0x3A:
            game_work_state.mode_flags |= 0x40;
            break;
        case 0x3B:
            game_work_state.mode_flags |= 0x100;
            break;
        case 0x3C:
            game_work_state.mode_flags |= 0x200;
            break;
        case 0x4E:
            game_work_state.mode_flags |= 0x400;
            break;
        case 0x4F:
            game_work_state.mode_flags |= 0x800;
            break;
        case 0x50:
            game_work_state.mode_flags |= 0x1000;
            break;
        case 0x5A:
            game_work_state.mode_flags |= 0x2000;
            break;
        case 0x64:
            game_work_state.mode_flags |= 0x4000;
            break;
        }
    }
}

void core_w43_i_reset_camera_vectors(void) {
    sceVu0FVECTOR unit_pos;
    sceVu0FVECTOR zero_vec;

    memset(unit_pos, 0, sizeof(unit_pos));
    unit_pos[3] = 1.0f;
    memset(zero_vec, 0, sizeof(zero_vec));
    Vector_Copy(player_render_work.cam_vec_a, unit_pos);
    Vector_Copy(player_render_work.cam_vec_b, unit_pos);
    Vector_CopyQuadword(player_render_work.cam_vec_c, zero_vec);
    Vector_CopyQuadword(player_render_work.cam_vec_d, zero_vec);
    player_render_work.cam_dist = 200.0f;
    player_render_work.walk_bob_height = 0.0f;
    player_render_work.cam_path.active = 0;
    player_render_work.climb_frames = 0;
    player_render_work.fall_frames = 0;
    player_render_work.walk_phase = 0;
}
