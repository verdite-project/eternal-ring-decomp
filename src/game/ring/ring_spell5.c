/* Ring missile spell state dispatcher. */
#include "common.h"
#include "ring/ring_spell.h"
#include "actor.h"
#include "game/ring.h"
#include "game/effect.h"

void ring_spell_missile_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C2A0[spell->state](spell);
}
