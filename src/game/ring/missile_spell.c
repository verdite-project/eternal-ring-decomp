/* The missile spell's launch and flight states. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/item.h"
#include "game/math.h"
#include "game/ring.h"
#include "game/sound.h"

void MissileSpell_Launch(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 0;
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

void MissileSpell_Fly(Spell *spell) {
    s32 hit;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit = func_0017C738(spell, 2, 0.0f);
    if (hit != 0) {
        switch (hit) {
        case 0x100:
        case 0x200:
        case 1:
            sound_ops_a_play_se_3d(0x200, 0x48006C, spell->pos, 2560.0f);
            sound_ops_a_play_se_3d(0x201, 0x48006C, spell->pos, 2560.0f);
            spell->timer = 0x3D;
            spell->state = 2;
            spell->active_flag = 0;
            break;
        }
    } else {
        func_001A66D8(spell);
        ring_cast_b_emit_charge_ring(spell);
    }
}
