/* Spell update state dispatch helper (0x00189948 - 0x0018998B). */
#include "common.h"
#include "effect/effect_w36_c.h"
#include "actor.h"
#include "game/effect.h"

void effect_w36_c_spell_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C190[spell->state](spell);
}
