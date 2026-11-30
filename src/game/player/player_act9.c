/* Player homing spell state dispatch. */
#include "common.h"
#include "player/player_act.h"

extern void (*D_0034C230[])(SpellProjectile *spell);

void player_spell_homing_update(SpellProjectile *spell) {
    D_0034C230[spell->state](spell);
}
