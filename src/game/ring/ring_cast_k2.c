/* Ring cast K target-snare update dispatcher (0x00199E08). */
#include "common.h"
#include "ring/ring_cast_k.h"

void ring_cast_k_update_snare(RingCastKSpell *spell) {
    D_0034C2C8[spell->state](spell);
}
