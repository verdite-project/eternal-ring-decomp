/* The bind spell's first state after its init. */
#include "common.h"
#include "actor.h"
#include "game/ring.h"

void func_0019BA90(Spell *spell) {
    if (spell->timer >= 0x1FU) {
        RingBind_EmitFlankingSparks(spell);
    } else if (spell->timer == 0x1E) {
        func_001A9DF8(spell);
        ring_act_hide_target(spell);
        ring_act_release_target(spell);
    }

    if (spell->timer == 1) {
        spell->state = 1;
        spell->timer = 0xC7;
    }
}
