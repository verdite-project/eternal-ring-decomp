/* Map orb spell state dispatcher (0x00191908 - 0x0019194C). */
#include "common.h"
#include "map/map_zone_a.h"
#include "actor.h"
#include "game/map.h"
#include "game/effect.h"

void map_zone_a_orb_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C208[spell->state](spell);
}
