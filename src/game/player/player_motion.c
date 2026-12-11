#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/player.h"
#include "game/sound.h"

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
                    game_work_state.unk_282 += over * over / 16;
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

INCLUDE_ASM(func_0011C858);
INCLUDE_ASM(func_0011CB58);
