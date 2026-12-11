/*
 * func_0012A320 (0x12A320): near 21 of 76.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 * The file holds more than this function (a whole unit or its neighbours).
 */
#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/stdlib.h"
#include "game/collision.h"
#include "game/core.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/math.h"

void func_0012A320(s32 stage_id) {
    ModelInstance *item;
    ItemDrop *drop;
    ModelInstance *model;
    s32 i;
    u16 count;

    count = stage_control->item_count;
    item = stage_item_model_slots;
    for (i = 0; i < count; i++, item++) {
        switch (item->info->spawn_mode) {
        case 0:
            break;
        case 1:
        check_taken:
            if ((stage_field_state_b[stage_id][i / 8] >> (i % 8)) & 1) {
                item->flags |= 3;
            }
            break;
        case 2:
            if (stage_prop_placements[stage_prop_model_slots[item->info->init_param].info->placement_index].unk_20
                == 1) {
                goto check_taken;
            }
            /* fallthrough */
        case 3:
            item->flags |= 3;
            break;
        }
    }
    drop = item_drops;
    item = item_drop_models;
    for (i = 0; i < 128; i++) {
        drop->model = item;
        drop->timer = 0;
        drop->active = 0;
        item++;
        drop++;
    }
}

void func_0012A450(s32 model_id, s32 kind, f32 *pos, f32 *rot) {
    s32 i;
    s32 slot;
    u16 count;
    ItemDrop *drop;
    ModelInstance *model;
    f32 floor_y;

    i = 0;
    count = stage_control->item_count;
    for (i = 0; i < count; i++) {
        if (stage_item_model_slots[i].model_id == model_id) {
            break;
        }
    }
    for (slot = 0; slot < 128; slot++) {
        if (item_drops[slot].active == 0) {
            break;
        }
    }
    drop = &item_drops[slot];
    model = drop->model;
    drop->active = slot + 1;
    drop->kind = kind;
    *model = stage_item_model_slots[i];
    model->flags &= ~3;
    for (i = 3; i >= 0; i--) {
        drop->state[i] = 0;
    }
    for (i = 3; i >= 0; i--) {
        drop->fall[i] = 0.0f;
    }
    Vector_Copy(model->pos, pos);
    Vector_Copy(model->rot, rot);
    ModelXform_BuildWorldMatrixScaled(model, model->pos, model->rot, model->scale);
    switch (kind) {
    case 0:
        break;
    case 1:
        if (func_00121438(pos, &floor_y) != 0) {
            drop->fall[0] = floor_y;
        } else {
            drop->fall[0] = 65536.0f;
        }
        break;
    }
}

void func_0012A658(void) {
    ItemDrop *drop;
    ModelInstance *model;
    s32 i;
    u16 count;

    drop = item_drops;
    for (i = 0; i < 128; i++, drop++) {
        if (drop->active == 0) {
            continue;
        }
        model = drop->model;
        if (drop->kind == 1 && drop->state[0] < 5) {
            drop->fall[1] += 0.3f;
            drop->timer++;
            if (drop->fall[1] > 30.0f) {
                drop->fall[1] = 30.0f;
            }
            model->pos[1] += drop->fall[1];
            model->pos[0] += drop->fall[2];
            model->pos[2] += drop->fall[3];
            if (drop->fall[0] < model->pos[1]) {
                model->pos[1] = drop->fall[0];
                if (model->model_id == 0xD0) {
                    drop->state[0] = 4;
                }
                drop->state[0]++;
                if (drop->state[0] < 4) {
                    drop->fall[1] *= -0.6f;
                    drop->fall[2] = (32 - rand() % 64) * 0.05f;
                    drop->fall[3] = (32 - rand() % 64) * 0.05f;
                }
            }
        }
    }
    count = stage_control->item_count;
    model = stage_item_model_slots;
    for (i = 0; i < count; i++, model++) {
        if (model->info->spawn_mode == 2) {
            if (stage_prop_placements[stage_prop_model_slots[model->info->init_param].info->placement_index].unk_20
                    == 1
                && !((stage_field_state_b[current_stage_id][i / 8] >> (i % 8)) & 1)) {
                model->flags &= ~3;
            } else {
                model->flags |= 3;
            }
        }
    }
}
