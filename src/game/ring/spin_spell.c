#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/item.h"
#include "game/math.h"
#include "game/player.h"
#include "game/ring.h"
#include "game/sound.h"
#include "sdk/string.h"

void SpinSpell_Charge(Spell *spell) {
    if (spell->timer == 0xA) {
        effect_particle_params.life = 2;
        /* the element values go on to the cast effect in place of a kind */
        effect_w29_b_spawn_spell(
                0xE, spell->pos, spell->rot, (s32)SPELL_AS(spell, SpellElemPower)->elem_power, 0);
    }

    if (spell->timer < 2) {
        spell->state = 1;
        spell->timer = 0x2D;
        spell->max_timer = 0x2D;
        sound_ops_a_play_se_3d(0x1FB, 0x50006C, spell->pos, 2560.0f);
    }
}

void SpinSpell_Fly(Spell *spell) {
    f32 rot[4];
    Vec4 scale;
    Vec4 color;
    Particle *particle;

    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    if (func_0017C738(spell, 2, 0.8f) != 0) {
        player_w50_d_emit_dual_burst(spell);
    }

    if ((spell->timer & 0x1F) == 0) {
        menu_spell_clear_extra(spell);
    }

    effect_particle_params.fade = 0;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.unk_04 = 0.0f;
    effect_particle_extra.unk_08 = (game_frame_counter % 6) / 6.0f * TWO_PI + -PI;
    effect_particle_extra.unk_0C = 0.0f;
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 1.0f;
    menu_spell_get_palette_color(color.vec, 2, 1.0f);
    particle = Particle_Spawn(0x37, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    SPELL_AS(spell, SpellWorkVel)->active_slot = particle;
    if (particle != NULL) {
        particle->model->bones->rot[1] = (spell->timer & 7) * TWO_PI * 0.125f;
    }
}
