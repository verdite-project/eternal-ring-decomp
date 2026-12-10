/* Ring cast target position sync helper (0x001AB410 - 0x001AB47C). */
#include "common.h"
#include "ring/ring_cast_i.h"
#include "game/math.h"
#include "actor.h"
#include "game/ring.h"

s32 ring_cast_i_sync_target_pos(Spell *spell) {
    ActorCtrl *target;

    target = SPELL_AS(spell, SpellTargetAny)->target_any;
    if (target == NULL) {
        return -1;
    }

    Vector_Copy(spell->pos, target->actor->pos);
    spell->pos[1] -= target->actor->height * 0.5f;

    return 0;
}
