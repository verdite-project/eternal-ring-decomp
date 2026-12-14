#include "common.h"
#include "include_asm.h"
#include "game_work.h"
#include "game/core.h"
#include "game/libdev.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/stdlib.h"
#include "sdk/string.h"
#include "sdk/libvu0.h"
#include "game/script.h"
#include "game/input.h"
#include "game/gfx.h"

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

void Player_StepFreeFlyCamera(void) {
    sceVu0FVECTOR move;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR push;
    sceVu0FVECTOR turn;
    sceVu0FMATRIX rot_y;
    u32 held;
    f32 yaw;
    f32 pitch;
    f32 dist;

    memset(offset, 0, sizeof(offset));
    offset[3] = 1.0f;
    held = pad_buttons_held;
    player_render_work.unk_C4 = 0;
    player_render_work.cam_vec_a[0] = 0.2f;
    player_render_work.cam_vec_a[2] = 0.2f;
    player_render_work.cam_vec_b[0] = 0.0006f;
    player_render_work.cam_vec_b[1] = 0.0008f;
    if (held & 0x200) {
        player_render_work.cam_vec_d[0]--;
        if (player_render_work.cam_vec_d[0] < -25) {
            player_render_work.cam_vec_d[0] = -25;
        }

        player_render_work.unk_C4 |= 8;
        turn[0] = -0.006f;
    }

    if (held & 0x100) {
        player_render_work.cam_vec_d[0]++;
        if (player_render_work.cam_vec_d[0] > 25) {
            player_render_work.cam_vec_d[0] = 25;
        }

        player_render_work.unk_C4 |= 8;
        turn[0] = 0.006f;
    }

    if (held & 0x20) {
        player_render_work.cam_vec_d[1]++;
        if (player_render_work.cam_vec_d[1] > 25) {
            player_render_work.cam_vec_d[1] = 25;
        }

        player_render_work.unk_C4 |= 4;
        turn[1] = 0.006f;
    }

    if (held & 0x80) {
        player_render_work.cam_vec_d[1]--;
        if (player_render_work.cam_vec_d[1] < -25) {
            player_render_work.cam_vec_d[1] = -25;
        }

        player_render_work.unk_C4 |= 4;
        turn[1] = -0.006f;
    }

    if (held & 0x800) {
        player_render_work.cam_vec_c[0]++;
        if (player_render_work.cam_vec_c[0] > 20) {
            player_render_work.cam_vec_c[0] = 20;
        }

        player_render_work.unk_C4 |= 1;
        push[0] = 1.5f;
    }

    if (held & 0x400) {
        player_render_work.cam_vec_c[0]--;
        if (player_render_work.cam_vec_c[0] < -20) {
            player_render_work.cam_vec_c[0] = -20;
        }

        player_render_work.unk_C4 |= 1;
        push[0] = -1.5f;
    }

    if (held & 0x10) {
        player_render_work.cam_vec_c[2]++;
        if (player_render_work.cam_vec_c[2] > 20) {
            player_render_work.cam_vec_c[2] = 20;
        }

        player_render_work.unk_C4 |= 2;
        push[2] = 1.5f;
    }

    if (held & 0x40) {
        player_render_work.cam_vec_c[2]--;
        if (player_render_work.cam_vec_c[2] < -20) {
            player_render_work.cam_vec_c[2] = -20;
        }

        player_render_work.unk_C4 |= 2;
        push[2] = -1.5f;
    }

    move[1] = 0.0f;
    move[3] = 1.0f;
    if (held & 0x1000) {
        move[1] = -5.0f;
    }

    if (held & 0x4000) {
        move[1] += 5.0f;
    }

    if (player_render_work.unk_C4 & 1) {
        if (player_render_work.unk_C4 & 2) {
            player_render_work.fly_velocity[0] =
                    (push[0] + player_render_work.cam_vec_a[0] *
                                       (f32)player_render_work.cam_vec_c[0]) *
                    0.70710677f;
            player_render_work.fly_velocity[2] =
                    (push[2] + player_render_work.cam_vec_a[2] *
                                       (f32)player_render_work.cam_vec_c[2]) *
                    0.70710677f;
            goto moved;
        }

        player_render_work.fly_velocity[0] =
                push[0] + player_render_work.cam_vec_a[0] * (f32)player_render_work.cam_vec_c[0];
    } else {
        if (player_render_work.cam_vec_c[0] > 0) {
            player_render_work.cam_vec_c[0]--;
        } else if (player_render_work.cam_vec_c[0] < 0) {
            player_render_work.cam_vec_c[0]++;
        }

        player_render_work.fly_velocity[0] =
                player_render_work.cam_vec_a[0] * (f32)player_render_work.cam_vec_c[0];
    }

    if (player_render_work.unk_C4 & 2) {
        player_render_work.fly_velocity[2] =
                push[2] + player_render_work.cam_vec_a[2] * (f32)player_render_work.cam_vec_c[2];
        if (player_render_work.unk_C4 & 0x20) {
            if (player_render_work.cam_vec_c[2] > 0) {
                player_render_work.cam_vec_c[2]--;
            } else if (player_render_work.cam_vec_c[2] < 0) {
                player_render_work.cam_vec_c[2]++;
            }
        }
    } else {
        if (player_render_work.cam_vec_c[2] > 0) {
            player_render_work.cam_vec_c[2]--;
        } else if (player_render_work.cam_vec_c[2] < 0) {
            player_render_work.cam_vec_c[2]++;
        }

        player_render_work.fly_velocity[2] =
                player_render_work.cam_vec_a[2] * (f32)player_render_work.cam_vec_c[2];
    }

moved:
    move[0] = player_render_work.fly_velocity[0];
    move[2] = player_render_work.fly_velocity[2];
    if (player_render_work.unk_C4 & 8) {
        player_render_work.fog_scroll_delta[0] =
                turn[0] + player_render_work.cam_vec_b[0] * (f32)player_render_work.cam_vec_d[0];
    } else {
        if (player_render_work.cam_vec_d[0] > 0) {
            player_render_work.cam_vec_d[0]--;
        } else if (player_render_work.cam_vec_d[0] < 0) {
            player_render_work.cam_vec_d[0]++;
        }

        player_render_work.fog_scroll_delta[0] =
                player_render_work.cam_vec_b[0] * (f32)player_render_work.cam_vec_d[0];
    }

    if (player_render_work.unk_C4 & 4) {
        player_render_work.fog_scroll_delta[1] =
                turn[1] + player_render_work.cam_vec_b[1] * (f32)player_render_work.cam_vec_d[1];
        if (player_render_work.unk_C4 & 0x40) {
            if (player_render_work.cam_vec_d[1] > 0) {
                player_render_work.cam_vec_d[1]--;
            } else if (player_render_work.cam_vec_d[1] < 0) {
                player_render_work.cam_vec_d[1]++;
            }
        }
    } else {
        if (player_render_work.cam_vec_d[1] > 0) {
            player_render_work.cam_vec_d[1]--;
        } else if (player_render_work.cam_vec_d[1] < 0) {
            player_render_work.cam_vec_d[1]++;
        }

        player_render_work.fog_scroll_delta[1] =
                player_render_work.cam_vec_b[1] * (f32)player_render_work.cam_vec_d[1];
    }

    if (D_001FFAA4[0] == 0) {
        game_camera.rot[0] += player_render_work.fog_scroll_delta[0];
        game_camera.rot[1] += player_render_work.fog_scroll_delta[1];
    }

    if (held & 0x2000) {
        Vector_Scale(move, move, 8.0f);
    }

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

    yaw = PI - game_camera.rot[1];
    pitch = -game_camera.rot[0];
    if (PI < yaw) {
        yaw -= TWO_PI;
    }

    if (yaw < -PI) {
        yaw += TWO_PI;
    }

    sceVu0RotMatrixY(rot_y, identity_matrix, -yaw);
    Vector_ApplyMatrix(offset, rot_y, move);
    if (player_render_work.cam_path.active != 0 && (player_render_work.cam_path.mode & 2)) {
        player_render_work.unk_C4 |= 0x22;
        Vector_Subtract(push, game_camera.pos, player_render_work.cam_path.target);
        push[1] = 0.0f;
        sceVu0Normalize(push, push);
        dist = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_path.target);
        if (dist < player_render_work.cam_path.speed) {
            Vector_Scale(push, push, dist);
        } else {
            Vector_Scale(push, push, player_render_work.cam_path.speed);
        }

        offset[0] -= push[0];
        offset[2] -= push[2];
    }

    player_render_work.eye_height_offset += offset[1];
    Vector_Add(game_camera.pos, game_camera.pos, offset);
    game_camera.pos[1] = player_render_work.eye_height_offset - player_render_work.height -
                         player_render_work.walk_bob_height;
    sceVu0RotMatrixY(D_001FF180, identity_matrix, yaw);
    sceVu0RotMatrixX(D_001FF180, D_001FF180, pitch);
    sceVu0RotMatrixZ(D_001FF180, D_001FF180, game_camera.rot[2]);
    sceVu0InversMatrix(player_render_work.camera_matrix, D_001FF180);
    move[0] = -game_camera.pos[0];
    move[1] = -game_camera.pos[1];
    move[2] = -game_camera.pos[2];
    Vector_ApplyMatrix(move, D_001FF180, move);
    sceVu0TransMatrix(D_001FF180, D_001FF180, move);
    sceVu0MulMatrix(world_view_matrix, D_001FF100, D_001FF180);
}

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
