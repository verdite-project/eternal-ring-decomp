/* Ring cast spell B state dispatcher (0x001ABB70 - 0x001ABBB4). */
#include "common.h"
#include "ring/ring_cast_i.h"
#include "actor.h"
#include "game/ring.h"
#include "game/effect.h"

void ring_cast_i_spell_b_update(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C730[spell->state](spell);
}
