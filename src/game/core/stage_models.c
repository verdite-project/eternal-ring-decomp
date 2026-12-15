/* Stage model setup from the spawn records, and the per-area model visibility. */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libvu0.h"

void Stage_InitModelFromSpawn(ModelInstance *model, ActorInfo *info) {
    model->info = info;
    model->flags2 = info->flags.fields.default_flags2;
    sceVu0CopyVector(model->pos, info->pos);
    sceVu0CopyVector(model->rot, info->rot);
    Vector_Copy(model->scale, info->base_scale);
    model->range_sq = model->scale[3];
    model->scale[3] = 1.0f;
    if (model->flags2 & 0x8) {
        model->color[0] = info->color[0];
        model->color[1] = info->color[1];
        model->color[2] = info->color[2];
        model->color[3] = info->color[3];
        model->packet_vector[0] = info->packet_vector[0];
        model->packet_vector[1] = info->packet_vector[1];
        model->packet_vector[2] = info->packet_vector[2];
        model->packet_vector[3] = info->packet_vector[3];
    }

    /* Retail assumes an integer return before the animation flag test. */
    CALL_UNPROTOTYPED(s32, ModelXform_BuildWorldMatrixScaled,
            (ModelInstance *, f32 *, f32 *, f32 *))(model, model->pos, model->rot, model->scale);
    model->death_frames = 0;
    if (model->render_flags & 0x1) {
        model->anim_bank->active_slot = 0;
    }
}

void Stage_CullModelsByArea(s32 stage_id) {
    u8 *list;
    ModelInstance *slot;
    s32 count;
    s32 n;
    s32 i;
    u8 area;
    u16 slot_count;

    (void)stage_id;
    if (game_work_state.cur_area == game_work_state.previous_area) {
        return;
    }

    area = game_work_state.cur_area;
    list = stage_control->area_visible[area];
    slot = stage_model_slots;
    slot_count = stage_control->slot_count;
    for (n = 0; n < 32 && list[n] != 0xFF; n++) {
    }

    if (n == 0) {
        return;
    }

    count = n;
    for (i = 0; i < slot_count; i++) {
        u8 id = slot->info->flags.fields.area;

        if (id == area) {
            slot->flags &= ~0x20;
        } else {
            for (n = 0; n < count && list[n] != id; n++) {
            }

            if (n == count) {
                slot->flags |= 0x20;
            } else {
                slot->flags &= ~0x20;
            }
        }

        slot++;
    }
}
