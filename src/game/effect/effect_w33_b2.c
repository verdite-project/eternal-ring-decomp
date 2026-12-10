/* Spell 6 initialization (0x0017FE28 - 0x0017FE47). */
#include "common.h"
#include "effect/effect_w33_b.h"
#include "actor.h"
#include "game/effect.h"

void effect_w33_b_spell_6_init(Spell *spell) {
    spell->timer = 0xB4;
    spell->max_timer = 0x96;
    spell->sub_timer = 0x20;
    spell->active_flag = 0;
}
