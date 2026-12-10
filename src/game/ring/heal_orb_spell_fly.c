#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void HealOrbSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the heal kinds pass their element values on where the others pass their kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->state = 1;
        spell->timer = 0x8D;
        spell->max_timer = 0x8D;
        sound_ops_a_play_se_3d(0x1FB, 0x3C006C, spell->pos, 2560.0f);
    }
}

void HealOrbSpell_Fly(Spell *spell) {
    s32 hit;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 0.0f);
    if (hit != 0) {
        switch (hit) {
        case 1:
        case 0x100:
        case 0x200:
            sound_ops_a_play_se_3d(0x200, 0x48006C, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x201, 0x48006C, spell->pos, 2560.0f);
            spell->timer = 0x3D;
            spell->state = 2;
            spell->active_flag = 0;
            break;
        }
    } else {
        Spell_EmitGyroRings(spell);
        ring_cast_e_emit_core_glow(spell);
    }
}
