/* Ring aura hold and no-op state handlers. */
#include "common.h"
#include "ring/ring_act.h"
#include "game/ring.h"

void ring_act_aura_hold(RingActSpell *spell) {
    spell->timer = 2;
}

void ring_act_aura_noop(void) {}
