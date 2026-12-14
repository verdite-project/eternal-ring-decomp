/*
 * func_00119FE0 (0x119FE0): near 1,531 of 1,654 (197 after aligning).
 * First full draft, kept for reference; not part of the build. Needs
 * func_00119FE0.headers.diff (see func_00119FE0.md).
 */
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
extern f32 D_0032EE40[];
extern f32 D_001FF7A0[8];
extern u8 *D_0035B8CC;
void Player_StepDeathCamera(void);
void func_0011C858(void);
#define DECAY(v)       \
    if ((v) > 0) {     \
        (v)--;         \
    } else if ((v) < 0) { \
        (v)++;         \
    }

void func_00119FE0(void) {
    sceVu0FVECTOR move;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR push;
    sceVu0FVECTOR turn;
    sceVu0FMATRIX rot_y;
    sceVu0FVECTOR cast_pos;
    sceVu0FVECTOR cast_rot;
    u32 held;
    s32 right_press;
    s32 back_press;
    s32 left_press;
    s32 turn_right;
    s32 turn_left;
    s32 look_up;
    s32 forward;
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
    RingDef *ring;
    SpellParams *def;
    s32 cost;
    u8 *model_id;
    u32 flags;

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
    Vector_Copy(D_001FF7A0, game_camera.pos);
    Vector_Copy(D_001FF7A0 + 4, game_camera.rot);
    D_001FF7A0[1] = player_render_work.eye_height_offset;
    if (player_render_work.unk_16C != 0) {
        player_render_work.unk_16C--;
    }

    if ((u16)player_render_work.unk_170 != 0) {
        Player_StepDeathCamera();
        return;
    }

    player_render_work.unk_1AC = D_0032EE40[game_work_state.pressure_level];
    inv_scale = 1.0f / player_render_work.unk_1AC;
    if (player_render_work.pad_mode == 2) {
        switch (game_work_state.button_config) {
        case 0:
            right_press = pad_report.pad_08[2];
            look_down = pad_report.pad_08[11];
            back_press = pad_report.pad_08[3];
            left_press = pad_report.pad_08[8];
            turn_right = pad_report.pad_08[1];
            turn_left = pad_report.pad_08[0];
            look_up = pad_report.pad_08[10];
            forward = pad_report.pad_08[9];
            break;
        case 1:
            right_press = pad_report.pad_08[2];
            look_down = pad_report.pad_08[10];
            back_press = pad_report.pad_08[3];
            left_press = pad_report.pad_08[11];
            turn_right = pad_report.pad_08[1];
            turn_left = pad_report.pad_08[0];
            look_up = pad_report.pad_08[8];
            forward = pad_report.pad_08[9];
            break;
        case 2:
            right_press = pad_report.pad_08[2];
            look_down = pad_report.pad_08[11];
            back_press = pad_report.pad_08[3];
            left_press = pad_report.pad_08[1];
            turn_right = pad_report.pad_08[8];
            turn_left = pad_report.pad_08[9];
            look_up = pad_report.pad_08[10];
            forward = pad_report.pad_08[0];
            break;
        case 3:
            right_press = pad_report.pad_08[2];
            look_down = pad_report.pad_08[10];
            back_press = pad_report.pad_08[3];
            left_press = pad_report.pad_08[1];
            turn_right = pad_report.pad_08[11];
            turn_left = pad_report.pad_08[9];
            look_up = pad_report.pad_08[8];
            forward = pad_report.pad_08[0];
            break;
        }
    }

    held = pad_buttons_held;
    if (game_work_state.clock_pause_b == 0 && player_render_work.unk_16C == 0) {
        if (player_render_work.pad_mode != 2) {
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
                    turn[0] = (f32)-look_down * 0.021f * inv_scale;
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
                    turn[0] = (f32)look_up * 0.021f * inv_scale;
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
                    turn[1] = (f32)turn_left * 0.026f * inv_scale;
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
                    turn[1] = (f32)-turn_right * 0.026f * inv_scale;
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

                if (forward >= 9) {
                    push[0] = (f32)forward * 5.5f * inv_scale;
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
                    push[0] = (f32)-left_press * 5.5f * inv_scale;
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

                if (right_press >= 9) {
                    push[2] = (f32)right_press * 5.5f * inv_scale;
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
                    push[2] = (f32)-back_press * 5.5f * inv_scale;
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
            step = Player_YawStepToward(game_camera.pos, player_render_work.cam_path.target, game_camera.rot[1],
                                        player_render_work.cam_path.turn_speed);
            if (step < -0.0001f || 0.0001f < step) {
                player_render_work.unk_C4 |= 0x44;
            }

            turn[1] += step;
            dist = Vec_DistanceXZ(game_camera.pos, player_render_work.cam_path.target);
            if (dist < -0.01f || 0.01f < dist) {
                player_render_work.unk_C4 |= 0x22;
            }

            if (dist < player_render_work.cam_path.speed) {
                push[2] += dist;
            } else {
                push[2] += player_render_work.cam_path.speed;
            }
        }

        if (player_render_work.cam_path.look_active != 0) {
            step = Player_YawStepToward(game_camera.pos, player_render_work.cam_path.look_at, game_camera.rot[1],
                                        player_render_work.cam_path.turn_speed);
            if (step < -0.0001f || 0.0001f < step) {
                player_render_work.unk_C4 |= 0x44;
            }

            turn[1] += step;
            step = Player_PitchStepToward(game_camera.pos, player_render_work.cam_path.look_at, game_camera.rot[0],
                                          player_render_work.cam_path.turn_speed);
            turn[0] += step;
            if (step < -0.0001f || 0.0001f < step) {
                player_render_work.unk_C4 |= 0x88;
            }
        }
    }

    move[3] = 1.0f;
    move[1] = 0.0f;
    if (player_render_work.pad_mode != 2) {
        if (player_render_work.unk_C4 & 1) {
            if (player_render_work.unk_C4 & 2) {
                player_render_work.fly_velocity[0] =
                        (push[0] + player_render_work.cam_vec_a[0] * (f32)player_render_work.cam_vec_c[0]) * 0.70710677f;
                player_render_work.fly_velocity[2] =
                        (push[2] + player_render_work.cam_vec_a[2] * (f32)player_render_work.cam_vec_c[2]) * 0.70710677f;
                goto moved;
            }

            player_render_work.fly_velocity[0] = push[0] + player_render_work.cam_vec_a[0] * (f32)player_render_work.cam_vec_c[0];
        } else {
            DECAY(player_render_work.cam_vec_c[0]);
            player_render_work.fly_velocity[0] = player_render_work.cam_vec_a[0] * (f32)player_render_work.cam_vec_c[0];
        }

        if (player_render_work.unk_C4 & 2) {
            player_render_work.fly_velocity[2] = push[2] + player_render_work.cam_vec_a[2] * (f32)player_render_work.cam_vec_c[2];
            if (player_render_work.unk_C4 & 0x20) {
                DECAY(player_render_work.cam_vec_c[2]);
            }
        } else {
            DECAY(player_render_work.cam_vec_c[2]);
            player_render_work.fly_velocity[2] = player_render_work.cam_vec_a[2] * (f32)player_render_work.cam_vec_c[2];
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
            DECAY(player_render_work.cam_vec_c[0]);
            player_render_work.fly_velocity[0] = 0.0f;
        }

        if (player_render_work.unk_C4 & 2) {
            player_render_work.fly_velocity[2] = push[2];
            if (player_render_work.unk_C4 & 0x20) {
                DECAY(player_render_work.cam_vec_c[2]);
            }
        } else {
            DECAY(player_render_work.cam_vec_c[2]);
            player_render_work.fly_velocity[2] = 0.0f;
        }
    }

moved:
    move[0] = player_render_work.fly_velocity[0];
    move[2] = player_render_work.fly_velocity[2];
    if (player_render_work.pad_mode != 2) {
        if (player_render_work.unk_C4 & 8) {
            player_render_work.fog_scroll_delta[0] = turn[0] + player_render_work.cam_vec_b[0] * (f32)player_render_work.cam_vec_d[0];
            if (player_render_work.unk_C4 & 0x80) {
                DECAY(player_render_work.cam_vec_d[0]);
            }
        } else {
            DECAY(player_render_work.cam_vec_d[0]);
            player_render_work.fog_scroll_delta[0] = player_render_work.cam_vec_b[0] * (f32)player_render_work.cam_vec_d[0];
        }

        if (player_render_work.unk_C4 & 4) {
            player_render_work.fog_scroll_delta[1] = turn[1] + player_render_work.cam_vec_b[1] * (f32)player_render_work.cam_vec_d[1];
            if (player_render_work.unk_C4 & 0x40) {
                DECAY(player_render_work.cam_vec_d[1]);
            }
        } else {
            DECAY(player_render_work.cam_vec_d[1]);
            player_render_work.fog_scroll_delta[1] = player_render_work.cam_vec_b[1] * (f32)player_render_work.cam_vec_d[1];
        }
    } else {
        if (player_render_work.unk_C4 & 8) {
            player_render_work.fog_scroll_delta[0] = turn[0];
            DECAY(player_render_work.cam_vec_d[0]);
        } else {
            player_render_work.fog_scroll_delta[0] = 0.0f;
            DECAY(player_render_work.cam_vec_d[0]);
        }

        if (player_render_work.unk_C4 & 4) {
            player_render_work.fog_scroll_delta[1] = turn[1];
            if (player_render_work.unk_C4 & 0x40) {
                DECAY(player_render_work.cam_vec_d[1]);
            }
        } else {
            player_render_work.fog_scroll_delta[1] = 0.0f;
            DECAY(player_render_work.cam_vec_d[1]);
        }
    }

    if (game_work_state.clock_pause_b == 0 && player_render_work.unk_16C == 0) {
        if (player_render_work.recoil_flag_a == 0 || player_render_work.recoil_flag_b == 0) {
            if ((pad_buttons_held & player_render_work.mask_188) && (pad_buttons_pressed & player_render_work.mask_188)) {
                player_render_work.recoil_flag_a = 4;
            }

            if ((pad_buttons_held & player_render_work.mask_190) && (pad_buttons_pressed & player_render_work.mask_190)) {
                player_render_work.recoil_flag_b = 4;
            }

            if (player_render_work.recoil_flag_a != 0) {
                player_render_work.recoil_flag_a--;
            }

            if (player_render_work.recoil_flag_b != 0) {
                player_render_work.recoil_flag_b--;
                if (player_render_work.recoil_flag_b != 0 && player_render_work.recoil_flag_a != 0) {
                    player_render_work.recoil_timer = 0;
                }
            }
        } else {
            core_w33_h_decay_camera_recoil();
        }
    }

    if (game_work_state.status_timers[1] != 0) {
        Vector_Scale(player_render_work.fog_scroll_delta, player_render_work.fog_scroll_delta, 0.5f);
        Vector_Scale(move, move, 0.5f);
    }

    game_camera.rot[0] += player_render_work.fog_scroll_delta[0];
    game_camera.rot[1] += player_render_work.fog_scroll_delta[1];
    if (held & 0x4000) {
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
        if (D_001F5910[current_stage_id].unk_00 != 0) {
            func_0011D9E0();
        } else {
            func_0011CF80();
        }
    } else if (player_render_work.cam_path.active != 0) {
        Vector_Add(game_camera.pos, game_camera.pos, offset);
        if (!(player_render_work.cam_path.mode & 4)) {
            if (D_001F5910[current_stage_id].unk_00 != 0) {
                func_0011D9E0();
            } else {
                func_0011CF80();
            }
        }
    }

    if (player_render_work.unk_C3 != 0) {
        core_w33_h_apply_platform_delta();
    }

    if (game_work_state.clock_pause_b == 0) {
        count = 0;
        for (i = 0; i < 5; i++) {
            if (spell_entry_table[game_work_state.equipped_rings[i]].spell_idx != 0xFF) {
                count++;
            }
        }

        if (count != 0) {
            if (game_work_state.unk_26C == 0 && (held & 0x2000) && (pad_buttons_pressed & 0x2000)) {
                for (i = 0; i < 5; i++) {
                    game_work_state.ring_slot = (game_work_state.ring_slot + 1) % 5;
                    if (spell_entry_table[game_work_state.equipped_rings[game_work_state.ring_slot]].spell_idx != 0xFF) {
                        break;
                    }
                }

                if (i != 5) {
                    RingSelectBar_Show();
                }
            }

            if (game_work_state.ring_charge >= 100 && (held & 0x8000) && (pad_buttons_pressed & 0x8000)) {
                ring_id = game_work_state.equipped_rings[game_work_state.ring_slot];
                ring = &spell_entry_table[ring_id];
                def = SPELL_DEF(ring->spell_idx);
                if (ring->spell_idx != 0xFF) {
                    cost = ring->mp_cost;
                    if ((game_work_state.mode_flags & 2) && (ring->cast_flags & 4)) {
                        cost *= 2;
                    }

                    if (game_work_state.mode_flags & 0x10) {
                        cost = cost * 7 / 10;
                    }

                    if (player_render_work.unk_1BE != 0) {
                        cost /= 2;
                    }

                    if (cost <= game_work_state.cur_mp) {
                        if (ring_id == 0x2F) {
                            game_loop_d_sync_actor_saved_camera();
                        }

                        if (ring->load_flag > 0) {
                            for (model_id = def->model_ids; model_id < def->model_ids + 8; model_id++) {
                                if (*model_id != 0) {
                                    func_00103F68(&entity_model_slots[*model_id]);
                                }
                            }

                            tex_ops_a_load_slot_buffers(game_work_state.ring_slot);
                        }

                        if ((game_work_state.mode_flags & 2) && (ring->cast_flags & 4)) {
                            Vector_Copy(cast_pos, game_camera.pos);
                            for (i = 0; i < 2; i++) {
                                Vector_Copy(cast_rot, game_camera.rot);
                                cast_rot[1] = game_camera.rot[1] - 0.3f + (f32)i * 0.6f;
                                if (PI < cast_rot[1]) {
                                    cast_rot[1] -= TWO_PI;
                                }

                                if (cast_rot[1] < -PI) {
                                    cast_rot[1] += TWO_PI;
                                }

                                flags = 0;
                                for (count = 0; count < 5; count++) {
                                    if (game_work_state.equipped_rings[5 + count] != 0) {
                                        flags |= (s16)(ring->cast_flags &
                                                       spell_entry_table[game_work_state.equipped_rings[5 + count]]
                                                               .cast_flags);
                                    }
                                }

                                effect_w29_b_spawn_spell(def->spell_id, game_camera.pos, cast_rot,
                                                         (s32)ring->elem_power, (flags << 16) | 0x100)
                                        ->meta = def;
                            }
                        } else {
                            flags = 0;
                            for (count = 0; count < 5; count++) {
                                if (game_work_state.equipped_rings[5 + count] != 0) {
                                    flags |= (s16)(ring->cast_flags &
                                                   spell_entry_table[game_work_state.equipped_rings[5 + count]]
                                                           .cast_flags);
                                }
                            }

                            effect_w29_b_spawn_spell(def->spell_id, game_camera.pos, game_camera.rot,
                                                     (s32)ring->elem_power, (flags << 16) | 0x100)
                                    ->meta = def;
                        }

                        game_work_state.cur_mp -= cost;
                        game_work_state.ring_charge = 0;
                        game_work_state.ring_charge_frames = ring->charge_time;
                    }
                }
            }
        }
    }

    if (!(player_render_work.unk_C7 & 1) || player_render_work.cam_path.active != 0) {
        game_camera.pos[1] = player_render_work.eye_height_offset - player_render_work.height - player_render_work.walk_bob_height;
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
    D_00204360.pos[0] = game_camera.pos[0];
    D_00204360.pos[1] = player_render_work.eye_height_offset - 130.0f;
    D_00204360.pos[2] = game_camera.pos[2];
    D_00204360.rot[0] = -game_camera.rot[0];
    D_00204360.rot[1] = game_camera.rot[1];
    if (game_work_state.unk_26C != 0) {
        return;
    }

    if (game_work_state.clock_pause_b == 0 && player_render_work.accessory_id != 0) {
        if (player_render_work.unk_C1 != 0) {
            func_0011C858();
            return;
        }

        if ((held & 0x1000) && (pad_buttons_pressed & 0x1000)) {
            sound_ops_a_play_se_simple(player_render_work.model_data[1] + 100, 0x3C007F);
            for (i = 0x1F; i >= 0; i--) {
                player_render_work.pad_140[i] = 0;
            }

            player_render_work.unk_C1 = (game_work_state.mode_flags & 1) ? 4 : 1;
            tex_ops_a_select_anim_slot((s32)&D_00204360, 0);
            func_00113ED8(&D_00204360, player_render_work.model_data[3], (f32 *)D_0035B8CC, 0);
            func_00113ED8(&D_00204360, player_render_work.model_data[3], (f32 *)(D_0035B8CC + 0x10), 1);
        }
    }

    if (player_render_work.unk_C1 != 0) {
        func_0011C858();
    }
}
