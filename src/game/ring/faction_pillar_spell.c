#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/ring.h"
#include "game/sound.h"
#include "game/ui.h"
#include "include_asm.h"

void FactionPillarSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->timer = 0xC9;
        spell->max_timer = 0xC9;
        spell->state = 1;
    }
}

INCLUDE_ASM(func_001AC280);
INCLUDE_ASM(func_001AC4C8);
