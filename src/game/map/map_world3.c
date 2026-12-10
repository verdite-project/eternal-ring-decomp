/* Map pillar spell state dispatcher. */
#include "common.h"
#include "map/map_world.h"
#include "actor.h"
#include "game/map.h"

void map_spell_pillar_update(Spell *spell) {
    D_0034C250[spell->state](spell);
}
