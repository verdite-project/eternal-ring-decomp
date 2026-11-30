/* Map pillar spell state dispatcher. */
#include "common.h"
#include "map/map_world.h"

void map_spell_pillar_update(MapSpellInstance *spell) {
    D_0034C250[spell->state](spell);
}
