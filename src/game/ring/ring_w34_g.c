/* Ring W34 G spell update dispatcher (0x001AC988 - 0x001AC9CB). */
#include "common.h"
#include "ring/ring_w34_g.h"
#include "actor.h"
#include "game/ring.h"
#include "game/effect.h"

void ring_w34_g_update_spell(Spell *spell) {
    effect_w33_c_find_spell_target(spell);
    D_0034C750[spell->state](spell);
}
