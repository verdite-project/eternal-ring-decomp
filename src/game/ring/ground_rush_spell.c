#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"

void GroundRushSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 1;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->state = 1;
        spell->timer = 0x83;
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x1F7, 0x3C006C, spell->pos, 2560.0f);
        spell->max_timer = spell->timer;
    }
}

INCLUDE_ASM(func_001907B8);
INCLUDE_ASM(func_00190D78);
