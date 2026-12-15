#include "common.h"
#include "game_work.h"
#include "actor.h"
#include "game/core.h"
#include "game/debug.h"
#include "game/gfx.h"
#include "game/input.h"

/* Retail keeps the empty loops left by the debug display. */
void DebugPage_RunMode(s32 mode) {
    u8 cull = stage_control->settings.cull_enabled;
    ModelInstance *model;
    s32 i;
    s32 j;

    switch (mode) {
    case 3:
        model = stage_model_slots;
        for (i = 0; i < stage_control->slot_count; i++, model++) {
            {
                s32 part_count = model->part_count;

                for (j = 0; j < part_count; j++) {
                }
            }
            if (model->flags & 1) {
                continue;
            }

            if (cull) {
                if (model->flags & 0x20) {
                    continue;
                }

                if (ModelCull_Test(model)) {
                    continue;
                }
            }

            if ((model->info->stage_layer & 1) != game_work_state.active_stage_layer) {
                continue;
            }

            {
                s32 part_count = model->part_count;

                for (j = 0; j < part_count; j++) {
                }
            }
        }

        model = stage_prop_model_slots;
        for (i = 0; i < stage_control->prop_count; i++, model++) {
            {
                s32 part_count = model->part_count;

                for (j = 0; j < part_count; j++) {
                }
            }
            if (model->flags & 1) {
                continue;
            }

            if (model->flags & 0x20) {
                continue;
            }

            if (cull && ModelCull_Test(model)) {
                continue;
            }

            if ((model->info->stage_layer & 1) != game_work_state.active_stage_layer) {
                continue;
            }

            {
                s32 part_count = model->part_count;

                for (j = 0; j < part_count; j++) {
                }
            }
        }

        model = stage_actor_model_slots;
        for (i = 0; i < stage_control->active_slots; i++, model++) {
            if (!(model->render_flags & 0x8000)) {
                continue;
            }

            {
                s32 part_count = model->part_count;

                for (j = 0; j < part_count; j++) {
                }
            }
            if (model->flags & 4) {
                continue;
            }

            if (model->flags & 1) {
                continue;
            }

            if (model->flags & 0x20) {
                continue;
            }

            if ((model->info->stage_layer & 1) != game_work_state.active_stage_layer) {
                continue;
            }

            {
                s32 part_count = model->part_count;

                for (j = 0; j < part_count; j++) {
                }
            }
        }

        break;
    case 4:
        if (debug_tuning_page == 0) {
            DebugPage_TuneLightMatrix();
            if ((pad_debug_buttons_held & 0x800) && (pad_debug_buttons_pressed & 0x800)) {
                debug_tuning_page = 1;
            }
        } else if (debug_tuning_page == 1) {
            DebugPage_TuneFog();
            if ((pad_debug_buttons_held & 0x400) && (pad_debug_buttons_pressed & 0x400)) {
                debug_tuning_page = 0;
            }
        }

        break;
    case 5:
        for (i = 0; i < D_001F666C[0]; i++) {
        }

        break;
    case 7:
        for (i = 0; i < 8; i++) {
        }

        for (i = 0; i < 8; i++) {
        }

        break;
    case 1:
    case 2:
    case 6:
        break;
    }
}

/* The light matrix debug page: the pad arrows move the 4x4 cursor mask (with wrap), held L/R
   step every selected element of the light matrix by 0.001. */
void DebugPage_TuneLightMatrix(void) {
    s8 row[4];
    s32 i;
    s32 j;
    s8 first;

    /* the matrix print of the debug build is compiled out; retail keeps its empty loops */
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
        }
    }

    if ((pad_debug_buttons_held & 0x10) && (pad_debug_buttons_pressed & 0x10)) {
        for (i = 0; i < 4; i++) {
            row[i] = debug_tune_mask[0][i];
        }

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i + 1][j];
            }
        }

        for (i = 0; i < 4; i++) {
            debug_tune_mask[3][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x40) && (pad_debug_buttons_pressed & 0x40)) {
        for (i = 0; i < 4; i++) {
            row[i] = debug_tune_mask[3][i];
        }

        for (i = 3; i > 0; i--) {
            for (j = 0; j < 4; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i - 1][j];
            }
        }

        for (i = 0; i < 4; i++) {
            debug_tune_mask[0][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x20) && (pad_debug_buttons_pressed & 0x20)) {
        for (i = 0; i < 4; i++) {
            first = debug_tune_mask[i][3];
            for (j = 3; j > 0; j--) {
                debug_tune_mask[i][j] = debug_tune_mask[i][j - 1];
            }

            debug_tune_mask[i][0] = first;
        }
    }

    if ((pad_debug_buttons_held & 0x80) && (pad_debug_buttons_pressed & 0x80)) {
        for (i = 0; i < 4; i++) {
            first = debug_tune_mask[i][0];
            for (j = 0; j < 3; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i][j + 1];
            }

            debug_tune_mask[i][3] = first;
        }
    }

    if (pad_debug_buttons_held & 0x1000) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (debug_tune_mask[i][j] != 0) {
                    D_001F5880.m[i][j] += 0.001f;
                }
            }
        }
    }

    if (pad_debug_buttons_held & 0x4000) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (debug_tune_mask[i][j] != 0) {
                    D_001F5880.m[i][j] -= 0.001f;
                }
            }
        }
    }
}

