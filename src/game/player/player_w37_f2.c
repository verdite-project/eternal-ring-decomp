/* Player target-tracking spell direction calculation (0x00194D08 - 0x00194D33). */
#include "common.h"
#include "player/player_w37_f.h"
#include "game/math.h"
#include "actor.h"
#include "game/player.h"

s32 player_w37_f_calc_target_dir(Spell *spell) {
    ActorCtrl *target;

    target = spell->target;
    if (target == NULL) {
        return -1;
    }

    if (target->health <= 0) {
        return -1;
    }

    Vector_Subtract(SPELL_WORK(spell, SpellWorkMove)->dir, spell->pos, target->actor->pos);
}
