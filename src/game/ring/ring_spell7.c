/* Ring beam spell sustain state handler. */
#include "common.h"
#include "ring/ring_spell.h"
#include "game/item.h"
#include "game/enemy.h"
#include "game/sound.h"
#include "actor.h"
#include "game/ring.h"

void ring_spell_beam_sustain(Spell *spell) {
    Vec4 unused_vec;
    Vec4 color;

    unused_vec = D_00355F00;
    color = effect_color_128_vec4;
    if (spell->timer == 0x28) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_simple(0x20F, 0x48006C);
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    ((volatile RingParticleFlags *)&effect_particle_params.ctrl)->flag_20 = 1;
    ring_w50_g_update_orbit_pos(spell, 0);
    Particle_Spawn(0x8A, 0xA, spell->pos, spell->rot, unused_vec.vec, color.vec);
    if (spell->timer == 1) {
        spell->state = 2;
        spell->timer = 0x3D;
    }
}
