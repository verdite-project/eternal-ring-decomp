/* Ring cast spell C state dispatcher (0x001AC1A8 - 0x001AC1EC). */
#include "common.h"
#include "ring/ring_cast_i.h"
#include "actor.h"
#include "game/ring.h"
#include "game/effect.h"

void ring_cast_i_spell_c_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C740[spell->state](spell);
}
