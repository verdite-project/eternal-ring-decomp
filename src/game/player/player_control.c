#include "common.h"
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
#include "actor.h"
#include "game/ring.h"
#include "game/effect.h"
#include "game/ui.h"
#include "game/item.h"
#include "game/sound.h"

void Player_UpdateControls(void) {
    sceVu0FVECTOR move;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR push;
    sceVu0FVECTOR turn;
    sceVu0FMATRIX rot_y;
    sceVu0FVECTOR cast_pos;
    sceVu0FVECTOR cast_rot;
    u32 held;
    s32 forward_press;
    s32 back_press;
    s32 left_press;
    s32 turn_right;
    s32 turn_left;
    s32 look_up;
    s32 right_press;
    s32 look_down;
    f32 inv_scale;
    f32 step;
    f32 dist;
    f32 yaw;
    f32 pitch;
    s32 run;
    s32 count;
    s32 i;
    s32 ring_id;
    s32 accessory;
    RingDef *ring;
    SpellParams *def;
    s32 cost;
    u32 flags;
    s32 slot;

    memset(offset, 0, sizeof(offset));
    offset[3] = 1.0f;
    memset(push, 0, sizeof(push));
    push[3] = 1.0f;
    memset(turn, 0, sizeof(turn));
    turn[3] = 1.0f;
    player_render_work.unk_C4 = 0;
    player_render_work.cam_vec_a[0] = 0.2f;
    player_render_work.cam_vec_a[2] = 0.2f;
    player_render_work.cam_vec_b[0] = 0.0006f;
    player_render_work.cam_vec_b[1] = 0.0008f;
    Vector_Copy(player_actor_data.pos, game_camera.pos);
    Vector_Copy(player_actor_data.rot, game_camera.rot);
    player_actor_data.pos[1] = player_render_work.eye_height_offset;
    if (player_render_work.input_lock_frames != 0) {
        player_render_work.input_lock_frames--;
    }

    if (player_render_work.death_frames != 0) {
        Player_StepDeathCamera();

        return;
    }

    player_render_work.pressure_scale = player_pressure_scales[game_work_state.pressure_level];
    inv_scale = 1.0f / player_render_work.pressure_scale;
    if (player_render_work.pad_mode == PAD_MODE_PRESSURE) {
        switch (game_work_state.button_config) {
        case 0:
            forward_press = pad_report.pressure[2];
            back_press = pad_report.pressure[3];
            turn_right = pad_report.pressure[1];
            turn_left = pad_report.pressure[0];
            left_press = pad_report.pressure[8];
            look_up = pad_report.pressure[10];
            right_press = pad_report.pressure[9];
            look_down = pad_report.pressure[11];
            break;
        case 1:
            forward_press = pad_report.pressure[2];
            back_press = pad_report.pressure[3];
            turn_right = pad_report.pressure[1];
            turn_left = pad_report.pressure[0];
            left_press = pad_report.pressure[11];
            look_up = pad_report.pressure[8];
            right_press = pad_report.pressure[9];
            look_down = pad_report.pressure[10];
            break;
        case 2:
            forward_press = pad_report.pressure[2];
            back_press = pad_report.pressure[3];
            turn_right = pad_report.pressure[8];
            turn_left = pad_report.pressure[9];
            left_press = pad_report.pressure[1];
            look_up = pad_report.pressure[10];
            right_press = pad_report.pressure[0];
            look_down = pad_report.pressure[11];
            break;
        case 3:
            forward_press = pad_report.pressure[2];
            back_press = pad_report.pressure[3];
            turn_right = pad_report.pressure[11];
            turn_left = pad_report.pressure[9];
            left_press = pad_report.pressure[1];
            look_up = pad_report.pressure[8];
            right_press = pad_report.pressure[0];
            look_down = pad_report.pressure[10];
            break;
        }
    }

    held = pad_buttons_held;
    if (game_work_state.clock_pause_b == 0 && player_render_work.input_lock_frames == 0) {
        if (player_render_work.pad_mode != PAD_MODE_PRESSURE) {
            if (held & player_render_work.mask_190) {
                player_render_work.cam_vec_d[0]--;
                if (player_render_work.cam_vec_d[0] < -25) {
                    player_render_work.cam_vec_d[0] = -25;
                }

                player_render_work.unk_C4 |= 8;
                turn[0] = -0.006f;
            }

            if (held & player_render_work.mask_188) {
                player_render_work.cam_vec_d[0]++;
                if (player_render_work.cam_vec_d[0] > 25) {
                    player_render_work.cam_vec_d[0] = 25;
                }

                player_render_work.unk_C4 |= 8;
                turn[0] = 0.006f;
            }

            if (held & player_render_work.mask_180) {
                player_render_work.cam_vec_d[1]++;
                if (player_render_work.cam_vec_d[1] > 25) {
                    player_render_work.cam_vec_d[1] = 25;
                }

                player_render_work.unk_C4 |= 4;
                turn[1] = 0.006f;
            }

            if (held & player_render_work.mask_17C) {
                player_render_work.cam_vec_d[1]--;
                if (player_render_work.cam_vec_d[1] < -25) {
                    player_render_work.cam_vec_d[1] = -25;
                }

                player_render_work.unk_C4 |= 4;
                turn[1] = -0.006f;
            }

            if (held & player_render_work.mask_18C) {
                player_render_work.cam_vec_c[0]++;
                if (player_render_work.cam_vec_c[0] > 20) {
                    player_render_work.cam_vec_c[0] = 20;
                }

                player_render_work.unk_C4 |= 1;
                push[0] = 1.5f;
            }

            if (held & player_render_work.mask_184) {
                player_render_work.cam_vec_c[0]--;
                if (player_render_work.cam_vec_c[0] < -20) {
                    player_render_work.cam_vec_c[0] = -20;
                }

                player_render_work.unk_C4 |= 1;
                push[0] = -1.5f;
            }

            if (held & player_render_work.mask_174) {
                player_render_work.cam_vec_c[2]++;
                if (player_render_work.cam_vec_c[2] > 20) {
                    player_render_work.cam_vec_c[2] = 20;
                }

                player_render_work.unk_C4 |= 2;
                push[2] = 1.5f;
            }

            if (held & player_render_work.mask_178) {
                player_render_work.cam_vec_c[2]--;
                if (player_render_work.cam_vec_c[2] < -20) {
                    player_render_work.cam_vec_c[2] = -20;
                }

                player_render_work.unk_C4 |= 2;
                push[2] = -1.5f;
            }
        } else {
            turn[0] = 0.0f;
            turn[1] = 0.0f;
            if (held & player_render_work.mask_190) {
                player_render_work.cam_vec_d[0]--;
                if (player_render_work.cam_vec_d[0] < -25) {
                    player_render_work.cam_vec_d[0] = -25;
                }

                if (look_down >= 9) {
                    turn[0] = -look_down * 0.021f * inv_scale;
                    if (turn[0] < -0.021f) {
                        turn[0] = -0.021f;
                    }

                    player_render_work.unk_C4 |= 8;
                } else {
                    turn[0] = 0.0f;
                }
            }

            if (held & player_render_work.mask_188) {
                player_render_work.cam_vec_d[0]++;
                if (player_render_work.cam_vec_d[0] > 25) {
                    player_render_work.cam_vec_d[0] = 25;
                }

                if (look_up >= 9) {
                    turn[0] = look_up * 0.021f * inv_scale;
                    if (0.021f < turn[0]) {
                        turn[0] = 0.021f;
                    }

                    player_render_work.unk_C4 |= 8;
                } else {
                    turn[0] = 0.0f;
                }
            }

            if (held & player_render_work.mask_180) {
                player_render_work.cam_vec_d[1]++;
                if (player_render_work.cam_vec_d[1] > 25) {
                    player_render_work.cam_vec_d[1] = 25;
                }

                if (turn_left >= 9) {
                    turn[1] = turn_left * 0.026f * inv_scale;
                    if (0.026f < turn[1]) {
                        turn[1] = 0.026f;
                    }

                    player_render_work.unk_C4 |= 4;
                } else {
                    turn[1] = 0.0f;
                }
            }

            if (held & player_render_work.mask_17C) {
                if (turn_right >= 9) {
                    turn[1] = -turn_right * 0.026f * inv_scale;
                    if (turn[1] < -0.026f) {
                        turn[1] = -0.026f;
                    }

                    player_render_work.unk_C4 |= 4;
                } else {
                    turn[1] = 0.0f;
                }
            }

            push[0] = 0.0f;
            push[2] = 0.0f;
            if (held & player_render_work.mask_18C) {
                player_render_work.cam_vec_c[0]++;
                if (player_render_work.cam_vec_c[0] > 20) {
                    player_render_work.cam_vec_c[0] = 20;
                }

                if (right_press >= 9) {
                    push[0] = right_press * 5.5f * inv_scale;
                    if (5.5f < push[0]) {
                        push[0] = 5.5f;
                    }

                    player_render_work.unk_C4 |= 1;
                } else {
                    push[0] = 0.0f;
                }
            }

            if (held & player_render_work.mask_184) {
                player_render_work.cam_vec_c[0]--;
                if (player_render_work.cam_vec_c[0] < -20) {
                    player_render_work.cam_vec_c[0] = -20;
                }

                if (left_press >= 9) {
                    push[0] = -left_press * 5.5f * inv_scale;
                    if (push[0] < -5.5f) {
                        push[0] = -5.5f;
                    }

                    player_render_work.unk_C4 |= 1;
                } else {
                    push[0] = 0.0f;
                }
            }

            if (held & player_render_work.mask_174) {
                player_render_work.cam_vec_c[2]++;
                if (player_render_work.cam_vec_c[2] > 20) {
                    player_render_work.cam_vec_c[2] = 20;
                }

                if (forward_press >= 9) {
                    push[2] = forward_press * 5.5f * inv_scale;
                    if (5.5f < push[2]) {
                        push[2] = 5.5f;
                    }

                    player_render_work.unk_C4 |= 2;
                } else {
                    push[2] = 0.0f;
                }
            }

            if (held & player_render_work.mask_178) {
                player_render_work.cam_vec_c[2]--;
                if (player_render_work.cam_vec_c[2] < -20) {
                    player_render_work.cam_vec_c[2] = -20;
                }

                if (back_press >= 9) {
                    push[2] = -back_press * 5.5f * inv_scale;
                    if (push[2] < -5.5f) {
                        push[2] = -5.5f;
                    }

                    player_render_work.unk_C4 |= 2;
                } else {
                    push[2] = 0.0f;
                }
            }
        }
    }

    if (player_render_work.cam_path.active != 0) {
        if (player_render_work.cam_path.mode & 1) {
            step = Player_YawStepToward(game_camera.pos, player_render_work.cam_path.target,
                    game_camera.rot[1], player_render_work.cam_path.turn_speed);
            if (step < -0.0001f || 0.0001f < step) {
                player_render_work.unk_C4 |= 0x44;
            }

            turn[1] += step;
            step = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_path.target);
            if (step < -0.01f || 0.01f < step) {
                player_render_work.unk_C4 |= 0x22;
            }

            if (step < player_render_work.cam_path.speed) {
                push[2] += step;
            } else {
                push[2] += player_render_work.cam_path.speed;
            }
        }

        if (player_render_work.cam_path.look_active != 0) {
            step = Player_YawStepToward(game_camera.pos, player_render_work.cam_path.look_at,
                    game_camera.rot[1], player_render_work.cam_path.turn_speed);
            if (step < -0.0001f || 0.0001f < step) {
                player_render_work.unk_C4 |= 0x44;
            }

            turn[1] += step;
            step = Player_PitchStepToward(game_camera.pos, player_render_work.cam_path.look_at,
                    game_camera.rot[0], player_render_work.cam_path.turn_speed);
            turn[0] += step;
            if (step < -0.0001f || 0.0001f < step) {
                player_render_work.unk_C4 |= 0x88;
            }
        }
    }

    move[3] = 1.0f;
    move[1] = 0.0f;
    if (player_render_work.pad_mode != PAD_MODE_PRESSURE) {
        if (player_render_work.unk_C4 & 1) {
            if (player_render_work.unk_C4 & 2) {
                player_render_work.fly_velocity[0] =
                        (push[0] +
                                player_render_work.cam_vec_a[0] * player_render_work.cam_vec_c[0]) *
                        0.70710677f;
                player_render_work.fly_velocity[2] =
                        (push[2] +
                                player_render_work.cam_vec_a[2] * player_render_work.cam_vec_c[2]) *
                        0.70710677f;
                goto moved;
            }

            player_render_work.fly_velocity[0] =
                    push[0] + player_render_work.cam_vec_a[0] * player_render_work.cam_vec_c[0];
        } else {
            if (player_render_work.cam_vec_c[0] > 0) {
                player_render_work.cam_vec_c[0]--;
            } else if (player_render_work.cam_vec_c[0] < 0) {
                player_render_work.cam_vec_c[0]++;
            }

            player_render_work.fly_velocity[0] =
                    player_render_work.cam_vec_a[0] * player_render_work.cam_vec_c[0];
        }

        if (player_render_work.unk_C4 & 2) {
            player_render_work.fly_velocity[2] =
                    push[2] + player_render_work.cam_vec_a[2] * player_render_work.cam_vec_c[2];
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
                    player_render_work.cam_vec_a[2] * player_render_work.cam_vec_c[2];
        }
    } else {
        if (player_render_work.unk_C4 & 1) {
            if (player_render_work.unk_C4 & 2) {
                player_render_work.fly_velocity[0] = push[0] * 0.70710677f;
                player_render_work.fly_velocity[2] = push[2] * 0.70710677f;
                goto moved;
            }

            player_render_work.fly_velocity[0] = push[0];
        } else {
            if (player_render_work.cam_vec_c[0] > 0) {
                player_render_work.cam_vec_c[0]--;
            } else if (player_render_work.cam_vec_c[0] < 0) {
                player_render_work.cam_vec_c[0]++;
            }

            player_render_work.fly_velocity[0] = 0.0f;
        }

        if (player_render_work.unk_C4 & 2) {
            player_render_work.fly_velocity[2] = push[2];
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

            player_render_work.fly_velocity[2] = 0.0f;
        }
    }

