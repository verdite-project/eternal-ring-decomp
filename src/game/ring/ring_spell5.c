/* Ring missile spell state dispatcher. */
#include "common.h"
#include "ring/ring_spell.h"

void ring_spell_missile_update(RingSpell *spell) {
    effect_w33_c_find_spell_target();
    D_0034C2A0[spell->state](spell);
}
