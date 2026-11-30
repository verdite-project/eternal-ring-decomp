/* Player barrage spell state dispatch. */
#include "common.h"
#include "player/player_act.h"

extern void (*D_0034C228[])(SpellProjectile *spell);

void player_spell_barrage_update(SpellProjectile *spell) {
    D_0034C228[spell->state](spell);
}
