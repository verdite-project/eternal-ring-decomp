#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"

void func_001B4E40(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 5;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xC, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1FB, 0x34007F, spell->pos, 2560.0f);
        spell->timer = 0xC9;
        spell->max_timer = 0xC9;
        spell->state = 1;
    }
}
