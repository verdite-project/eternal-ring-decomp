/* Map sky-barrage spell state dispatcher. */
#include "common.h"
#include "map/map_world.h"

extern s32 effect_w29_b_copy_target_xz(MapSpellInstance *spell);

void map_spell_sky_update(MapSpellInstance *spell) {
    D_0034C238[spell->state](spell);
    effect_w29_b_copy_target_xz(spell);
}
