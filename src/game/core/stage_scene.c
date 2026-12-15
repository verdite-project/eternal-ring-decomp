/* The stage scene: the frame draw, the stage colours and matrices, the model slot arrays and the
   texture table switch. */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/math.h"
#include "game/gfx.h"
#include "game/libdev.h"
#include "game/map.h"
#include "game/ui.h"
#include "game/player.h"
#include "particle.h"
#include "sdk/libgraph.h"

void Stage_DrawTranslucentModelsAndOverlays(s32 stage_id) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    s32 pulse[4];
    SpriteVertex fade_verts[3];
    s32 fade_colors[3][4];
    f32 fade_uv[3][4];
    SpriteVertex transition_verts[3];
    s32 transition_colors[3][4];
    f32 transition_uv[3][4];
    StageSettings *fog;
    s32 actor_count;
    s32 layer;
    u64 fade_tex0;
    u64 transition_tex0;
    ModelInstance *model;
    u16 slot_count;
    u16 prop_count;
    u8 cull;
    u16 flags;
    u16 parts;
    s32 i;
    s32 k;
    s8 mode;
    s16 level;
    s32 center;
    s32 edge;

    /* The main loop passes the stage number to both frame passes. */
    (void)stage_id;
    /* Retail sends unwritten UV and TEX0 slots for both untextured fades.
       The packet still writes TEX0 and TEX2. Taking the addresses keeps the two loads. */
    (void)&fade_tex0;
    (void)&transition_tex0;
    fog = &stage_control->settings;
    slot_count = stage_control->slot_count;
    prop_count = stage_control->prop_count;
    actor_count = stage_control->active_slots;
    cull = fog->cull_enabled;
    layer = game_work_state.active_stage_layer;
    sceGsSyncPath(0, 0);
    /* Retail assumes an integer return before setting the test context. */
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(1, 0, 2, 0, 0x40, 1);
    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
    model = stage_model_slots;
    for (k = 0; k < slot_count; k++, model++) {
        if (!(model->flags & 1)) {
            if (!(model->flags & 0x20) && (model->info->stage_layer & 1) == layer &&
                    (model->flags2 & 0x40) && (cull == 0 || ModelCull_Test(model) == 0)) {
                /* Post-increment changes the order of the two stores. */
                stage_shadow_receiver_count++;
                stage_shadow_receivers[stage_shadow_receiver_count - 1] = model;
                ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
                for (i = 0; i < model->part_count; i++) {
                    ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                    Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
                }

                /* Retail assumes an integer return before testing the packet flags. */
                CALL_UNPROTOTYPED(s32, LightMatrix_BuildScaled,
                        (ModelInstance *, sceVu0FMATRIX, sceVu0FMATRIX))(
                        model, light_mat, color_mat);
                if (model->flags2 & 8) {
                    ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                            light_mat, color_mat, model->color, model->packet_vector, model);
                } else {
                    ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
                }
            }
        }
    }

    model = stage_prop_model_slots;
    for (k = 0; k < prop_count; k++, model++) {
        if (!(model->flags & 1) && (model->info->stage_layer & 1) == layer &&
                (model->flags2 & 0x40) && (cull == 0 || ModelCull_TestWide(model) == 0)) {
            ModelXform_BuildInstanceMatrix(model);
            for (i = 0; i < model->part_count; i++) {
                ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
                Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
            }

            /* Retail assumes an integer return before testing the packet flags. */
            CALL_UNPROTOTYPED(s32, LightMatrix_BuildScaled,
                    (ModelInstance *, sceVu0FMATRIX, sceVu0FMATRIX))(model, light_mat, color_mat);
            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                        light_mat, color_mat, model->color, model->packet_vector, model);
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

        if ((model->info->stage_layer & 1) != layer) {
            continue;
        }

        if (model->ctrl->motion.fields.flags & 4) {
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
        for (i = 0; i < parts; i++) {
            ModelXform_BuildPartMatrix(model, &model->bones[i], model->bones[i].mat);
        }

        for (i = 0; i < parts; i++) {
            Bone_TransformChildren(&model->bones[i]);
        }

        for (i = 0; i < parts; i++) {
            Matrix_Multiply(model->bones[i].mat, model->world_mat, model->bones[i].mat);
        }

        if (!(model->render_flags & 0x4000)) {
            LightMatrix_Build(model, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            /* Retail assumes an integer return before the alpha flag check. */
            CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
                    1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
            if (model->flags & 0x10) {
                GsState_SetAlpha(1, 0, 2, 0, model->death_frames, 1);
            } else {
                GsState_SetAlpha(0, 2, 0, 1, 0x40, 1);
            }

            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                        light_mat, color_mat, model->color, model->packet_vector, model);
            } else {
                ModelPacket_SendToVu1(model->omd_packet_end, light_mat, color_mat, model);
            }
        } else if (tex_ops_b_check_depth_cull(model) != 0) {
            if (model->flags2 & 0x20) {
                sceGsSyncPath(0, 0);
                GsState_SetTest(1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
                GsState_SetAlpha(1, 0, 2, 0, model->death_frames, 1);
                Model_DrawEnvironmentMappedStrips(model, 1, 0x80076A85E1322400);
            } else {
                sceGsSyncPath(0, 0);
                /* Retail assumes an integer return before the alpha flag check. */
                CALL_UNPROTOTYPED(
                        s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
                        1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
                if (model->flags & 0x10) {
                    GsState_SetAlpha(1, 0, 2, 0, model->death_frames, 1);
                } else {
                    GsState_SetAlpha(0, 2, 2, 1, 0xA0, 1);
                    GsState_SetTest(1, 0, 0xFF, 1, 0, 0, 1, 3, 1);
                }

                Model_DrawLitTexturedStrips(model, 1);
            }
        } else {
            LightMatrix_Build(model, light_mat, color_mat);
            sceGsSyncPath(0, 0);
            /* Retail assumes an integer return before the alpha flag check. */
            CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
                    1, 2, 0xFF, 0, 0, 0, 1, 3, 1);
            if (model->flags & 0x10) {
                GsState_SetAlpha(1, 0, 2, 0, model->death_frames, 1);
            } else {
                GsState_SetAlpha(0, 2, 0, 1, 0x40, 1);
            }

            if (model->flags2 & 8) {
                ModelPacket_SendToVu1WithVectors(model->omd_packet_end, world_view_matrix,
                        light_mat, color_mat, model->color, model->packet_vector, model);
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
    /* Retail assumes an integer return before reading the damage flash. */
    CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            1, 0, 0xFF, 1, 0, 0, 1, 3, 2);
    if (game_work_state.damage_flash != 0) {
        Player_DrawDamageFlash();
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

    /* Retail assumes an integer return before setting the test context. */
    CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(0, 2, 0, 1, 0, 2);
    /* Retail assumes an integer return before selecting the particle pass. */
    CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            1, 0, 0xFF, 1, 0, 0, 1, 3, 2);
    if (fog->unk_61 != 0) {
        Particle_DrawAll();
    } else {
        func_0010E690();
    }

    sceGsSyncPath(0, 0);
    stage_frame_backup_hooks[current_stage_id]();
    /* Retail assumes an integer return before the death camera check. */
    CALL_UNPROTOTYPED(s32, GsState_SetTest, (s32, s32, s32, s32, s32, s32, s32, s32, s32))(
            1, 2, 0xFF, 1, 0, 0, 1, 1, 1);
    if (player_render_work.death_frames != 0) {
        game_work_state.clock_pause_b = 1;
        game_work_state.fade_mode = 3;
    }

    GsState_SetTest(0, 0, 0xFF, 1, 0, 0, 1, 1, 2);
    mode = game_work_state.fade_mode;
    if (mode == 1) {
        /* Retail assumes an integer return before updating the fade level. */
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(
                2, 0, 0, 1, 0x80, 2);
        game_work_state.fade_level += game_work_state.fade_speed;
        if (game_work_state.fade_level >= 0xFF) {
            game_work_state.fade_level = 0xFF;
        }

        Sprite_DrawFullscreenQuad(game_work_state.fade_level, game_work_state.fade_level,
                game_work_state.fade_level, 0x80);
        sceGsSyncPath(0, 0);
    } else if (mode == 2) {
        /* Retail assumes an integer return before updating the fade level. */
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(
                2, 0, 0, 1, 0x80, 2);
        game_work_state.fade_level += game_work_state.fade_speed;
        if (game_work_state.fade_level >= 0xFF) {
            game_work_state.fade_mode = 0;
            game_work_state.fade_level = 0xFF;
        }

        Sprite_DrawFullscreenQuad(0xFF - game_work_state.fade_level,
                0xFF - game_work_state.fade_level, 0xFF - game_work_state.fade_level, 0x80);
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
        if (game_work_state.fade_level >= 512) {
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
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 2; k++) {
                if (i == 0) {
                    fade_verts[0].pos_x = GS_SCREEN_ORIGIN_X << 4;
                    fade_verts[0].pos_y = GS_SCREEN_ORIGIN_Y << 4;
                } else {
                    fade_verts[0].pos_x = (GS_SCREEN_ORIGIN_X + 640) << 4;
                    fade_verts[0].pos_y = (GS_SCREEN_ORIGIN_Y + 224) << 4;
                }

                if (k == 0) {
                    fade_verts[1].pos_x = (GS_SCREEN_ORIGIN_X + 640) << 4;
                    fade_verts[1].pos_y = GS_SCREEN_ORIGIN_Y << 4;
                } else {
                    fade_verts[1].pos_x = GS_SCREEN_ORIGIN_X << 4;
                    fade_verts[1].pos_y = (GS_SCREEN_ORIGIN_Y + 224) << 4;
                }

                fade_verts[0].pos_z = fade_verts[1].pos_z = 0xFFFFFF;
                fade_verts[0].pad = fade_verts[1].pad = 0;
                fade_verts[2].pos_x = fade_verts[2].pos_y = 0x8000;
                fade_verts[2].pos_z = 0xFFFFFF;
                fade_verts[2].pad = 0;
                fade_colors[0][0] = fade_colors[0][1] = fade_colors[0][2] = edge;
                fade_colors[1][0] = fade_colors[1][1] = fade_colors[1][2] = edge;
                fade_colors[2][0] = fade_colors[2][1] = fade_colors[2][2] = center;
                fade_colors[0][3] = fade_colors[1][3] = fade_colors[2][3] = 0x80;
                /* Retail assumes an integer return before the triangle loop test. */
                CALL_UNPROTOTYPED(s32, GifPrim_DrawShadedTriangle,
                        (s32(*)[4], SpriteVertex *, u64, f32(*)[4], u32))(
                        fade_colors, fade_verts, fade_tex0, fade_uv, 0x3025C000);
            }
        }

        sceGsSyncPath(0, 0);
    } else if (mode == 5) {
        /* Retail assumes an integer return before updating the fade level. */
        CALL_UNPROTOTYPED(s32, GsState_SetAlpha, (s32, s32, s32, s32, s32, s32))(
                0, 2, 0, 1, 0x80, 2);
        game_work_state.fade_level += game_work_state.fade_speed;
        if (game_work_state.fade_level >= 0xFF) {
            game_work_state.fade_mode = 0;
            game_work_state.fade_level = 0xFF;
        }

        Sprite_DrawFullscreenQuad(0xFF - game_work_state.fade_level,
                0xFF - game_work_state.fade_level, 0xFF - game_work_state.fade_level, 0x80);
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
            if (edge >= 400) {
                game_work_state.fade_speed = 2;
                game_work_state.fade_mode = 5;
                game_work_state.fade_level = 0;
            }

            edge = 0xFF;
        }

        GsState_SetAlpha(0, 2, 0, 1, 0, 1);
        sceGsSyncPath(0, 0);
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 2; k++) {
                if (i == 0) {
                    transition_verts[0].pos_x = GS_SCREEN_ORIGIN_X << 4;
                    transition_verts[0].pos_y = GS_SCREEN_ORIGIN_Y << 4;
                } else {
                    transition_verts[0].pos_x = (GS_SCREEN_ORIGIN_X + 640) << 4;
                    transition_verts[0].pos_y = (GS_SCREEN_ORIGIN_Y + 224) << 4;
                }

                if (k == 0) {
                    transition_verts[1].pos_x = (GS_SCREEN_ORIGIN_X + 640) << 4;
                    transition_verts[1].pos_y = GS_SCREEN_ORIGIN_Y << 4;
                } else {
                    transition_verts[1].pos_x = GS_SCREEN_ORIGIN_X << 4;
                    transition_verts[1].pos_y = (GS_SCREEN_ORIGIN_Y + 224) << 4;
                }

                transition_verts[0].pos_z = transition_verts[1].pos_z = 0xFFFFFF;
                transition_verts[0].pad = transition_verts[1].pad = 0;
                transition_verts[2].pos_x = transition_verts[2].pos_y = 0x8000;
                transition_verts[2].pos_z = 0xFFFFFF;
                transition_verts[2].pad = 0;
                transition_colors[0][0] = transition_colors[0][1] = transition_colors[0][2] = edge;
                transition_colors[1][0] = transition_colors[1][1] = transition_colors[1][2] = edge;
                transition_colors[2][0] = transition_colors[2][1] = transition_colors[2][2] =
                        center;
                transition_colors[0][3] = transition_colors[1][3] = transition_colors[2][3] = 0x80;
                /* Retail assumes an integer return before the triangle loop test. */
                CALL_UNPROTOTYPED(s32, GifPrim_DrawShadedTriangle,
                        (s32(*)[4], SpriteVertex *, u64, f32(*)[4], u32))(transition_colors,
                        transition_verts, transition_tex0, transition_uv, 0x3025C000);
            }
        }

        sceGsSyncPath(0, 0);
    } else if (mode == 0) {
        game_work_state.fade_level = 0;
    }

    if (game_work_state.unk_21C != 0) {
        Screen_DrawLetterbox(game_work_state.unk_21D, game_work_state.unk_21E);
    }
}

