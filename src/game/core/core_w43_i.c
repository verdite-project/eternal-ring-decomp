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
    player_render_work.death_frames = 0;
    player_render_work.platform_active = 0;
    player_render_work.platform_actor = NULL;
    player_render_work.stage_floor_index = 0;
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

    game_work_state.accessory_flags = 0;
    for (i = 5; i < 10; i++) {
        switch (game_work_state.equipped_rings[i]) {
        case 0x12:
            game_work_state.accessory_flags |= ACCESSORY_ANIMATED_SWORD;
            break;
        case 0x13:
            game_work_state.accessory_flags |= ACCESSORY_POWER_OF_BRANCH;
            break;
        case 0x14:
            game_work_state.accessory_flags |= ACCESSORY_BURN_EDGE;
            break;
        case 0x26:
            game_work_state.accessory_flags |= ACCESSORY_FORTUNE;
            break;
        case 0x27:
            game_work_state.accessory_flags |= ACCESSORY_ENLIGHTENMENT;
            break;
        case 0x28:
            game_work_state.accessory_flags |= ACCESSORY_SACRIFICE;
            break;
        case 0x3A:
            game_work_state.accessory_flags |= ACCESSORY_POWER_OF_SEEK;
            break;
        case 0x3B:
            game_work_state.accessory_flags |= ACCESSORY_CLARITY;
            break;
        case 0x3C:
            game_work_state.accessory_flags |= ACCESSORY_POWER_OF_TIME;
            break;
        case 0x4E:
            game_work_state.accessory_flags |= ACCESSORY_RING_OF_INSIGHT;
            break;
        case 0x4F:
            game_work_state.accessory_flags |= ACCESSORY_POWER_OF_GROWTH;
            break;
        case 0x50:
            game_work_state.accessory_flags |= ACCESSORY_TRUE_SIGHT;
            break;
        case 0x5A:
            game_work_state.accessory_flags |= ACCESSORY_CREATE_LIFE;
            break;
        case 0x64:
            game_work_state.accessory_flags |= ACCESSORY_DARK_PACT;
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
