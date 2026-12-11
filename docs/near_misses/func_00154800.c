/*
 * func_00154800 (0x154800): near 7 of 14.
 * Best attempt so far, kept for reference; not part of the build
 * (docs/NEAR_MISSES.md says how to try it).
 */
#include "common.h"
#include "actor.h"
#include "game/enemy.h"

s32 func_00154800(ActorCtrl *ctrl, Spell *summon) {
    if (summon == NULL) {
        return 0;
    } else if (summon->active == 0 || summon->owner != ctrl) {
        return 0;
    } else {
        return summon->meta == SPELL_DEF(0xAE);
    }
}
