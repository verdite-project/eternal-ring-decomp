/* The beam spell's last state. */
#include "common.h"
#include "actor.h"
#include "particle.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/math.h"
#include "game/ring.h"

void BeamSpell_Fade(Spell *spell) {
    f32 fade;
    Vec4 scale;
    Vec4 color;
    f32 alpha;

    fade = (f32)spell->timer / 60.0f;
    scale = D_00355F00;
    color = effect_color_128_vec4;
    if (spell->timer - 0x1E < 0x1FU) {
        alpha = (f32)(0x3C - spell->timer) / 30.0f;
        color.vec[0] = 16.0f;
        color.vec[2] = 24.0f;
        color.vec[1] = 0.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    } else if (spell->timer < 0x1EU) {
        alpha = (f32)spell->timer / 30.0f;
        color.vec[0] = 16.0f;
        color.vec[2] = 24.0f;
        color.vec[1] = 0.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    ring_w50_g_update_orbit_pos(spell, 0);
    Vector_Scale(color.vec, color.vec, fade);
    Particle_Spawn(0x8A, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    if (spell->timer == 0x3C) {
        func_001A6D30(spell);
        effect_w29_b_set_active_actor_marks(0xF0);
    }
}
