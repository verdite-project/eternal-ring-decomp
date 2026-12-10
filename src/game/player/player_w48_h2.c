/* Player beam charge spell update (0x00198AA8 - 0x00198BAF). */
#include "common.h"
#include "player/player_w48_h.h"
#include "game/sound.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "actor.h"
#include "game/player.h"
#include "game/ring.h"

void player_w48_h_beam_charge_update(Spell *spell) {
    Vec4 scale;
    Vec4 color;
    Particle *effect_slot;

    scale = D_00355F00;
    color = effect_color_128_vec4;
    if (spell->timer == 0x3C) {
        spell->se_slot = sound_ops_a_play_se_loop(0x20E, 0x48006C);
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    ((volatile PlayerW48HParticleFlags *)&effect_particle_params.ctrl)->flag_20 = 1;
    ring_w50_g_update_orbit_pos(spell, spell->timer);
    effect_slot = Particle_Spawn(0x8A, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    /* match: prevent CSE of timer across the < 0x29 check */
    if ((u32)((volatile Spell *)spell)->timer < 0x29U) {
        if ((effect_slot->model->render_flags & 1) != 0) {
            ModelAnim_StepActiveClip(effect_slot->model);
        }
    }

    if (spell->timer == 1) {
        spell->state = 1;
        spell->timer = 0x29;
    }
}
