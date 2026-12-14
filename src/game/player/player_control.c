#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/libdev.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/stdlib.h"

INCLUDE_ASM(func_00119FE0);

f32 Player_YawStepToward(f32 *from, f32 *to, f32 angle, f32 max_step) {
    f32 diff;
    f32 abs_diff;
    f32 step;

    diff = Vec_AngleXZ(from, to) - angle;
    abs_diff = (diff > 0.0f) ? diff : -diff;
    if (abs_diff < max_step) {
        step = diff;
    } else if (abs_diff < PI) {
        step = (diff < -0.0f) ? -max_step : max_step;
    } else if (diff < -0.0f) {
        abs_diff = diff + TWO_PI;
        step = (abs_diff < max_step) ? abs_diff : max_step;
    } else {
        abs_diff = TWO_PI - diff;
        step = (abs_diff < max_step) ? -abs_diff : -max_step;
    }

    return step;
}

f32 Player_PitchStepToward(f32 *from, f32 *to, f32 angle, f32 max_step) {
    f32 diff;
    f32 abs_diff;
    f32 step;

    diff = Vec_AnglePitch(from, to) - angle;
    abs_diff = (diff > 0.0f) ? diff : -diff;
    if (abs_diff < max_step) {
        step = diff;
    } else if (abs_diff < PI) {
        step = (diff < -0.0f) ? -max_step : max_step;
    } else if (diff < -0.0f) {
        abs_diff = diff + TWO_PI;
        step = (abs_diff < max_step) ? abs_diff : max_step;
    } else {
        abs_diff = TWO_PI - diff;
        step = (abs_diff < max_step) ? -abs_diff : -max_step;
    }

    return step;
}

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