void DebugPage_TuneFog(void) {
    StageSettings *fog = &stage_control->settings;
    u64 rgba;
    u64 *clear_rgbaq;
    s8 row[4];
    s32 i;
    s32 j;
    s8 first;

    if ((pad_debug_buttons_held & 0x10) && (pad_debug_buttons_pressed & 0x10)) {
        for (i = 0; i < 4; i++) {
            row[i] = debug_tune_mask[0][i];
        }

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 4; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i + 1][j];
            }
        }

        for (i = 0; i < 4; i++) {
            debug_tune_mask[3][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x40) && (pad_debug_buttons_pressed & 0x40)) {
        for (i = 0; i < 4; i++) {
            row[i] = debug_tune_mask[3][i];
        }

        for (i = 3; i > 0; i--) {
            for (j = 0; j < 4; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i - 1][j];
            }
        }

        for (i = 0; i < 4; i++) {
            debug_tune_mask[0][i] = row[i];
        }
    }

    if ((pad_debug_buttons_held & 0x20) && (pad_debug_buttons_pressed & 0x20)) {
        for (i = 0; i < 4; i++) {
            first = debug_tune_mask[i][3];
            for (j = 3; j > 0; j--) {
                debug_tune_mask[i][j] = debug_tune_mask[i][j - 1];
            }

            debug_tune_mask[i][0] = first;
        }
    }

    if ((pad_debug_buttons_held & 0x80) && (pad_debug_buttons_pressed & 0x80)) {
        for (i = 0; i < 4; i++) {
            first = debug_tune_mask[i][0];
            for (j = 0; j < 3; j++) {
                debug_tune_mask[i][j] = debug_tune_mask[i][j + 1];
            }

            debug_tune_mask[i][3] = first;
        }
    }

    if (pad_debug_buttons_held & 0x1000) {
        if (debug_tune_mask[0][0] != 0) {
            fog->fog_near += 0.1f;
        }

        if (debug_tune_mask[0][1] != 0) {
            fog->fog_far += 100.0f;
        }

        if (debug_tune_mask[1][0] != 0) {
            fog->fog_red++;
        }

        if (debug_tune_mask[1][1] != 0) {
            fog->fog_green++;
        }

        if (debug_tune_mask[1][2] != 0) {
            fog->fog_blue++;
        }

        if ((pad_debug_buttons_pressed & 0x1000) && debug_tune_mask[2][0] != 0) {
            fog->cull_distance_steps++;
        }
    }

    if (pad_debug_buttons_held & 0x4000) {
        if (debug_tune_mask[0][0] != 0) {
            fog->fog_near -= 0.1f;
        }

        if (debug_tune_mask[0][1] != 0) {
            fog->fog_far -= 100.0f;
        }

        if (debug_tune_mask[1][0] != 0) {
            fog->fog_red--;
        }

        if (debug_tune_mask[1][1] != 0) {
            fog->fog_green--;
        }

        if (debug_tune_mask[1][2] != 0) {
            fog->fog_blue--;
        }

        if ((pad_debug_buttons_pressed & 0x4000) && debug_tune_mask[2][0] != 0) {
            fog->cull_distance_steps--;
        }
    }

    clear_rgbaq = game_dbuff_clear_rgbaq;
    rgba = (u64)(f32)(s32)fog->fog_red | (u64)(f32)(s32)fog->fog_green << 8 |
           (u64)(f32)(s32)fog->fog_blue << 16 | 0x80000000 | 0x100000000;
    clear_rgbaq[0] = rgba;
    clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = rgba;
    game_dbuff_context2_clear_rgbaq[0] = rgba;
    game_dbuff_context2_clear_rgbaq[DBUFF_CLEAR1_RGBAQ] = rgba;
}
