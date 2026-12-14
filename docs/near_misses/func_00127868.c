/*
 * func_00127868 (0x127868): near 294 of 367 (69 aligned).
 * Best attempt so far, kept for reference; not part of the build
 * (the function is INCLUDE_ASM in map/stage_effect_hooks.c, which defines its data).
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "game/sound.h"
#include "sdk/libgraph.h"

typedef struct {
    Vec4 pos[6];
} OrbHomeTable;

extern const Vec4 D_003543F0;
extern const Vec4 D_00354400;
extern const OrbHomeTable D_00354410;

void func_00127868(void) {
    sceVu0FMATRIX light_mat;
    sceVu0FMATRIX color_mat;
    Vec4 scale;
    Vec4 rot;
    OrbHomeTable home;
    StageControl *control;
    ModelInstance *actors;
    EffectOrbSlot *orb;
    ModelInstance *model;
    u16 item_count;
    u32 frame;
    s32 i;
    s32 magic;
    s32 j;

    scale = D_003543F0;
    rot = D_00354400;
    home = D_00354410;
    control = stage_control;
    actors = stage_actor_model_slots;
    orb = D_00210BB0;
    item_count = control->item_count;
    actors[1].flags &= ~1;
    actors[11].flags &= ~1;
    actors[12].flags &= ~1;
    actors[13].flags &= ~1;
    if (game_camera.pos[2] > -3000.0f) {
        actors[11].flags |= 1;
        actors[13].flags |= 1;
        actors[12].flags |= 1;
    } else if (game_camera.pos[2] > -8000.0f) {
        actors[11].flags |= 1;
    } else if (game_camera.pos[2] > -13000.0f) {
        actors[1].flags |= 1;
    }

    for (i = 0; i < 6; i++, orb++) {
        j = 0;
        magic = orb->magic_id;
        if (magic == 0) {
            D_01ADE480[i] = 0;
            continue;
        }

        model = stage_item_model_slots;
        if (item_count != 0) {
            do {
                if (model->model_id == magic + 500) {
                    break;
                }

                j++;
                model++;
            } while (j < item_count);
        }

        if (j == item_count) {
            continue;
        }

        if (D_002103B0.state == 10 || D_002103B0.state == 11) {
            if (D_002103B0.state == 11) {
                func_00127E28(orb, i);
            } else {
                func_00128478(orb, i);
            }

            stage_hook_vars[0] = 1;
        } else {
            stage_hook_vars[1] = 0;
            D_01ADE480[i] = 0;
            stage_hook_vars[0] = 0;
            if (orb->unk_30 == 0) {
                Vector_Copy(model->scale, scale.vec);
                Vector_Copy(orb->unk_10, rot.vec);
                Vector_Copy(orb->scale, scale.vec);
                Vector_Copy(orb->pos, home.pos[i].vec);
            } else if (orb->unk_30 < 0x3D) {
                orb->pos[1] += 0.11f;
            }
        }

        sceGsSyncPath(0, 0);
        Texture_LoadAltTableTm2(orb->magic_id);
        sceGsSyncPath(0, 0);
        ModelXform_BuildWorldMatrixScaled(model, orb->pos, orb->unk_10, orb->scale);
        for (j = 0; j < model->part_count; j++) {
            ModelXform_BuildPartMatrix(model, &model->bones[j], model->bones[j].mat);
            Matrix_Multiply(model->bones[j].mat, model->world_mat, model->bones[j].mat);
        }

        LightMatrix_BuildScaled(model, light_mat, color_mat);
        Texture_SendTexFlush();
        sceGsSyncPath(0, 0);
        ModelPacket_BindBoneMatrices(model);
        game_loop_a_send_vif1_light_packet(model->omd_packet_end, &world_view_matrix, light_mat, color_mat);
        orb->unk_30++;
        sceGsSyncPath(0, 0);
    }

    if ((D_002103B0.state == 10 || D_002103B0.state == 11) && stage_hook_vars[2] != D_002103B0.state) {
        if (D_002103B0.state != 11) {
            sound_ops_a_play_se_simple(0xBEE, 0x3C007F);
        }

        D_01ADE480[10] = sound_ops_a_play_se_loop(0xBEF, 0x3C0050);
    }

    stage_hook_vars[2] = D_002103B0.state;
    control = stage_control;
    if (stage_hook_vars[0] == 1 && stage_hook_vars[1] < 0x78) {
        control->fog.fog_near -= 2.2f;
        control->fog.fog_far += 600.0f;
    }

    frame = game_frame_counter;
    control->fog.red = sin_cos_table[(frame & 0x1FF) * 8] * 6.0f + 6.0f;
    control->fog.green = sin_cos_table[(frame & 0xFF) * 16] * 6.0f + 6.0f;
    control->fog.blue = sin_cos_table[(frame & 0x7F) * 32] * 6.0f + 6.0f;
    game_dbuff_clear_rgbaq[0] = (s32)control->fog.red | (u64)(s32)control->fog.green << 8 | (u64)(s32)control->fog.blue << 16 | 0x80000000 | 0x100000000;
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = (s32)control->fog.red | (u64)(s32)control->fog.green << 8 | (u64)(s32)control->fog.blue << 16 | 0x80000000 | 0x100000000;
    game_dbuff_context2_clear_rgbaq[0] = (s32)control->fog.red | (u64)(s32)control->fog.green << 8 | (u64)(s32)control->fog.blue << 16 | 0x80000000 | 0x100000000;
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = (s32)control->fog.red | (u64)(s32)control->fog.green << 8 | (u64)(s32)control->fog.blue << 16 | 0x80000000 | 0x100000000;
}
