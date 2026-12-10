/* Player barrage spell state dispatch. */
#include "common.h"
#include "player/player_act.h"
#include "actor.h"
#include "game/player.h"

extern void (*D_0034C228[])(Spell *spell);

void player_spell_barrage_update(Spell *spell) {
    D_0034C228[spell->state](spell);
}
