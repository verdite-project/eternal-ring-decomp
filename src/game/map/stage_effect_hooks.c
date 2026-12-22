#include "common.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/map.h"
#include "game/math.h"
#include "game/sound.h"
#include "sdk/libgraph.h"
#include "sdk/string.h"

const Vec4 D_003543D0 = { { 0.0f, 32.0f, 0.0f, 1.0f } };
const Vec4 D_003543E0 = { { 48.0f, 48.0f, 48.0f, 128.0f } };
static const Vec4 orb_initial_scale = { { 0.34f, 0.34f, 0.34f, 1.0f } };
static const Vec4 orb_initial_rotation = { { -1.2f, 0.0f, 0.0f, 1.0f } };

static const OrbHomeTable orb_home_positions = { {
        { { -40.0f, -155.038f, 315.668f, 1.0f } },
        { { -80.0f, -140.45f, 275.668f, 1.0f } },
        { { -40.0f, -125.856f, 235.668f, 1.0f } },
        { { 40.0f, -155.038f, 315.668f, 1.0f } },
        { { 80.0f, -140.45f, 275.668f, 1.0f } },
        { { 40.0f, -125.856f, 235.668f, 1.0f } },
} };

void func_001276B0(void) {
    Vec4 pos = D_003543D0;
    sceVu0FVECTOR rot;
    Vec4 scale;
    Vec4 color;
    /* never read; gives retail's frame size */
    u8 unused[0x10];

    (void)unused;
    /* retail fills the scale and colour but spawns without them */
    (void)&scale;
    (void)&color;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = D_00354390;
    color = D_003543E0;
    pos.vec[0] = -1850.0f;
    pos.vec[1] = -1555.0f;
    pos.vec[2] = 2600.0f;
    rot[1] = -1.5f;
    effect_particle_extra.unk_00 = 256.0f;
    effect_particle_params.life = 3;
    effect_particle_params.unk_08 = -750;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    effect_particle_params.fade = 1;
    effect_w29_b_spawn_spell(0x25, pos.vec, rot, 0, 0);
    pos.vec[0] = 400.0f;
    pos.vec[1] = -750.0f;
    pos.vec[2] = 400.0f;
    rot[1] = 0.1f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 1;
    effect_particle_params.unk_08 = 50;
    effect_particle_extra.unk_00 = 768.0f;
    rot[0] = 0.0f;
    rot[2] = 0.0f;
    effect_w29_b_spawn_spell(0x25, pos.vec, rot, 0, 0);
    GsVram_ShiftDown(0x3240, 0x80, 0x80, 0x13, 1);
}

void Texture_LoadAltTableTm2(s32 index) {
    u8 *base;
    u8 *cursor;
    void *raw;
    TextureTableEntry *entry;
    TextureChunkAddr chunk;

    cursor = memory_arena->alt_tex_table;
    base = cursor;
    cursor += sizeof(TextureTableHeader);
    raw = cursor;
    entry = raw;
    chunk.addr = (u32)base + entry[index - 1].offset;
    raw = chunk.ptr;
    Texture_LoadTm2(raw);
}

/* Retail reads the fog channels separately for each clear operation. */
#define FOG_CLEAR_RGBAQ(fog)                                                                \
    ((s32)(fog).fog_red | (u64)(s32)(fog).fog_green << 8 | (u64)(s32)(fog).fog_blue << 16 | \
            0x80000000 | 0x100000000ULL)

void Stage_UpdateOrbDisplay(void) {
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
    s32 item_id;
    s32 j;

    scale = orb_initial_scale;
    rot = orb_initial_rotation;
    control = stage_control;
    home = orb_home_positions;
    actors = stage_actor_model_slots;
    orb = forge_orb_storage;
    item_count = control->item_count;
    actors[1].flags &= ~0x1;
    actors[11].flags &= ~0x1;
    actors[12].flags &= ~0x1;
    actors[13].flags &= ~0x1;
    if (game_camera.pos[2] > -3000.0f) {
        actors[11].flags |= 0x1;
        actors[12].flags |= 0x1;
        actors[13].flags |= 0x1;
    } else if (game_camera.pos[2] > -8000.0f) {
        actors[11].flags |= 0x1;
    } else if (game_camera.pos[2] > -13000.0f) {
        actors[1].flags |= 0x1;
    }

    for (i = 0; i < 6; i++, orb++) {
        if (orb->magic_id == 0) {
            D_01ADE480[i] = 0;
            continue;
        }

        model = stage_item_model_slots;
        j = 0;
        item_id = orb->magic_id + 500;
        while (j < item_count) {
            if (model->model_id == item_id) {
                break;
            }

            j++;
            model++;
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
            } else if (orb->unk_30 < 61) {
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
        /* The packet sender was called without a prototype here. */
        CALL_UNPROTOTYPED(s32, game_loop_a_send_vif1_light_packet,
                (void *, sceVu0FMATRIX *, sceVu0FMATRIX, sceVu0FMATRIX))(
                model->omd_packet_end, &world_view_matrix, light_mat, color_mat);
        orb->unk_30++;
        sceGsSyncPath(0, 0);
    }

    if ((D_002103B0.state == 10 || D_002103B0.state == 11) &&
            stage_hook_vars[2] != D_002103B0.state) {
        if (D_002103B0.state != 11) {
            sound_ops_a_play_se_simple(0xBEE, 0x3C007F);
        }

        D_01ADE480[10] = sound_ops_a_play_se_loop(0xBEF, 0x3C0050);
    }

    stage_hook_vars[2] = D_002103B0.state;
    control = stage_control;
    if (stage_hook_vars[0] == 1 && stage_hook_vars[1] < 120) {
        control->settings.fog_near -= 2.2f;
        control->settings.fog_far += 600.0f;
    }

    frame = game_frame_counter;
    control->settings.fog_red = sin_cos_table[(frame & 0x1FF) * 8] * 6.0f + 6.0f;
    control->settings.fog_green = sin_cos_table[(frame & 0xFF) * 16] * 6.0f + 6.0f;
    control->settings.fog_blue = sin_cos_table[(frame & 0x7F) * 32] * 6.0f + 6.0f;
    game_dbuff_clear_rgbaq[0] = FOG_CLEAR_RGBAQ(control->settings);
    game_dbuff_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = FOG_CLEAR_RGBAQ(control->settings);
    game_dbuff_context2_clear_rgbaq[0] = FOG_CLEAR_RGBAQ(control->settings);
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = FOG_CLEAR_RGBAQ(control->settings);
}
