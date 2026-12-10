/* Spell vertical drop state setter B (0x001856C0 - 0x001856EF). */
#include "common.h"
#include "effect/effect_w45_a.h"
#include "actor.h"
#include "game/effect.h"

void effect_w45_a_drop_spell_b(Spell *spell) {
    spell->timer = 0x28;
    SPELL_WORK(spell, SpellWorkMove)->move_speed = 1.0f;
    spell->active_flag = 0;
    spell->pos[1] -= 5.0f;
}
