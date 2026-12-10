#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"

void TrapSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 3;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0x4B1;
        spell->max_timer = 0x4B1;
        spell->state = 1;
    }
}

INCLUDE_ASM(func_0018E290);
INCLUDE_ASM(func_0018E7B0);
