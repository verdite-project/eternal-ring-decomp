/* Spell A effect state dispatcher. */
#include "common.h"
#include "effect/effect_w31_g.h"

void effect_w31_g_spell_a_update(EffectW31GSpell *spell) {
    effect_w33_c_find_spell_target();
    D_0034C168[spell->state](spell);
}
