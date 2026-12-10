/* Spell 4, the fan spell: after its cast effect it fires four spell 5 bolts, one every eight frames,
   turning across its heading. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/math.h"
#include "game/ring.h"

void FanSpell_Update(Spell *spell) {
    f32 rot[4];

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    if (spell->timer == 0x28) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(
                0xD, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 0x19 && !(spell->timer & 7)) {
        Vector_Copy(rot, spell->rot);
        rot[1] = spell->rot[1] + (HALF_PI - (f32)(spell->timer >> 3) * (PI / 4.0f));
        rot[1] += (rot[1] < -PI) ? TWO_PI : ((PI < rot[1]) ? -TWO_PI : 0.0f);
        rot[0] = spell->rot[0] + PI / 6.0f;
        effect_w29_b_spawn_spell(
                5, spell->pos, rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, spell->flags)
                ->meta = spell->meta;
    }
}
