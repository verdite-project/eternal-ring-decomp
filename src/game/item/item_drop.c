#include "common.h"
#include "actor.h"
#include "game_work.h"
#include "sdk/stdlib.h"
#include "game/core.h"
#include "game/item.h"
#include "include_asm.h"

INCLUDE_ASM(func_0012A320);
INCLUDE_ASM(func_0012A450);

void ItemDrop_Update(void) {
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
            if (stage_prop_placements[stage_prop_model_slots[model->info->init_param]
                                              .info->placement_index]
                                    .unk_20 == 1 &&
                    !((stage_field_state_b[current_stage_id][i / 8] >> (i % 8)) & 1)) {
                model->flags &= ~3;
            } else {
                model->flags |= 3;
            }
        }
    }
}