/* Each store recomputes the clear RGBAQ word, as retail does. */
u8 *Stage_LoadLightAndFog(u8 *end) {
    StageControl *header;
    StageSettings *fog;

    header = memory_arena->stage_header;
    fog = &header->settings;
    game_dbuff_clear_rgbaq[0] = GS_CLEAR_RGBAQ(fog->clear_color);
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = GS_CLEAR_RGBAQ(fog->clear_color);
    game_dbuff_context2_clear_rgbaq[0] = GS_CLEAR_RGBAQ(fog->clear_color);
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = GS_CLEAR_RGBAQ(fog->clear_color);
    entity_color_matrix.row[0] = fog->light_color[0];
    entity_color_matrix.row[1] = fog->light_color[1];
    entity_color_matrix.row[2] = fog->light_color[2];
    if (fog->has_ambient != 0) {
        entity_color_matrix.m[3][0] = fog->ambient[0];
        entity_color_matrix.m[3][1] = fog->ambient[1];
        entity_color_matrix.m[3][2] = fog->ambient[2];
    } else {
        entity_color_matrix.m[3][0] = 0.0f;
        entity_color_matrix.m[3][1] = 0.0f;
        entity_color_matrix.m[3][2] = 0.0f;
    }

    Vector_Copy(D_001FF280[0], D_001F5880.m[0]);
    Vector_Copy(D_001FF280[1], D_001F5880.m[1]);
    Vector_Copy(D_001FF280[2], D_001F5880.m[2]);
    Vector_Copy(D_001FF280[3], D_001F5880.m[3]);
    Vector_Copy(D_001FF2C0[0], entity_color_matrix.m[0]);
    Vector_Copy(D_001FF2C0[1], entity_color_matrix.m[1]);
    Vector_Copy(D_001FF2C0[2], entity_color_matrix.m[2]);
    Vector_Copy(D_001FF2C0[3], entity_color_matrix.m[3]);
    D_001F5880.row[0] = fog->light_matrix[0];
    D_001F5880.row[1] = fog->light_matrix[1];
    D_001F5880.row[2] = fog->light_matrix[2];
    Vector_Copy(stage_clear_color, fog->clear_color);
    Vector_Copy(stage_loaded_fog_vec, fog->fog_vec);
    Vector_CopyQuadword(stage_fog_color, &fog->fog_red);
    game_work_state.active_stage_layer = 0;

    return end;
}

