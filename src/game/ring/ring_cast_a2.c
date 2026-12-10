/* Ring cast A ground height probe and target timeout check helpers (0x001A91A8 - 0x001A9244). */
#include "common.h"
#include "ring/ring_cast_a.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"

s32 ring_cast_a_probe_max_height(Spell *spell, f32 *out_max) {
    f32 pair[2];

    if (spell->target == NULL ||
            effect_w29_b_get_target_bounds(spell, &pair[0], &pair[1], 0.05f) != 0) {
        return -1;
    }

    *out_max = (pair[1] < pair[0]) ? pair[0] : pair[1];

    return 0;
}

s32 ring_cast_a_check_target_timeout(Spell *spell) {
    ActorCtrl *target_slot;
    ModelInstance *actor;

    target_slot = spell->target;
    if (target_slot == NULL) {
        return 0;
    }

    actor = target_slot->actor;

    return (D_001FF8B8[1] - actor->data->stats[5]) >= 0x32;
}
