#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/libvu0.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/ui.h"

INCLUDE_ASM(func_001245A8);

s32 Player_UpdateItemPickup(void) {
    f32 eye[4];
    Vec4 goal;
    sceVu0FMATRIX view;
    sceVu0FMATRIX reserved; /* unused; retail reserves the frame */
    ModelInstance *model;
    f32 *item_pos;
    f32 hold_distance;
    f32 hold_lift;
    f32 yaw;
    f32 pitch;
    f32 facing;
    f32 turn;
    s32 id;

    (void)reserved;
    goal = D_00354380;
    if (player_render_work.unk_161 != 0) {
        model = item_drops[player_render_work.unk_160].model;
    } else {
        model = &stage_item_model_slots[player_render_work.unk_160];
    }

    id = model->info->item_id;
    if (id < 200) {
        hold_distance = 120.0f;
        hold_lift = 10.0f;
    } else if (id < 300) {
        hold_distance = 100.0f;
        hold_lift = -5.0f;
        if (id == 208) {
            hold_distance = 120.0f;
            hold_lift = 5.0f;
        }
    } else {
        hold_distance = 60.0f;
        if (id < 500) {
            hold_distance = 40.0f;
        }

        hold_lift = 0.0f;
    }

    if (player_render_work.unk_162 == 1) {
        id = model->info->item_id;
        if (id < 200) {
            HudMessage_AddPrefixed(item_info_table[id].name, 0x777);
        } else if (id < 300) {
            HudMessage_AddPrefixed(ring_info_table[id - 200].name, 0x777);
        } else if (id < 500) {
            HudMessage_AddPrefixed(spell_entry_table[id - 300].name, 0x777);
        } else {
            HudMessage_AddPrefixed(magic_info_table[id - 500].name, 0x777);
        }
    }

    if (player_render_work.unk_162 >= 5 && player_render_work.unk_162 != 50 &&
            (pad_buttons_held & 0x4000) && (pad_buttons_pressed & 0x4000)) {
        player_render_work.unk_162 = 50;
    }

    yaw = PI - game_camera.rot[1];
    pitch = game_camera.rot[0];
    if (PI < yaw) {
        yaw -= TWO_PI;
    }

    if (yaw < -PI) {
        yaw += TWO_PI;
    }

    sceVu0RotMatrixX(view, identity_matrix, pitch);
    sceVu0RotMatrixY(view, view, -yaw);
    Vector_Copy(eye, game_camera.pos);
    Vector_ApplyMatrix(&goal, view, &goal);
    if (player_render_work.unk_162 < 30) {
        Vector_Scale(&goal, &goal, hold_distance);
        Vector_Add(&goal, &goal, eye);
        goal.vec[1] += hold_lift;
        turn = game_camera.rot[1] + PI;
        if (PI < turn) {
            turn -= TWO_PI;
        }

        if (turn < -PI) {
            turn += TWO_PI;
        }

        facing = turn;
        turn -= model->rot[1];
        if (PI < turn) {
            turn = turn - PI - model->rot[1];
        } else if (turn < -PI) {
            turn = facing + TWO_PI - model->rot[1];
        }

        model->rot[1] = model->rot[1] + turn * 0.0625f;
        player_render_work.unk_162++;
    } else if (player_render_work.unk_162 == 50) {
        Vector_Scale(&goal, &goal, -120.0f);
        Vector_Add(&goal, &goal, eye);
        turn = game_camera.rot[1] + PI;
        if (PI < turn) {
            turn -= TWO_PI;
        }

        if (turn < -PI) {
            turn += TWO_PI;
        }

        facing = turn;
        turn -= model->rot[1];
        if (PI < turn) {
            turn = turn - PI - model->rot[1];
        } else if (turn < -PI) {
            turn = facing + TWO_PI - model->rot[1];
        }

        if (-0.01f < turn && turn < 0.01f) {
            model->rot[1] = model->rot[1] + turn;
        } else {
            model->rot[1] = model->rot[1] + turn * 0.0625f;
        }
    } else {
        Vector_Scale(&goal, &goal, hold_distance);
        Vector_Add(&goal, &goal, eye);
        goal.vec[1] += hold_lift;
        turn = game_camera.rot[1] + PI;
        if (PI < turn) {
            turn -= TWO_PI;
        }

        if (turn < -PI) {
            turn += TWO_PI;
        }

        facing = turn;
        turn -= model->rot[1];
        if (PI < turn) {
            turn = turn - PI - model->rot[1];
        } else if (turn < -PI) {
            turn = facing + TWO_PI - model->rot[1];
        }

        if (-0.01f < turn && turn < 0.01f) {
            model->rot[1] = model->rot[1] + turn;
        } else {
            model->rot[1] = model->rot[1] + turn * 0.0625f;
        }
    }

    item_pos = model->pos;
    Vector_Subtract(&goal, &goal, item_pos);
    sceVu0DivVectorXYZ(&goal, &goal, 16.0f);
    Vector_Copy(eye, item_pos);
    Vector_Add(item_pos, item_pos, &goal);
    if (player_render_work.unk_162 < 50) {
        return 0;
    }

    {
        Vector_Subtract(eye, item_pos, eye);
        eye[0] = eye[0] > 0.0f ? eye[0] : -eye[0];
        eye[1] = eye[1] > 0.0f ? eye[1] : -eye[1];
        eye[2] = eye[2] > 0.0f ? eye[2] : -eye[2];
        if (eye[0] < 2.0f && eye[1] < 2.0f && eye[2] < 2.0f) {
            id = model->info->item_id;
            if (id < 200) {
                if (++item_icon_flags[id] >= 99) {
                    item_icon_flags[id] = 99;
                }
            } else if (id < 300) {
                if (++ring_icon_flags[id - 200] >= 99) {
                    ring_icon_flags[id - 200] = 99;
                }
            } else if (id < 500) {
                if (++ring_owned_counts[id - 300] >= 99) {
                    ring_owned_counts[id - 300] = 99;
                }
            } else {
                if (++magic_level_table[id - 500] >= 99) {
                    magic_level_table[id - 500] = 99;
                }
            }

            if (player_render_work.unk_161 != 0) {
                item_drops[player_render_work.unk_160].active = 0;
            } else {
                model->flags |= 1;
                stage_field_state_b[current_stage_id][player_render_work.unk_160 >> 3] |=
                        1 << (player_render_work.unk_160 & 7);
            }

            return 1;
        }
    }

    return 0;
}
