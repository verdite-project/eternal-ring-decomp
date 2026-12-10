#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"

void LatchSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->timer = 0x79;
        spell->max_timer = 0x79;
        spell->state = 1;
        sound_ops_a_play_se_3d(0x1FB, 0x36006C, spell->pos, 2560.0f);
    }
}

INCLUDE_ASM(func_0018F298);
INCLUDE_ASM(func_0018F6D0);
