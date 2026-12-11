/*
 * func_00119670 (0x119670): near 14.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
/* Stage model setup from the spawn records, and the per-area model visibility. */
#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "game_work.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libvu0.h"

void func_00119670(ModelInstance *model, ActorInfo *info) {
    model->info = info;
    model->flags2 = info->default_flags2;
    sceVu0CopyVector(model->pos, info->pos);
    sceVu0CopyVector(model->rot, info->rot);
    Vector_Copy(model->scale, info->base_scale);
    model->range_sq = model->scale[3];
    model->scale[3] = 1.0f;
    if (model->flags2 & 8) {
        model->color[0] = info->unk_60[0];
        model->color[1] = info->unk_60[1];
        model->color[2] = info->unk_60[2];
        model->color[3] = info->unk_60[3];
        model->unk_D0[0] = info->unk_68[0];
        model->unk_D0[1] = info->unk_68[1];
        model->unk_D0[2] = info->unk_68[2];
        model->unk_DC = info->unk_68[3];
    }
    CALL_UNPROTOTYPED(s32, ModelXform_BuildWorldMatrixScaled, (ModelInstance *, f32 *, f32 *, f32 *))(
            model, model->pos, model->rot, model->scale);
    model->unk_150 = 0;
    if (model->render_flags & 1) {
        model->anim_bank->active_slot = 0;
    }
}

void Stage_CullModelsByArea(void) {
    u8 *list;
    ModelInstance *slot;
    s32 count;
    s32 n;
    s32 i;
    u8 area;
    u16 slot_count;

    if (game_work_state.cur_area == game_work_state.unk_270) {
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
        u8 id = slot->info->area;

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
