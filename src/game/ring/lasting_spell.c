#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/ui.h"
#include "include_asm.h"

void LastingSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 1;
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1FB, 0x2D006C, spell->pos, 2560.0f);
        spell->timer = 0xB5;
        spell->max_timer = 0xB5;
        spell->state = 1;
    }
}

INCLUDE_ASM(func_001ADA10);
