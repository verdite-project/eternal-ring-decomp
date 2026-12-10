/* Ring cast A target center snap helper (0x001AA4D8). */
#include "common.h"
#include "ring/ring_cast_a.h"
#include "actor.h"
#include "game/math.h"
#include "game/ring.h"

s32 ring_cast_a_snap_to_target_center(Spell *spell) {
    ActorCtrl *target_slot;

    target_slot = spell->target;
    if (target_slot == NULL) {
        return -1;
    }

    Vector_Copy(spell->pos, target_slot->actor->pos);
    spell->pos[1] -= target_slot->actor->height * 0.5f;

    return 0;
}
