/* Ring cast K bolt update dispatcher (0x00199718). */
#include "common.h"
#include "ring/ring_cast_k.h"

void ring_cast_k_update_bolt(RingCastKSpell *spell) {
    effect_w33_c_find_spell_target();
    D_0034C2C0[spell->state](spell);
}
