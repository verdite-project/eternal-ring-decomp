#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/libdev.h"
#include "game/player.h"
#include "sdk/stdlib.h"

INCLUDE_ASM(func_00119FE0);
INCLUDE_ASM(func_0011B9D0);
INCLUDE_ASM(func_0011BAB0);
INCLUDE_ASM(func_0011BB90);

void Player_StepWalkCycle(void) {
    if (player_render_work.walk_phase == 39) {
        if (game_work_state.mode_flags & 0x800) {
            if (game_work_state.walk_exp_countdown == 0) {
                game_work_state.walk_exp_countdown = 4;
            } else if (--game_work_state.walk_exp_countdown == 0 &&
                       player_render_work.cam_path.active == 0) {
                Player_GainExp(1, 1);
            }
        }
    }

    if (player_render_work.cam_path.unk_03 == 1) {
        return;
    }

    if (player_render_work.unk_C4 & 7) {
        player_render_work.walk_phase = (player_render_work.walk_phase + 1) % 40;
    } else if (player_render_work.walk_phase != 0) {
        if (player_render_work.walk_phase >= 10) {
            player_render_work.walk_phase = (player_render_work.walk_phase + 1) % 40;
        } else {
            player_render_work.walk_phase--;
        }
    }

    if (game_work_state.walk_bob) {
        player_render_work.walk_bob_height =
                8.0f - (f32)abs(player_render_work.walk_phase % 40 - 20) * 8.0f / 20.0f;
    }
}
