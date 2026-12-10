/* Ring spell cast flash spawner (0x001A64E8 - 0x001A65F0). */
#include "common.h"
#include "ring/ring_w50_i.h"
#include "sdk/string.h"
#include "game/enemy.h"
#include "game/effect.h"
#include "game/math.h"
#include "actor.h"
#include "game/ring.h"

void ring_w50_i_spawn_cast_flash(Spell *spell) {
    f32 vel[4];
    Vec4 scale;
    Vec4 color;

    memset(vel, 0, sizeof(vel));
    vel[3] = 1.0f;
    scale = D_00355D80;
    color = effect_color_128_vec4;
    Vector_Copy(vel, spell->rot);
    vel[1] += PI;
    vel[1] -= (vel[1] > PI) ? TWO_PI : ((vel[1] < -PI) ? -TWO_PI : 0.0f);
    vel[0] = vel[2] = 0.0f;
    effect_particle_params.life = 0x5A;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    ((volatile RingW50IParticleFlags *)&effect_particle_params.ctrl)->flag_20 = 1;
    SPELL_WORK(spell, SpellWorkMove)->active_slot =
            Particle_Spawn(0x79, 0xA, spell->pos, vel, scale.vec, color.vec);
}
