/* Ring beam spell initialization and state dispatcher. */
#include "common.h"
#include "ring/ring_spell.h"
#include "game/gfx.h"
#include "game/enemy.h"
#include "actor.h"
#include "game/effect.h"
#include "game/ring.h"

void ring_spell_beam_init(Spell *spell) {
    Vec4 unused_vec;
    Vec4 color;
    EffectSlot *effect_slot;

    spell->state = 0;
    spell->phase_timer = 0;
    unused_vec = D_00355F00;
    color = effect_color_128_vec4;
    spell->timer = 0x3C;
    ring_w50_g_update_orbit_pos(spell, 0x3C);
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    ((volatile RingParticleFlags *)&effect_particle_params.ctrl)->flag_20 = 1;
    effect_slot = func_00158AD8(0x8A, 0xA, spell->pos, spell->rot, unused_vec.vec, color.vec);
    tex_ops_a_select_anim_slot((s32)effect_slot->model, 0);
    effect_w29_b_set_spell_faction(spell, 0);
}

void ring_spell_beam_update(Spell *spell) {
    D_0034C2B0[spell->state](spell);
}
