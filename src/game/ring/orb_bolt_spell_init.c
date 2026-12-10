/* The orb bolt spell's init (spell 8): the spell starts 32 behind its position along its direction. */
#include "common.h"
#include "actor.h"
#include "sdk/math.h"
#include "game/effect.h"
#include "game/ring.h"

void OrbBoltSpell_Init(Spell *spell) {
    effect_w46_e_bind_spell_target(spell);
    spell->pos[0] -= (32.0f * sinf(spell->rot[1])) * cosf(spell->rot[0]);
    spell->pos[1] -= 32.0f * sinf(spell->rot[0]);
    spell->pos[2] -= (32.0f * cosf(spell->rot[1])) * cosf(spell->rot[0]);
    spell->timer = 0x3C;
    spell->max_timer = 0x3C;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 1;
}
