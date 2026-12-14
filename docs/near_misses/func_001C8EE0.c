/*
 * func_001C8EE0 (0x1C8EE0): near 85 of 249 (src/game/debug/debug_pages.c).
 * Best attempt so far, kept for reference; not part of the build.
 * Needs the header changes in func_001C8EE0.headers.diff, game_work.h, actor.h and
 * game/core.h in the unit, and the externs D_0035C40C and D_001F666C (s32).
 */
static inline void spin(s32 count) {
    for (; count != 0; count--) {
    }
}

void func_001C8EE0(s32 mode) {
    u8 cull = stage_control->fog.distance_cull;
    ModelInstance *model;
    s32 i;
    s32 j;

    switch (mode) {
    case 1:
        model = stage_model_slots;
        for (i = 0; i < stage_control->slot_count; i++, model++) {
            spin(model->part_count);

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

            if ((model->info->phase_flags & 1) != game_work_state.alt_tex_table_active) {
                continue;
            }

            spin(model->part_count);
        }

        model = stage_prop_model_slots;
        for (i = 0; i < stage_control->prop_count; i++, model++) {
            spin(model->part_count);

            if (model->flags & 1) {
                continue;
            }

            if (model->flags & 0x20) {
                continue;
            }

            if (cull && ModelCull_Test(model)) {
                continue;
            }

            if ((model->info->phase_flags & 1) != game_work_state.alt_tex_table_active) {
                continue;
            }

            spin(model->part_count);
        }

        model = stage_actor_model_slots;
        for (i = 0; i < stage_control->active_slots; i++, model++) {
            if (!(model->render_flags & 0x8000)) {
                continue;
            }

            spin(model->part_count);

            if (model->flags & 4) {
                continue;
            }

            if (model->flags & 1) {
                continue;
            }

            if (model->flags & 0x20) {
                continue;
            }

            if ((model->info->phase_flags & 1) != game_work_state.alt_tex_table_active) {
                continue;
            }

            spin(model->part_count);
        }
        break;
    case 2:
        if (D_0035C40C == 0) {
            DebugPage_TuneLightMatrix();
            if ((pad_debug_buttons_held & 0x800) && (pad_debug_buttons_pressed & 0x800)) {
                D_0035C40C = 1;
            }
        } else if (D_0035C40C == 1) {
            func_001C9680();
            if ((pad_debug_buttons_held & 0x400) && (pad_debug_buttons_pressed & 0x400)) {
                D_0035C40C = 0;
            }
        }
        break;
    case 3:
        for (i = 0; i < D_001F666C; i++) {
        }
        break;
    case 4:
        for (i = 0; i < 8; i++) {
        }

        for (i = 0; i < 8; i++) {
        }
        break;
    case 5:
    case 6:
    case 7:
        break;
    }
}
