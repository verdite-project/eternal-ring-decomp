/* Target-orb emitter initializer and state dispatcher (0x0018B198 - 0x0018B1E3). */
#include "common.h"
#include "effect/effect_emit_e.h"
#include "actor.h"
#include "game/effect.h"

void effect_emit_e_target_orb_init(Spell *spell) {
    spell->active_flag = 0;
    spell->state = 0;
    spell->timer = 1;
}

void effect_emit_e_target_orb_update(Spell *spell) {
    D_0034C1A0[spell->state](spell);
}