moved:
    move[0] = player_render_work.fly_velocity[0];
    move[2] = player_render_work.fly_velocity[2];
    if (player_render_work.pad_mode != PAD_MODE_PRESSURE) {
        if (player_render_work.unk_C4 & 8) {
            player_render_work.fog_scroll_delta[0] =
                    turn[0] + player_render_work.cam_vec_b[0] * player_render_work.cam_vec_d[0];
            if (player_render_work.unk_C4 & 0x80) {
                if (player_render_work.cam_vec_d[0] > 0) {
                    player_render_work.cam_vec_d[0]--;
                } else if (player_render_work.cam_vec_d[0] < 0) {
                    player_render_work.cam_vec_d[0]++;
                }
            }
        } else {
            if (player_render_work.cam_vec_d[0] > 0) {
                player_render_work.cam_vec_d[0]--;
            } else if (player_render_work.cam_vec_d[0] < 0) {
                player_render_work.cam_vec_d[0]++;
            }

            player_render_work.fog_scroll_delta[0] =
                    player_render_work.cam_vec_b[0] * player_render_work.cam_vec_d[0];
        }

        if (player_render_work.unk_C4 & 4) {
            player_render_work.fog_scroll_delta[1] =
                    turn[1] + player_render_work.cam_vec_b[1] * player_render_work.cam_vec_d[1];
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
                    player_render_work.cam_vec_b[1] * player_render_work.cam_vec_d[1];
        }
    } else {
        if (player_render_work.unk_C4 & 8) {
            player_render_work.fog_scroll_delta[0] = turn[0];
            if (player_render_work.cam_vec_d[0] > 0) {
                player_render_work.cam_vec_d[0]--;
            } else if (player_render_work.cam_vec_d[0] < 0) {
                player_render_work.cam_vec_d[0]++;
            }
        } else {
            player_render_work.fog_scroll_delta[0] = 0.0f;
            if (player_render_work.cam_vec_d[0] > 0) {
                player_render_work.cam_vec_d[0]--;
            } else if (player_render_work.cam_vec_d[0] < 0) {
                player_render_work.cam_vec_d[0]++;
            }
        }

        if (player_render_work.unk_C4 & 4) {
            player_render_work.fog_scroll_delta[1] = turn[1];
            if (player_render_work.unk_C4 & 0x40) {
                if (player_render_work.cam_vec_d[1] > 0) {
                    player_render_work.cam_vec_d[1]--;
                } else if (player_render_work.cam_vec_d[1] < 0) {
                    player_render_work.cam_vec_d[1]++;
                }
            }
        } else {
            player_render_work.fog_scroll_delta[1] = 0.0f;
            if (player_render_work.cam_vec_d[1] > 0) {
                player_render_work.cam_vec_d[1]--;
            } else if (player_render_work.cam_vec_d[1] < 0) {
                player_render_work.cam_vec_d[1]++;
            }
        }
    }

    if (game_work_state.clock_pause_b == 0 && player_render_work.input_lock_frames == 0) {
        if (player_render_work.recoil_flag_a == 0 || player_render_work.recoil_flag_b == 0) {
            if ((pad_buttons_held & player_render_work.mask_188) &&
                    (pad_buttons_pressed & player_render_work.mask_188)) {
                player_render_work.recoil_flag_a = 4;
            }

            if ((pad_buttons_held & player_render_work.mask_190) &&
                    (pad_buttons_pressed & player_render_work.mask_190)) {
                player_render_work.recoil_flag_b = 4;
            }

            if (player_render_work.recoil_flag_a != 0) {
                player_render_work.recoil_flag_a--;
            }

            if (player_render_work.recoil_flag_b != 0) {
                player_render_work.recoil_flag_b--;
                if (player_render_work.recoil_flag_b != 0 &&
                        player_render_work.recoil_flag_a != 0) {
                    player_render_work.recoil_timer = 0;
                }
            }
        } else {
            Player_DecayCameraRecoil();
        }
    }

    if (game_work_state.status_timers[1] != 0) {
        Vector_Scale(
                player_render_work.fog_scroll_delta, player_render_work.fog_scroll_delta, 0.5f);
        Vector_Scale(move, move, 0.5f);
    }

    game_camera.rot[0] += player_render_work.fog_scroll_delta[0];
    game_camera.rot[1] += player_render_work.fog_scroll_delta[1];
    if (held & PAD_CROSS) {
        run = 0;
    } else {
        Vector_Scale(move, move, 2.0f);
        run = 1;
    }

    if (1.0f < game_camera.rot[0]) {
        game_camera.rot[0] = 1.0f;
    }

    if (game_camera.rot[0] < -1.0f) {
        game_camera.rot[0] = -1.0f;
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
    if (player_render_work.cam_path.active != 0) {
        if (player_render_work.cam_path.mode & 2) {
            Vector_Subtract(push, game_camera.pos, player_render_work.cam_path.target);
            push[1] = 0.0f;
            sceVu0Normalize(push, push);
            dist = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_path.target);
            if (dist < -0.01f || 0.01f < dist) {
                player_render_work.unk_C4 |= 0x22;
            }

            if (dist < player_render_work.cam_path.speed) {
                Vector_Scale(push, push, dist);
            } else {
                Vector_Scale(push, push, player_render_work.cam_path.speed);
            }

            offset[0] -= push[0];
            offset[2] -= push[2];
        }

        run = 0;
    }

    player_render_work.eye_height_offset += offset[1];
    Player_StepWalkCycle();
    if (run) {
        Player_StepWalkCycle();
    }

    if (game_work_state.clock_pause_b == 0) {
        Vector_Add(game_camera.pos, game_camera.pos, offset);
        if (stage_params[current_stage_id].filter_collision_by_side != 0) {
            func_0011D9E0();
        } else {
            func_0011CF80();
        }
    } else if (player_render_work.cam_path.active != 0) {
        Vector_Add(game_camera.pos, game_camera.pos, offset);
        if (!(player_render_work.cam_path.mode & 4)) {
            if (stage_params[current_stage_id].filter_collision_by_side != 0) {
                func_0011D9E0();
            } else {
                func_0011CF80();
            }
        }
    }

    if (player_render_work.platform_active != 0) {
        Player_ApplyPlatformDelta();
    }

    if (game_work_state.clock_pause_b == 0) {
        count = 0;
        for (slot = 0; slot < 5; slot++) {
            if (spell_entry_table[game_work_state.equipped_rings[slot]].spell_idx != 0xFF) {
                count++;
            }
        }

        if (count != 0) {
            if (game_work_state.ring_menu_open_timer == 0 && (held & PAD_CIRCLE) &&
                    (pad_buttons_pressed & PAD_CIRCLE)) {
                for (slot = 0; slot < 5; slot++) {
                    game_work_state.ring_slot = (game_work_state.ring_slot + 1) % 5;
                    if (spell_entry_table[game_work_state.equipped_rings[game_work_state.ring_slot]]
                                    .spell_idx != 0xFF) {
                        break;
                    }
                }

                if (slot != 5) {
                    RingSelectBar_Show();
                }
            }

            if (game_work_state.ring_charge >= 100 && (held & PAD_SQUARE) &&
                    (pad_buttons_pressed & PAD_SQUARE)) {
                ring_id = game_work_state.equipped_rings[game_work_state.ring_slot];
                ring = &spell_entry_table[ring_id];
                def = Spell_GetParamsInline(ring->spell_idx);
                if (ring->spell_idx != 0xFF) {
                    cost = ring->mp_cost;
                    if ((game_work_state.accessory_flags & ACCESSORY_POWER_OF_BRANCH) &&
                            (ring->cast_flags & 4)) {
                        cost *= 2;
                    }

                    if (game_work_state.accessory_flags & ACCESSORY_ENLIGHTENMENT) {
                        cost = cost * 7 / 10;
                    }

                    if (player_render_work.unk_1BE != 0) {
                        cost /= 2;
                    }

                    if (cost <= game_work_state.cur_mp) {
                        if (ring_id == 0x2F) {
                            Actor_SetDistantTargets();
                        }

                        if (ring->load_flag > 0) {
                            for (i = 0; i < 8; i++) {
                                if (def->model_ids[i] != 0) {
                                    Model_SyncTextureBank(&entity_model_slots[def->model_ids[i]]);
                                }
                            }

                            tex_ops_a_load_slot_buffers(game_work_state.ring_slot);
                        }

                        if ((game_work_state.accessory_flags & ACCESSORY_POWER_OF_BRANCH) &&
                                (ring->cast_flags & 4)) {
                            /* Retail takes a snapshot but casts from the live position. */
                            Vector_Copy(cast_pos, game_camera.pos);
                            for (i = 0; i < 2; i++) {
                                Vector_Copy(cast_rot, game_camera.rot);
                                cast_rot[1] = game_camera.rot[1] - 0.3f + i * 0.6f;
                                if (PI < cast_rot[1]) {
                                    cast_rot[1] -= TWO_PI;
                                }

                                if (cast_rot[1] < -PI) {
                                    cast_rot[1] += TWO_PI;
                                }

                                flags = 0;
                                for (slot = 0; slot < 5; slot++) {
                                    accessory = game_work_state.equipped_rings[5 + slot];
                                    if (accessory != 0) {
                                        flags |= (s16)(ring->cast_flags &
                                                       spell_entry_table[accessory].cast_flags);
                                    }
                                }

                                /* Retail passes the unsigned spell ID without sign extension. */
                                CALL_UNPROTOTYPED(Spell *, effect_w29_b_spawn_spell,
                                        (s32, f32 *, f32 *, ActorAttack *, u32))(def->spell_id,
                                        game_camera.pos, cast_rot, &ring->attack,
                                        (flags << 16) | 0x100)
                                        ->meta = def;
                            }

                            game_work_state.cur_mp -= cost;
                            game_work_state.ring_charge = 0;
                            game_work_state.ring_charge_frames = ring->charge_time;
                        } else {
                            flags = 0;
                            for (slot = 0; slot < 5; slot++) {
                                accessory = game_work_state.equipped_rings[5 + slot];
                                if (accessory != 0) {
                                    flags |= (s16)(ring->cast_flags &
                                                   spell_entry_table[accessory].cast_flags);
                                }
                            }

                            /* Retail passes the unsigned spell ID without sign extension. */
                            CALL_UNPROTOTYPED(Spell *, effect_w29_b_spawn_spell,
                                    (s32, f32 *, f32 *, ActorAttack *, u32))(def->spell_id,
                                    game_camera.pos, game_camera.rot, &ring->attack,
                                    (flags << 16) | 0x100)
                                    ->meta = def;
                            game_work_state.cur_mp -= cost;
                            game_work_state.ring_charge = 0;
                            game_work_state.ring_charge_frames = ring->charge_time;
                        }
                    }
                }
            }
        }
    }

    /* Combining these checks changes the branch into the view update. */
    if (!(player_render_work.unk_C7 & 1)) {
        game_camera.pos[1] = player_render_work.eye_height_offset - player_render_work.height -
                             player_render_work.walk_bob_height;
    } else if (player_render_work.cam_path.active != 0) {
        game_camera.pos[1] = player_render_work.eye_height_offset - player_render_work.height -
                             player_render_work.walk_bob_height;
    }

    sceVu0RotMatrixY(D_001FF180, identity_matrix, yaw);
    sceVu0RotMatrixX(D_001FF180, D_001FF180, pitch);
    sceVu0RotMatrixZ(D_001FF180, D_001FF180, game_camera.rot[2]);
    sceVu0InversMatrix(player_render_work.camera_matrix, D_001FF180);
    move[0] = -game_camera.pos[0];
    move[1] = -game_camera.pos[1];
    move[2] = -game_camera.pos[2];
    Vector_Copy(offset, move);
    offset[1] = -player_render_work.eye_height_offset;
    Vector_ApplyMatrix(move, D_001FF180, move);
    Vector_ApplyMatrix(offset, D_001FF180, offset);
    sceVu0TransMatrix(D_001FF240, D_001FF180, offset);
    sceVu0TransMatrix(D_001FF180, D_001FF180, move);
    sceVu0MulMatrix(world_view_matrix, D_001FF100, D_001FF180);
    sceVu0MulMatrix(D_001FF240, D_001FF100, D_001FF240);
    equipped_weapon_model.pos[0] = game_camera.pos[0];
    equipped_weapon_model.pos[1] = player_render_work.eye_height_offset - 130.0f;
    equipped_weapon_model.pos[2] = game_camera.pos[2];
    equipped_weapon_model.rot[0] = -game_camera.rot[0];
    equipped_weapon_model.rot[1] = game_camera.rot[1];
    if (game_work_state.ring_menu_open_timer != 0) {
        return;
    }

    if (game_work_state.clock_pause_b == 0 && player_render_work.accessory_id != 0) {
        if (player_render_work.swings_left != 0) {
            goto swing;
        }

        if ((held & PAD_TRIANGLE) && (pad_buttons_pressed & PAD_TRIANGLE)) {
            sound_ops_a_play_se_simple(player_render_work.model_data->sound_id + 100, 0x3C007F);
            for (slot = 0; slot < 32; slot++) {
                player_render_work.swing_hit_bits[slot] = 0;
            }

            if (game_work_state.accessory_flags & ACCESSORY_ANIMATED_SWORD) {
                player_render_work.swings_left = 4;
            } else {
                player_render_work.swings_left = 1;
            }

            /* Retail assumes an integer return here, changing the next bone lookup. */
            CALL_UNPROTOTYPED(s32, ModelAnim_SelectClip, (ModelInstance *, s32))(
                    &equipped_weapon_model, 0);
            Model_FindMarkerPosition(&equipped_weapon_model,
                    player_render_work.model_data->bone_index, weapon_trail_frames[0].points[0], 0);
            Model_FindMarkerPosition(&equipped_weapon_model,
                    player_render_work.model_data->bone_index, weapon_trail_frames[0].points[1], 1);
        }
    }

    if (player_render_work.swings_left != 0) {
swing:
        Player_StepWeaponModel();
    }
}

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
        if (game_work_state.accessory_flags & ACCESSORY_POWER_OF_GROWTH) {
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
