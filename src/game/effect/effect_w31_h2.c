/* Beam emitter lifecycle helpers. */
#include "common.h"
#include "effect/effect_w31_h.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/math.h"
#include "actor.h"
#include "game/effect.h"

void effect_w31_h_beam_emitter_init(Spell *spell) {
    Vec4 scale;
    Vec4 color;

    scale = effect_scale_one_vec4;
    color = D_00355BF0;
    item_w44_c_copy_block64(&effect_particle_params, &spell->max_timer);
    spell->max_timer = 0;
    spell->timer = 2;
    effect_particle_params.fade = 1;
    effect_particle_params.ctrl = 0x01000000;
    SPELL_AS(spell, SpellEffectState)->effect =
            Particle_Spawn(spell->sub_timer, 0xE, spell->pos, spell->rot, scale.vec, color.vec);
    spell->active_flag = 0;
}

void effect_w31_h_beam_emitter_update(Spell *spell) {
    Particle *particle = SPELL_AS(spell, SpellEffectState)->effect;

    if (spell->max_timer != 0) {
        particle->active = 0;
        spell->timer = 1;
    } else {
        spell->timer = 2;
    }
}

void effect_w31_h_clear_active_flag(Spell *spell) {
    spell->active_flag = 0;
}

void effect_w31_h_noop(Spell *spell) {}
