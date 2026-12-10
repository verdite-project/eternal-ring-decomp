/* Spell B effect state dispatcher. */
#include "common.h"
#include "effect/effect_w31_g.h"
#include "game/effect.h"

void effect_w31_g_spell_b_update(EffectW31GSpell *spell) {
    /* the view type is not a Spell yet */
    CALL_UNPROTOTYPED(void, effect_w33_c_find_spell_target, (EffectW31GSpell *))(spell);
    D_0034C170[spell->state](spell);
}