void *Stage_AllocateModelSlots(void *base) {
    ModelInstance *end;
    ModelInstance *slot;
    ModelInstance *linked;
    s32 remaining;
    s32 count;

    end = base;
    memory_arena->model_slots = end;
    end += memory_arena->stage_header->slot_count;
    memory_arena->prop_slots = end;
    end += memory_arena->stage_header->prop_count;
    memory_arena->actor_slots = end;
    end += memory_arena->stage_header->active_slots;
    memory_arena->item_slots = end;
    end += memory_arena->stage_header->item_count;
    memory_arena->linked_slots = end;
    end += memory_arena->stage_header->slot_count;
    memory_arena->actor_linked_slots = end;
    end += memory_arena->stage_header->active_slots;
    /* Retail called the clear routine without a prototype here. */
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(memory_arena->model_slots,
            memory_arena->stage_header->slot_count * (sizeof(ModelInstance) / sizeof(u32)));
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(memory_arena->prop_slots,
            memory_arena->stage_header->prop_count * (sizeof(ModelInstance) / sizeof(u32)));
    CALL_UNPROTOTYPED(s32, Memory_ZeroWords, (void *, s32))(memory_arena->actor_slots,
            memory_arena->stage_header->active_slots * (sizeof(ModelInstance) / sizeof(u32)));
    /* The item clear uses the actor count even when the two counts differ. */
    Memory_ZeroWords(memory_arena->item_slots,
            memory_arena->stage_header->active_slots * (sizeof(ModelInstance) / sizeof(u32)));
    count = memory_arena->stage_header->slot_count;
    slot = memory_arena->model_slots;
    if (count != 0) {
        linked = memory_arena->linked_slots;
        remaining = count;
        while (remaining != 0) {
            slot->linked_model = linked;
            linked++;
            slot++;
            remaining--;
        }
    }

    return end;
}

/* Retail called the VRAM store without a prototype in scope. */
void Stage_SelectTextureTable(s32 table) {
    if (table == 1) {
        Texture_UploadTableAll(memory_arena->tex_table);
        CALL_UNPROTOTYPED(s32, tex_ops_a_store_vram_pair, (s32))(0);
        game_work_state.active_stage_layer = 0;
    } else {
        Texture_UploadTableAll(memory_arena->alt_tex_table);
        CALL_UNPROTOTYPED(s32, tex_ops_a_store_vram_pair, (s32))(0);
        game_work_state.active_stage_layer = 1;
    }
}
