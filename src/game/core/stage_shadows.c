#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/collision.h"
#include "game/gfx.h"
#include "sdk/libgraph.h"

void game_loop_c_noop_a(void) {}

void game_loop_c_noop_b(void) {}

void game_loop_c_call_stage_hook(void) {
    u8 unused[0x110]; /* Retail reserves this frame space around the backup call. */

    (void)unused;
    Vram_BackupFrame();
}

void game_loop_c_noop_c(void) {}

void Stage_DrawActorShadows(void) {
    /* Retail reserves two vectors before the visibility and scale arrays. */
    sceVu0FVECTOR unused[2];
    u8 hidden[0x100];
    f32 scale[0x100];
    ModelHmdHeader *hmd;
    ModelInstance *receiver;
    ModelInstance *surface;
    ModelInstance *caster;
    ActorCtrl *ctrl;
    f32 range;
    f32 inv_range;
    f32 offset;
    f32 y;
    f32 radius;
    f32 shadow_scale;
    s32 i;
    s32 j;
    s32 skipped;

    (void)unused;
    /* Both shadow calls pass a double because retail had no prototypes in scope. */
    if (stage_shadow_receiver_count != 0 && actor_shadow_caster_count != 0) {
        range = stage_params[current_stage_id].shadow_height_range;
        inv_range = 1.0f / range;
        offset = stage_params[current_stage_id].shadow_receiver_y_offset;
        for (i = 0; i < stage_shadow_receiver_count; i++) {
            receiver = stage_shadow_receivers[i];
            skipped = 0;
            y = receiver->pos[1] + offset;
            hmd = receiver->hmd_data;
            radius = hmd->radius;
            j = actor_shadow_caster_count - 1;
            do {
                ctrl = actor_shadow_casters[j];
                caster = ctrl->actor;
                if (caster->flags & 0x80) {
                    skipped++;
                    hidden[j] = 1;
                } else if ((hidden[j] = y < caster->pos[1]) != 0) {
                    skipped++;
                } else if ((hidden[j] = y + range < caster->pos[1]) != 0) {
                    skipped++;
                } else if (ctrl->floor_height < game_camera.pos[1]) {
                    skipped++;
                    hidden[j] = 1;
                } else {
                    shadow_scale = caster->data->shadow_scale;
                    if (shadow_scale < 0.1f) {
                        skipped++;
                        hidden[j] = 1;
                    } else if ((hidden[j] = CALL_UNPROTOTYPED(s32, Model_IsBeyondRangeXZ,
                                        (ModelInstance *, f32 *, f64))(receiver, caster->pos,
                                        shadow_scale * 60.0f + radius)) != 0) {
                        skipped++;
                    } else {
                        scale[j] = shadow_scale * (range - (ctrl->floor_height - caster->pos[1])) *
                                   inv_range;
                        if (scale[j] < -0.0f) {
                            skipped++;
                            hidden[j] = 1;
                        }
                    }
                }
            } while (--j != -1);

            if (skipped != actor_shadow_caster_count) {
                surface = receiver->linked_model;
                j = actor_shadow_caster_count - 1;
                do {
                    if (hidden[j] == 0) {
                        ctrl = actor_shadow_casters[j];
                        caster = ctrl->actor;
                        CALL_UNPROTOTYPED(s32, ModelShadow_ProjectOntoSurface,
                                (ModelInstance *, ModelInstance *, f64))(surface, caster, scale[j]);
                    }
                } while (--j != -1);
            }
        }

        sceGsSyncPath(0, 0);
    }
}
