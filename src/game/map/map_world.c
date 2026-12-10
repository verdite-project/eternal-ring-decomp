/* Map sky-barrage spell state dispatcher. */
#include "common.h"
#include "map/map_world.h"
#include "actor.h"

extern s32 effect_w29_b_copy_target_xz(Spell *spell);

void map_spell_sky_update(Spell *spell) {
    D_0034C238[spell->state](spell);
    effect_w29_b_copy_target_xz(spell);
}
