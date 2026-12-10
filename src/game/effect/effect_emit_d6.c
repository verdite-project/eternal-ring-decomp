/* Delay emitter initializer (0x00184328 - 0x00184337). */
#include "common.h"
#include "effect/effect_emit_d.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_d_delay_init(Spell *spell) {
    spell->active_flag = 0;
    spell->timer = 0x1E;
}
