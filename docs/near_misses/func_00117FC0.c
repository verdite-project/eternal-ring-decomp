/*
 * func_00117FC0 (0x117FC0): draft, 321 off on an opcode-aligned diff (1,031 against
 * 1,037 instructions). Not part of the build (docs/NEAR_MISSES.md says how to try it).
 * The local declarations stand in for prototypes and records the headers do not have yet.
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/libdev.h"
#include "game/map.h"
#include "game/ui.h"

void func_00104D48(ModelInstance *model, s32 mode);
void func_00106A38(ModelInstance *model, s32 mode, u64 tex0);
void func_00108E00(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
void func_0010E690(StageFog *fog);
void func_001BA848(void);
void Player_PoisonWobble(s32 mode);
void Screen_DrawLetterbox(u8 top, u8 bottom);
s32 tex_ops_b_check_depth_cull(ModelInstance *model);
extern ModelInstance *D_00202F60[];
extern s32 D_0035B8C4;
extern void (*D_0032ECB0[])(void);

void func_00117FC0(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    s32 pulse[4];
    SpriteVertex verts[3];
    s32 colors[3][4];
    f32 uv[12];
    SpriteVertex verts2[3];
    s32 colors2[3][4];
    f32 uv2[12];
    StageFog *fog;
    s32 actor_count;
    s32 layer;
    u64 tex0;
    u64 tex0_2;
    ModelInstance *model;
    u16 slot_count;
    u16 prop_count;
    u8 cull;
    u16 flags;
    u16 parts;
    Bone *bone;
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s8 mode;
    s16 level;
    s32 center;
    s32 edge;
    s32 x_left;
    s32 y_top;
    s32 x_right;
    s32 y_bottom;
    s32 mid;

    k = 0;
    fog = &stage_control->fog;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;
    cull = fog->pad_5C[4];
    layer = (s8)game_work_state.alt_tex_table_active;
    sceGsSyncPath(0, 0);
    GsState_SetAlpha(1, 0, 2, 0, 0x40, 1);
    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);

    model = stage_model_slots;
    for (k = 0; k < slot_count; k++, model++) {
        flags = model->flags;
        if (!(flags & 1)) {
        if (!(flags & 0x20) && (*(u16 *)model->info->pad_34 & 1) == layer &&
                (model->flags2 & 0x40) && (cull == 0 || ModelCull_Test(model) == 0)) {
            D_0035B8C4++;
            D_00202F60[D_0035B8C4 - 1] = model;
            ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }
            LightMatrix_BuildScaled(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
        }
    }

    model = stage_prop_model_slots;
    for (k = 0; k < prop_count; k++, model++) {
        if (!(model->flags & 1) && (*(u16 *)model->info->pad_34 & 1) == layer && (model->flags2 & 0x40) &&
                (cull == 0 || ModelCull_TestWide(model) == 0)) {
            ModelXform_BuildInstanceMatrix(model);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }
            LightMatrix_BuildScaled(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    model = stage_actor_model_slots;
    for (k = 0; k < actor_count; k++, model++) {
        flags = model->flags;
        if (flags & 1) {
            continue;
        }
        if (flags & 0x20) {
            continue;
        }
        if ((*(u16 *)model->info->pad_34 & 1) != layer) {
            continue;
        }
        if (model->ctrl->flags & 4) {
            continue;
        }
        if (!(model->flags2 & 0x40)) {
            continue;
        }
        if (flags & 4) {
            continue;
        }
        if (ModelCull_TestSmall(model) != 0) {
            continue;
        }
        ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
        parts = model->part_count;
        for (bone = model->bones, n = parts; n != 0; n--, bone++) {
            ModelXform_BuildPartMatrix(model, bone, bone->mat);
        }
        for (bone = model->bones, n = parts; n != 0; n--, bone++) {
            Bone_TransformChildren(bone);
        }
        for (bone = model->bones, n = parts; n != 0; n--, bone++) {
            Matrix_Multiply(bone->mat, model->world_mat, bone->mat);
        }
        if (!(model->render_flags & 0x4000)) {
            LightMatrix_Build(model, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            GsState_SetTest(1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
            if (model->flags & 0x10) {
                GsState_SetAlpha(1, 0, 2, 0, (s16)model->unk_150, 1);
            } else {
                GsState_SetAlpha(0, 2, 0, 1, 0x40, 1);
            }
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        } else if (tex_ops_b_check_depth_cull(model) != 0) {
            if (model->flags2 & 0x20) {
                sceGsSyncPath(0, 0);
                GsState_SetTest(1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
                GsState_SetAlpha(1, 0, 2, 0, (s16)model->unk_150, 1);
                func_00106A38(model, 1, 0x80076A85E1322400);
            } else {
                sceGsSyncPath(0, 0);
                GsState_SetTest(1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
                if (model->flags & 0x10) {
                    GsState_SetAlpha(1, 0, 2, 0, (s16)model->unk_150, 1);
                } else {
                    GsState_SetAlpha(0, 2, 2, 1, 0xA0, 1);
                    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
                }
                func_00104D48(model, 1);
            }
        } else {
            LightMatrix_Build(model, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            GsState_SetTest(1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
            if (model->flags & 0x10) {
                GsState_SetAlpha(1, 0, 2, 0, (s16)model->unk_150, 1);
            } else {
                GsState_SetAlpha(0, 2, 0, 1, 0x40, 1);
            }
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix, light_mat,
                        color_mat, model->color, (f32 *)model->pad_D0, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        }
    }

    sceGsSyncPath(0, 0);
    GsState_SetAlpha(0, 2, 0, 1, 0, 2);
    GsState_SetTest(1, 2, 0xFF, 1, 0, 0, 1, 3, 2);
    pulse[3] = 0;
    pulse[2] = 0;
    pulse[1] = 0;
    pulse[0] = 0;
    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 2);
    if (game_work_state.damage_flash != 0) {
        func_001BA848();
    }
    switch (game_work_state.overlay_queue[0]) {
    case 1:
        pulse[0] = game_work_state.overlay_queue[0];
        if (game_work_state.status_timers[0] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    case 2:
        pulse[1] = 1;
        if (game_work_state.status_timers[1] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    case 4:
        pulse[2] = 1;
        if (game_work_state.status_timers[3] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    case 3:
        pulse[3] = 1;
        if (game_work_state.status_timers[2] == 0) {
            stage_shift_overlay_queue();
        }
        break;
    }
    if (game_work_state.status_timers[0] != 0) {
        Player_PoisonWobble(pulse[0]);
    }
    if (game_work_state.status_timers[1] != 0) {
        ui_w28_j_draw_pulse_yellow(pulse[1]);
    }
    if (game_work_state.status_timers[3] != 0) {
        ui_w28_j_draw_pulse_magenta(pulse[2]);
    }
    if (game_work_state.status_timers[2] != 0) {
        Ui_DrawGreyPulse(pulse[3]);
    }
    GsState_SetAlpha(0, 2, 0, 1, 0, 2);
    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 2);
    if (fog->pad_5C[5] != 0) {
        Particle_DrawAll();
    } else {
        func_0010E690(fog);
    }
    sceGsSyncPath(0, 0);
    D_0032ECB0[current_stage_id]();
    GsState_SetTest(1, 2, 0xFF, 1, 0, 0, 1, 1, 1);
    if ((u16)player_render_work.unk_170 != 0) {
        game_work_state.clock_pause_b = 1;
        game_work_state.fade_mode = 3;
    }
    GsState_SetTest(0, 0, 0xFF, 1, 0, 0, 1, 1, 2);
    mode = game_work_state.fade_mode;
    if (mode == 1) {
    GsState_SetAlpha(2, 0, 0, 1, 0x80, 2);
    game_work_state.fade_level += game_work_state.fade_speed;
    if (game_work_state.fade_level >= 0xFF) {
        game_work_state.fade_level = 0xFF;
    }
    Sprite_DrawFullscreenQuad(game_work_state.fade_level, game_work_state.fade_level,
            game_work_state.fade_level, 0x80);
    sceGsSyncPath(0, 0);
    } else if (mode == 2) {
    GsState_SetAlpha(2, 0, 0, 1, 0x80, 2);
    game_work_state.fade_level += game_work_state.fade_speed;
    if (game_work_state.fade_level >= 0xFF) {
        game_work_state.fade_mode = 0;
        game_work_state.fade_level = 0xFF;
    }
    center = 0xFF - game_work_state.fade_level;
    Sprite_DrawFullscreenQuad(center, center, center, 0x80);
    sceGsSyncPath(0, 0);
    } else if (mode == 3) {
    GsState_SetAlpha(2, 0, 0, 1, 0x80, 2);
    game_work_state.fade_level++;
    if (game_work_state.fade_level > 0xA0) {
        game_work_state.fade_level += 2;
    }
    level = game_work_state.fade_level;
    if (level >= 0xFF) {
        level = 0xFF;
    }
    Sprite_DrawFullscreenQuad(0, level, level, 0x80);
    sceGsSyncPath(0, 0);
    Sprite_DrawFullscreenQuad(level, level, level, 0x80);
    sceGsSyncPath(0, 0);
    if (game_work_state.fade_level >= 0x200) {
        game_work_state.cam_anchor_flag_b = mode;
    }
    } else if (mode == 4) {
    game_work_state.fade_level += game_work_state.fade_speed;
    level = game_work_state.fade_level;
    center = level;
    edge = level - 0xFF;
    if (center <= 0) {
        center = 0;
    }
    if (edge <= 0) {
        edge = 0;
    }
    if (center >= 0xFF) {
        center = 0xFF;
    }
    if (edge >= 0xFF) {
        edge = 0xFF;
    }
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    sceGsSyncPath(0, 0);
    x_left = 0x6C00;
    y_top = 0x7900;
    x_right = 0x9400;
    y_bottom = 0x8700;
    mid = 0x8000;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (i != 0) {
                verts[0].pos_x = x_right;
                verts[0].pos_y = y_bottom;
            } else {
                verts[0].pos_x = x_left;
                verts[0].pos_y = y_top;
            }
            if (j != 0) {
                verts[1].pos_x = x_left;
                verts[1].pos_y = y_bottom;
            } else {
                verts[1].pos_x = x_right;
                verts[1].pos_y = y_top;
            }
            verts[0].pos_z = 0xFFFFFF;
            verts[0].pad = 0;
            verts[1].pos_z = 0xFFFFFF;
            verts[1].pad = 0;
            verts[2].pos_x = mid;
            verts[2].pos_y = mid;
            verts[2].pos_z = 0xFFFFFF;
            verts[2].pad = 0;
            colors[0][0] = colors[0][1] = colors[0][2] = edge;
            colors[1][0] = colors[1][1] = colors[1][2] = edge;
            colors[2][0] = colors[2][1] = colors[2][2] = center;
            colors[0][3] = colors[1][3] = colors[2][3] = 0x80;
            func_00108E00(colors[0], verts, tex0, uv, 0x3025C000);
        }
    }
    sceGsSyncPath(0, 0);
    } else if (mode == 5) {
    GsState_SetAlpha(0, 2, 0, 1, 0x80, 2);
    game_work_state.fade_level += game_work_state.fade_speed;
    if (game_work_state.fade_level >= 0xFF) {
        game_work_state.fade_mode = 0;
        game_work_state.fade_level = 0xFF;
    }
    center = 0xFF - game_work_state.fade_level;
    Sprite_DrawFullscreenQuad(center, center, center, 0x80);
    sceGsSyncPath(0, 0);
    } else if (mode == 6) {
    game_work_state.fade_level += game_work_state.fade_speed;
    level = game_work_state.fade_level;
    center = level;
    edge = level - 0xFF;
    if (center <= 0) {
        center = 0;
    }
    if (edge <= 0) {
        edge = 0;
    }
    if (center >= 0xFF) {
        center = 0xFF;
    }
    if (edge >= 0xFF) {
        if (edge >= 0x190) {
            game_work_state.fade_speed = 2;
            game_work_state.fade_mode = 5;
            game_work_state.fade_level = 0;
        }
        edge = 0xFF;
    }
    GsState_SetAlpha(0, 2, 0, 1, 0, 1);
    sceGsSyncPath(0, 0);
    x_left = 0x6C00;
    y_top = 0x7900;
    x_right = 0x9400;
    y_bottom = 0x8700;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (i != 0) {
                verts2[0].pos_x = x_right;
                verts2[0].pos_y = y_bottom;
            } else {
                verts2[0].pos_x = x_left;
                verts2[0].pos_y = y_top;
            }
            if (j != 0) {
                verts2[1].pos_x = x_left;
                verts2[1].pos_y = y_bottom;
            } else {
                verts2[1].pos_x = x_right;
                verts2[1].pos_y = y_top;
            }
            verts2[0].pos_z = 0xFFFFFF;
            verts2[0].pad = 0;
            verts2[1].pos_z = 0xFFFFFF;
            verts2[1].pad = 0;
            verts2[2].pos_x = 0x8000;
            verts2[2].pos_y = 0x8000;
            verts2[2].pos_z = 0xFFFFFF;
            verts2[2].pad = 0;
            colors2[0][0] = colors2[0][1] = colors2[0][2] = edge;
            colors2[1][0] = colors2[1][1] = colors2[1][2] = edge;
            colors2[2][0] = colors2[2][1] = colors2[2][2] = center;
            colors2[0][3] = colors2[1][3] = colors2[2][3] = 0x80;
            func_00108E00(colors2[0], verts2, tex0_2, uv2, 0x3025C000);
        }
    }
    sceGsSyncPath(0, 0);
    } else {
    game_work_state.fade_level = 0;
    }
    if (game_work_state.unk_21C != 0) {
        Screen_DrawLetterbox(game_work_state.unk_21D, game_work_state.unk_21E);
    }
}
