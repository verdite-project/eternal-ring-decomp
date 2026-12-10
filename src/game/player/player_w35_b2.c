/* Player spell target-relative positioning helper (0x001A1838 - 0x001A187F). */
#include "common.h"
#include "player/player_w35_b.h"
#include "game/math.h"
#include "actor.h"
#include "game/player.h"

s32 player_w35_b_snap_to_target(Spell *spell) {
    ActorCtrl *target;

    target = spell->target;
    if (target == NULL) {
        return -1;
    }

    if (target->health <= 0) {
        return -1;
    }

    Vector_Add(spell->pos, target->actor->pos, SPELL_WORK(spell, SpellWorkMove)->dir);

    return 0;
}
