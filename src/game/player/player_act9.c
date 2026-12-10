/* Player homing spell state dispatch. */
#include "common.h"
#include "player/player_act.h"
#include "actor.h"
#include "game/player.h"

extern void (*D_0034C230[])(Spell *spell);

void player_spell_homing_update(Spell *spell) {
    D_0034C230[spell->state](spell);
}
