/* Particle part-tracking initialization (0x0015A0F8 - 0x0015A147). */
#include "common.h"
#include "enemy/enemy_act_b.h"
#include "game/effect.h"
#include "game/item.h"

void enemy_act_b_part_track_init(EnemyActBEffect *effect) {
    s32 part_idx;

    effect->timer = effect->duration;
    effect->sub_state = 1;
    Model_NumberParts(effect->model);
    part_idx = Model_FindActivePart(effect->model);
    effect->variant = part_idx;
    if (part_idx == 0x270F) {
        effect->active_id = 0;
    }
}
