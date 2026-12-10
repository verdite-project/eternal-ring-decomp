/* Ring bind spell state dispatcher. */
#include "common.h"
#include "ring/ring_act.h"
#include "actor.h"
#include "game/ring.h"

void ring_act_bind_update(Spell *spell) {
    D_0034C2F0[spell->state](spell);
}
