#include "common.h"
#include "include_asm.h"
#include "actor.h"
#include "particle.h"
#include "sdk/string.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void GroundTrailSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->timer = 0x42;
        spell->max_timer = 0x42;
        spell->state = 1;
        spell->se_slot = sound_ops_a_play_se_3d_loop(0x218, 0x3C006C, spell->pos, 2560.0f);
    }
}

INCLUDE_ASM(func_0018EF08);
